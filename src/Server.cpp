#include "Server.h"
#include "Connection.h"
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <iostream>

Server::Server(EventLoop &loop, int port)
    : loop(loop), port(port), running(false), server_fd(-1) {}

Server::~Server()
{
    if (server_fd != -1)
    {
        close(server_fd);
    }
}

void Server::start()
{
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        perror("socket failed");
        return;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("bind failed");
        return;
    }

    if (listen(server_fd, 10) < 0)
    {
        perror("listen failed");
        return;
    }

    running = true;
    loop.addTask([this]()
                 { acceptConnections(); });
}

void Server::stop()
{
    running = false;
    if (server_fd != -1)
    {
        close(server_fd);
        server_fd = -1;
    }
}

void Server::acceptConnections()
{
    if (!running)
        return;

    sockaddr_in client_addr{};
    socklen_t addr_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);

    if (client_fd >= 0)
    {
        Connection conn(client_fd);
        conn.handleRequest();
    }
}
