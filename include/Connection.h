#ifndef CONNECTION_H
#define CONNECTION_H

#include <string>

class Connection
{
public:
    Connection(int socket_fd);
    ~Connection();

    void handleRequest();

private:
    int socket_fd;
};

#endif // CONNECTION_H
