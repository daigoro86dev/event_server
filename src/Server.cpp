#include "Server.h"
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <iostream>
#include <algorithm>
#include <cerrno>

Server::Server(int port) : port(port), server_fd(-1), running(false) {}

Server::~Server()
{
    stop();
}

void Server::start()
{
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        perror("socket failed");
        return;
    }

    // make socket reusable
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // non-blocking server socket
    fcntl(server_fd, F_SETFL, O_NONBLOCK);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("bind failed");
        return;
    }

    if (listen(server_fd, SOMAXCONN) < 0)
    {
        perror("listen failed");
        return;
    }

    running = true;
}

void Server::stop()
{
    running = false;
    if (server_fd != -1)
    {
        close(server_fd);
        server_fd = -1;
    }
    connections.clear();
}

void Server::acceptConnection()
{
    sockaddr_in client_addr{};
    socklen_t addr_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);

    if (client_fd >= 0)
    {
        // make client non-blocking
        fcntl(client_fd, F_SETFL, O_NONBLOCK);
        connections.push_back(std::make_unique<Connection>(client_fd));
        std::cout << "New connection accepted, fd=" << client_fd << std::endl;
    }
}

void Server::runOnce()
{
    if (!running)
        return;

    fd_set readfds;
    FD_ZERO(&readfds);

    int max_fd = server_fd;
    FD_SET(server_fd, &readfds);

    for (auto &conn : connections)
    {
        FD_SET(conn->getFd(), &readfds);
        if (conn->getFd() > max_fd)
        {
            max_fd = conn->getFd();
        }
    }

    timeval timeout{};
    timeout.tv_sec = 0;
    timeout.tv_usec = 5000;

    int activity = select(max_fd + 1, &readfds, nullptr, nullptr, &timeout);

    if (activity < 0)
    {
        if (errno == EINTR)
        {
            // interrupted by signal, just return to loop
            return;
        }
        perror("select failed");
        running = false;
        return;
    }

    if (FD_ISSET(server_fd, &readfds))
    {
        acceptConnection();
    }

    connections.erase(
        std::remove_if(connections.begin(), connections.end(),
                       [&](std::unique_ptr<Connection> &conn)
                       {
                           if (FD_ISSET(conn->getFd(), &readfds))
                           {
                               return !conn->handleIO();
                           }
                           return false;
                       }),
        connections.end());
}