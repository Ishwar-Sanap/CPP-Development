# Remote command execution server — technical reference

## 1. Overview

This document covers two versions of a C++ TCP server that authenticates a client and executes shell commands on their behalf via `popen()`:

- **v1 — thread-per-connection**, using a ctpl thread pool (8 threads), one thread per client for the connection's full lifetime.
- **v2 — epoll reactor + bounded worker pool**, using `epoll` with `EPOLLONESHOT` for connection multiplexing, and the same ctpl pool reserved purely for command execution.

It lists the concrete problems in v1, maps each to how v2 resolves it, and explains in plain terms how v2's request lifecycle works.

---

## 2. Issues in the original (thread-pool) server

### 2.1 Hard connection ceiling

`handleClient` runs on a pool thread and blocks on `read()` for the entire connection lifetime — including idle time between commands. With `MAX_THREDS = 8`, only 8 clients can be connected *at all* simultaneously. A 9th client waits in the TCP backlog even if all 8 active clients are sitting idle. Raising the thread count delays the problem but doesn't fix it — each thread costs a fixed stack (default 8MB on Linux) and adds scheduler/context-switch overhead, so this doesn't scale to 100+ clients.

### 2.2 Blocking `popen()` on the connection-handling thread

Command execution (`popen` + `fgets` loop) runs on the same thread that owns the client's socket. A slow command (`sleep 30`, a large `find /`) blocks that thread completely — it can't read from the socket, can't serve other clients (since it's one of only 8 threads), and effectively stalls a fraction of total server capacity per slow command.

### 2.3 Buffer overflow on full reads

```cpp
bytesRead = read(sockID, buffer, sizeof(buffer));
buffer[bytesRead] = '\0';
```

If `read()` fills the buffer completely (`bytesRead == BUFFER_SIZE`), writing the null terminator at `buffer[bytesRead]` writes one byte past the array — undefined behavior / stack corruption.

### 2.4 No message framing

TCP is a byte stream, not a message stream. One `read()` call is not guaranteed to return exactly one client-sent message — it can return a partial message, or multiple messages concatenated, depending on network conditions. The original code treats every `read()` result as exactly one command, which works in casual local testing and breaks under real network conditions or larger payloads.

### 2.5 Unchecked `string::find` result

```cpp
int pos = credentials.find(" ");
string name = credentials.substr(0, pos);
string pass = credentials.substr(pos + 1);
```

If no space is present, `find` returns `string::npos`. `substr(pos + 1)` then behaves unpredictably (`npos + 1` wraps to `0` due to unsigned overflow), rather than failing cleanly.

### 2.6 Weak command-injection filter

```cpp
if (command.find(";") != string::npos || command.find("|") != string::npos)
```

This only blocks two characters. `&&`, `||`, backticks, `$(...)`, newlines, and output redirection (`>`) all bypass it, and `popen()` runs everything through `/bin/sh -c`, so any of these achieve command chaining anyway.

### 2.7 No stderr capture

`popen(command.c_str(), "r")` only captures stdout. Failing commands return no error detail to the client.

### 2.8 Hardcoded plaintext credentials over an unencrypted socket

`"Admin" / "Admin@123"` is hardcoded and transmitted in cleartext, and the server binds to `0.0.0.0` — acceptable for a local learning exercise, not for anything exposed on a real network.

---

## 3. How the epoll redesign resolves each issue

| # | v1 issue | v2 resolution |
|---|----------|----------------|
| 2.1 | 8-thread ceiling on concurrent connections | A single epoll instance monitors all client sockets for readiness. Threads are no longer tied 1:1 to connections — the pool is reserved for active command execution only, so idle/waiting connections cost a few bytes of state, not a thread. |
| 2.2 | `popen()` blocks the connection's thread | The epoll thread never calls `popen`. It only detects "data is ready" and hands the command to `workerPool->push(processCommand, ...)`. Command execution happens on a worker thread; the epoll thread is immediately free to service other sockets. |
| 2.3 | Off-by-one buffer overflow | `read(fd, buffer, sizeof(buffer) - 1)` reserves the last byte for the null terminator. |
| 2.4 | No framing (not fully solved) | Not fixed in v2 either — see [Section 5](#5-known-limitations). v2 preserves the same "one read = one message" assumption as v1, now on a non-blocking socket. Flagging this honestly rather than claiming it's resolved. |
| 2.5 | Unchecked `find(" ")` | `isValidUser` now checks `pos == string::npos` and returns `false` immediately rather than computing a bad substring. |
| 2.6 | Weak `;`/`\|` filter (not fully solved) | Unchanged logic, same weakness. Still fine for a learning/local project; not hardened against real injection. See [Section 5](#5-known-limitations). |
| — | Two workers could race on the same socket | New problem introduced by going multi-threaded over one socket, and solved with `EPOLLONESHOT`: once a socket's readiness is reported, epoll disables further notifications for that fd until the worker explicitly re-arms it (`EPOLL_CTL_MOD`) after finishing. This guarantees only one thread ever touches a given client connection at a time. |

**Not addressed in v2** (same as v1): command chaining via `&&`/backticks/`$()`, stderr capture, hardcoded credentials, plaintext transport, and message framing. These are independent of the concurrency model and would need separate fixes (allowlisting + `execve` without a shell, TLS, length-prefixed or newline-delimited framing).

---

## 4. How the new server works, in simple terms

Think of it as **one dispatcher + a crew of workers**, instead of **one dedicated worker per customer**.

1. **One thread (the "epoll thread") watches every connected socket at once.** It calls `epoll_wait()`, which blocks until the OS says "these specific sockets have data waiting." It never blocks on any single client.

2. **New connection arrives** → `acceptNewClients()` accepts it, sets it non-blocking, and registers it with epoll using `EPOLLONESHOT` (meaning: "tell me once about this socket, then go quiet until I re-enable you").

3. **A client sends data** (auth credentials or a command) → epoll wakes up and reports that socket as ready. `handleReadable()` reads whatever's available, then immediately **hands the parsed command off to the thread pool** (`workerPool->push(...)`) and returns. The epoll thread does not wait around for that command to finish — it goes straight back to watching every other socket.

4. **A pool worker thread executes the actual work**: checks credentials, or runs `popen()` for the command, collects the output, and sends the result back over the socket.

5. **When the worker finishes with that client, it re-arms the socket** (`EPOLL_CTL_MOD`), telling epoll "watch this one again." Until that happens, no other thread can pick up events for that same client — this is what `EPOLLONESHOT` guarantees, and it's what prevents two workers from corrupting the same connection's state.

6. **A shared map (`clients`)** tracks per-connection state (mainly: is this client authenticated yet). A mutex guards it because both the epoll thread and multiple worker threads touch it.

**The core shift from v1:** in the old server, "handling a client" meant *owning a thread for as long as that client is connected*. In the new server, "handling a client" means *briefly borrowing a thread only while actively doing work for them* — reading their request, or running their command. The rest of the time, that client is just an entry in a map and a registered file descriptor, costing almost nothing. That's the difference between a server that tops out around 8 concurrent clients and one that can hold hundreds or thousands of connections open while a small, fixed-size pool of worker threads does the actual (CPU-bound) work, matched roughly to the number of CPU cores available.

---

## 5. Known limitations

These are called out explicitly rather than implied as "fixed," since none of them were addressed by the epoll migration:

- **No message framing.** Multi-packet or coalesced commands can still be read incorrectly. Needs newline- or length-prefixed framing with a per-connection accumulation buffer.
- **Command injection filter is a blacklist of two characters.** Bypassable via `&&`, `` ` ``, `$()`, redirects. A real fix replaces `popen()` + shell with `fork`/`execve` against an allowlist of commands, with no shell involved.
- **Plaintext credentials, plaintext transport, hardcoded user.** Needs TLS and a real credential store if this is ever exposed beyond localhost.
- **`popen()` discards stderr.** Append `2>&1` in the command string, or move to `fork`/`exec` with explicit pipe handling for stdout and stderr separately.
- **Worker pool size (8) is static.** It's a reasonable default tied to typical core counts, but isn't derived from `std::thread::hardware_concurrency()` or made configurable.