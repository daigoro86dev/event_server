#ifndef SERVER_H
#define SERVER_H

#include "EventLoop.h"
#include <netinet/in.h>
#include <string>

class Server
{
public:
    Server(EventLoop &loop, int port);
    ~Server();

    void start();
    void stop();

private:
    int port;
    int server_fd;
    EventLoop &loop;
    bool running;

    void acceptConnections();
};

#endif // SERVER_H
