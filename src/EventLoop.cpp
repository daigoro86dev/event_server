#include "EventLoop.h"
#include <thread>
#include <chrono>

void EventLoop::run()
{
    running = true;
    while (running)
    {
        for (auto &task : tasks)
        {
            task();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void EventLoop::addTask(Task task)
{
    tasks.push_back(task);
}

void EventLoop::stop()
{
    running = false;
}
