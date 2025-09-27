#include "Connection.h"
#include <unistd.h>     // for close(), read()
#include <sys/socket.h> // for send()
#include <iostream>

Connection::Connection(int socket_fd) : socket_fd(socket_fd) {}

Connection::~Connection()
{
    if (socket_fd >= 0)
    {
        close(socket_fd);
    }
}

void Connection::handleRequest()
{
    char buffer[1024] = {0};
    int bytes_read = read(socket_fd, buffer, sizeof(buffer));
    if (bytes_read > 0)
    {
        std::string request(buffer, bytes_read);
        std::cout << "Received request:\n"
                  << request << std::endl;

        std::string response = "HTTP/1.1 200 OK\r\n"
                               "Content-Type: text/plain\r\n"
                               "Content-Length: 12\r\n\r\n"
                               "Hello World";
        send(socket_fd, response.c_str(), response.size(), 0);
    }
}
