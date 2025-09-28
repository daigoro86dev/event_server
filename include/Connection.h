#ifndef CONNECTION_H
#define CONNECTION_H

#include <string>

class Connection
{
public:
    explicit Connection(int socket_fd);
    ~Connection();

    int getFd() const;
    bool handleIO(); // returns false if connection should close

private:
    int socket_fd;
    std::string buffer;
    bool responded = false;
};

#endif // CONNECTION_H
