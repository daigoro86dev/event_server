#include "Connection.h"
#include <unistd.h>
#include <sys/socket.h>
#include <iostream>

Connection::Connection(int socket_fd) : socket_fd(socket_fd) {}

Connection::~Connection()
{
    if (socket_fd >= 0)
    {
        close(socket_fd);
    }
}

int Connection::getFd() const
{
    return socket_fd;
}

bool Connection::handleIO()
{
    char temp[1024];
    int bytes_read = recv(socket_fd, temp, sizeof(temp), 0);

    if (bytes_read <= 0)
    {
        // client closed or error
        return false;
    }

    buffer.append(temp, bytes_read);

    // Check if we've reached end of HTTP headers
    if (!responded && buffer.find("\r\n\r\n") != std::string::npos)
    {
        std::cout << "Request received (fd=" << socket_fd << "):\n"
                  << buffer << std::endl;

        std::string body = "Hello World";
        std::string response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: " +
            std::to_string(body.size()) + "\r\n"
                                          "Connection: close\r\n"
                                          "\r\n" +
            body;

        send(socket_fd, response.c_str(), response.size(), 0);
        responded = true;

        // For now, close after responding
        return false;
    }

    return true; // keep alive until we send response
}
