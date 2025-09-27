#include "EventLoop.h"
#include "Server.h"
#include <iostream>
#include <string>
#include <csignal>

static EventLoop *g_loop = nullptr;
static Server *g_server = nullptr;

// Signal handler for graceful shutdown
void signalHandler(int signum)
{
    std::cout << "\nReceived signal " << signum << ", shutting down..." << std::endl;
    if (g_server)
        g_server->stop();
    if (g_loop)
        g_loop->stop();
}

int main(int argc, char *argv[])
{
    int port = 8080; // default

    // Parse CLI args
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if ((arg == "--port" || arg == "-p") && i + 1 < argc)
        {
            port = std::stoi(argv[++i]);
        }
    }

    EventLoop loop;
    Server server(loop, port);

    // Assign globals for signal handler
    g_loop = &loop;
    g_server = &server;

    // Register signal handlers
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    server.start();
    std::cout << "Server running on port " << port << "...\n";

    loop.run();

    std::cout << "Shutdown complete." << std::endl;
    return 0;
}
