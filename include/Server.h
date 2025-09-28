#ifndef SERVER_H
#define SERVER_H

#include <netinet/in.h>
#include <vector>
#include <memory>
#include "Connection.h"

class Server
{
public:
    Server(int port);
    ~Server();

    void start();
    void stop();
    void runOnce(); // process one iteration of events

private:
    int port;
    int server_fd;
    bool running;

    std::vector<std::unique_ptr<Connection>> connections;

    void acceptConnection();
};

#endif // SERVER_H
