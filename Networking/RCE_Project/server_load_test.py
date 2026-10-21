#!/usr/bin/env python3
"""
Load test client for epoll_command_server.cpp

Opens NUM_CLIENTS concurrent TCP connections, performs the auth handshake,
sends a command, and reports connect/auth/command latency plus success rate.

Usage:
    python3 server_load_test.py --host 127.0.0.1 --port 8095 --clients 150 --command "echo hello"
"""

import asyncio
import argparse
import time
import statistics


async def run_client(client_id: int, host: str, port: int, command: str, results: list):
    t_start = time.perf_counter()
    try:
        reader, writer = await asyncio.wait_for(
            asyncio.open_connection(host, port), timeout=10
        )
    except Exception as e:
        results.append({"id": client_id, "ok": False, "stage": "connect", "error": str(e)})
        return

    t_connected = time.perf_counter()

    try:
        # --- Auth handshake ---
        writer.write(b"Admin Admin@123")
        await writer.drain()
        auth_resp = await asyncio.wait_for(reader.read(1024), timeout=10)
        t_auth = time.perf_counter()

        if auth_resp.strip() != b"100":
            results.append({
                "id": client_id, "ok": False, "stage": "auth",
                "error": f"unexpected auth response: {auth_resp!r}"
            })
            writer.close()
            return

        # --- Command ---
        writer.write(command.encode())
        await writer.drain()
        cmd_resp = await asyncio.wait_for(reader.read(65536), timeout=15)
        t_done = time.perf_counter()

        results.append({
            "id": client_id,
            "ok": True,
            "connect_ms": (t_connected - t_start) * 1000,
            "auth_ms": (t_auth - t_connected) * 1000,
            "command_ms": (t_done - t_auth) * 1000,
            "total_ms": (t_done - t_start) * 1000,
            "response_bytes": len(cmd_resp),
        })

    except Exception as e:
        results.append({"id": client_id, "ok": False, "stage": "command", "error": str(e)})
    finally:
        writer.close()
        try:
            await writer.wait_closed()
        except Exception:
            pass


async def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=8095)
    parser.add_argument("--clients", type=int, default=150)
    parser.add_argument("--command", default="echo hello")
    # stagger launches slightly to mimic real-world connection bursts
    # rather than a single instant syscall storm; set 0 for max stress
    parser.add_argument("--stagger-ms", type=float, default=0)
    args = parser.parse_args()

    results = []
    tasks = []
    t0 = time.perf_counter()

    for i in range(args.clients):
        tasks.append(asyncio.create_task(
            run_client(i, args.host, args.port, args.command, results)
        ))
        if args.stagger_ms:
            await asyncio.sleep(args.stagger_ms / 1000)

    await asyncio.gather(*tasks)
    total_wall_s = time.perf_counter() - t0

    ok = [r for r in results if r["ok"]]
    failed = [r for r in results if not r["ok"]]

    print(f"\n--- Load test: {args.clients} clients against {args.host}:{args.port} ---")
    print(f"Wall time: {total_wall_s:.2f}s")
    print(f"Succeeded: {len(ok)}/{args.clients}")
    print(f"Failed:    {len(failed)}/{args.clients}")

    if ok:
        totals = [r["total_ms"] for r in ok]
        connects = [r["connect_ms"] for r in ok]
        cmds = [r["command_ms"] for r in ok]

        def pct(data, p):
            s = sorted(data)
            return s[int(len(s) * p / 100) - 1] if data else 0

        print("\nLatency (ms):")
        print(f"  connect : avg={statistics.mean(connects):.1f}  p95={pct(connects,95):.1f}  max={max(connects):.1f}")
        print(f"  command : avg={statistics.mean(cmds):.1f}  p95={pct(cmds,95):.1f}  max={max(cmds):.1f}")
        print(f"  total   : avg={statistics.mean(totals):.1f}  p95={pct(totals,95):.1f}  max={max(totals):.1f}")

    if failed:
        print("\nFirst few failures:")
        for r in failed[:10]:
            print(f"  client {r['id']}: stage={r['stage']} error={r['error']}")


if __name__ == "__main__":
    asyncio.run(main())