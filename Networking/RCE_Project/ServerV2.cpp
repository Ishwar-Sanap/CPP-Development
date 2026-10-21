#include <iostream>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <unordered_map>
#include <mutex>
#include "ctpl_stl.h"
using namespace std;

#define PORT_NUMBER 8095
#define BACKLOG_SIZE 128
#define BUFFER_SIZE 4096
#define MAX_EVENTS 128

const int ERR_INVALID_USER = 101;
const int VALID_USER = 100;

// ---- Per-client state ----
struct ClientState
{
    int fd;
    bool authenticated = false;
};

static unordered_map<int, ClientState> clients;
static mutex clientsMutex; // guards `clients` + epoll_ctl calls from worker threads

static int epfd;
static ctpl::thread_pool *workerPool;

// ---------------------------------------------------------

void setNonBlocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

bool isValidUser(const string &credentials)
{
    size_t pos = credentials.find(" ");
    if (pos == string::npos)
        return false;

    string name = credentials.substr(0, pos);
    string pass = credentials.substr(pos + 1);

    // strip any trailing newline from pass
    while (!pass.empty() && (pass.back() == '\n' || pass.back() == '\r'))
        pass.pop_back();

    return (name == "Admin" && pass == "Admin@123");
}

void closeClient(int fd)
{
    lock_guard<mutex> lock(clientsMutex);
    epoll_ctl(epfd, EPOLL_CTL_DEL, fd, nullptr);
    close(fd);
    clients.erase(fd);
    cout << "Client disconnected fd=" << fd << endl;
}

void rearm(int fd)
{
    epoll_event ev{};
    ev.events = EPOLLIN | EPOLLONESHOT;
    ev.data.fd = fd;

    lock_guard<mutex> lock(clientsMutex);
    if (clients.find(fd) == clients.end())
        return; // already closed by another path

    if (epoll_ctl(epfd, EPOLL_CTL_MOD, fd, &ev) < 0)
    {
        // fd likely already gone; nothing more to do
    }
}

void sendAll(int fd, const string &data)
{
    // Socket is non-blocking, so send() can short-write or return EAGAIN.
    // For simplicity we retry; for very large payloads switch to an
    // EPOLLOUT-driven write queue instead of looping here.
    size_t totalSent = 0;
    while (totalSent < data.size())
    {
        ssize_t n = send(fd, data.c_str() + totalSent, data.size() - totalSent, 0);
        if (n > 0)
        {
            totalSent += n;
        }
        else if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
        {
            usleep(1000); // brief backoff; fine for small command output
        }
        else
        {
            break; // real error / connection gone
        }
    }
}

// Runs on a worker thread from the pool: does the blocking work
// (auth check or popen) so the epoll thread is never blocked.
void processCommand(int /*workerId*/, int fd, string command)
{
    {
        lock_guard<mutex> lock(clientsMutex);
        auto it = clients.find(fd);
        if (it == clients.end())
            return; // client closed in the meantime
    }

    bool authenticated;
    {
        lock_guard<mutex> lock(clientsMutex);
        authenticated = clients[fd].authenticated;
    }

    if (!authenticated)
    {
        if (isValidUser(command))
        {
            lock_guard<mutex> lock(clientsMutex);
            clients[fd].authenticated = true;
            string res = to_string(VALID_USER);
            sendAll(fd, res);
            cout << "Client authenticated fd=" << fd << endl;
        }
        else
        {
            string res = to_string(ERR_INVALID_USER);
            sendAll(fd, res);
        }
        rearm(fd);
        return;
    }

    if (command.find(";") != string::npos || command.find("|") != string::npos)
    {
        string err_msg = "Error: Command chaining not allowed.\n";
        sendAll(fd, err_msg);
        cout << "Rejected malicious command on fd=" << fd << ": " << command << endl;
        closeClient(fd);
        return;
    }

    cout << "Executing [fd=" << fd << "]: " << command << endl;

    FILE *pipe_fp = popen(command.c_str(), "r");
    if (!pipe_fp)
    {
        string err_msg = "Error: failed to execute command.\n";
        sendAll(fd, err_msg);
        rearm(fd);
        return;
    }

    char pipe_buffer[BUFFER_SIZE];
    string output;
    while (fgets(pipe_buffer, BUFFER_SIZE, pipe_fp) != nullptr)
        output += pipe_buffer;

    pclose(pipe_fp);

    if (output.empty())
        output = "Command executed, but no output produced\n";

    sendAll(fd, output);
    rearm(fd); // ready for this client's next command
}

// Runs on the epoll thread. Reads what's available and, if a full
// message is present, hands it off to the pool instead of blocking here.
void handleReadable(int fd)
{
    char buffer[BUFFER_SIZE];
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);

    if (bytesRead <= 0)
    {
        if (bytesRead < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
        {
            rearm(fd); // spurious wake, nothing to do
            return;
        }
        closeClient(fd);
        return;
    }

    buffer[bytesRead] = '\0';
    string command(buffer);

    // fd stays disarmed (EPOLLONESHOT) until the worker re-arms it,
    // so no second thread can pick up this same connection meanwhile.
    workerPool->push(processCommand, fd, command);
}

void acceptNewClients(int listen_fd)
{
    while (true)
    {
        sockaddr_in client_addr{};
        socklen_t addr_len = sizeof(client_addr);
        int client_fd = accept(listen_fd, (sockaddr *)&client_addr, &addr_len);

        if (client_fd < 0)
        {
            // EAGAIN/EWOULDBLOCK means no more pending connections right now
            break;
        }

        setNonBlocking(client_fd);

        {
            lock_guard<mutex> lock(clientsMutex);
            clients[client_fd] = ClientState{client_fd, false};
        }

        epoll_event ev{};
        ev.events = EPOLLIN | EPOLLONESHOT;
        ev.data.fd = client_fd;
        epoll_ctl(epfd, EPOLL_CTL_ADD, client_fd, &ev);

        cout << "Client connected fd=" << client_fd << endl;
    }
}

int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        cout << "Socket creation failed\n";
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));
    setNonBlocking(server_fd);

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT_NUMBER);

    if (bind(server_fd, (sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        cout << "Bind failed\n";
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, BACKLOG_SIZE) < 0)
    {
        cout << "Listen failed\n";
        close(server_fd);
        return 1;
    }

    epfd = epoll_create1(0);
    if (epfd < 0)
    {
        cout << "epoll_create1 failed\n";
        return 1;
    }

    epoll_event listenEv{};
    listenEv.events = EPOLLIN; // listen fd is not one-shot: we want repeated accept notifications
    listenEv.data.fd = server_fd;
    epoll_ctl(epfd, EPOLL_CTL_ADD, server_fd, &listenEv);

    ctpl::thread_pool pool(8); // worker threads: run popen() off the epoll thread
    workerPool = &pool;

    epoll_event events[MAX_EVENTS];
    cout << "Server listening on port: " << PORT_NUMBER << endl;

    while (true)
    {
        int n = epoll_wait(epfd, events, MAX_EVENTS, -1);
        if (n < 0)
        {
            if (errno == EINTR)
                continue;
            cout << "epoll_wait failed\n";
            break;
        }

        for (int i = 0; i < n; ++i)
        {
            int fd = events[i].data.fd;
            uint32_t ev = events[i].events;

            if (fd == server_fd)
            {
                acceptNewClients(server_fd);
                continue;
            }

            if (ev & (EPOLLHUP | EPOLLERR))
            {
                closeClient(fd);
                continue;
            }

            if (ev & EPOLLIN)
            {
                handleReadable(fd); // offloads actual command work to the pool
            }
        }
    }

    close(server_fd);
    close(epfd);
    return 0;
}