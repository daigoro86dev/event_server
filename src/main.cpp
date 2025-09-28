#include "Server.h"
#include <iostream>
#include <string>
#include <csignal>

static Server *g_server = nullptr;

void signalHandler(int signum)
{
    std::cout << "\nReceived signal " << signum << ", shutting down..." << std::endl;
    if (g_server)
        g_server->stop();
}

int main(int argc, char *argv[])
{
    int port = 8080;

    // CLI arg parsing
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if ((arg == "--port" || arg == "-p") && i + 1 < argc)
        {
            port = std::stoi(argv[++i]);
        }
    }

    Server server(port);
    g_server = &server;

    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    server.start();
    std::cout << "Server running on port " << port << "...\n";

    while (true)
    {
        server.runOnce();
    }

    std::cout << "Shutdown complete." << std::endl;
    return 0;
}
