#ifndef EVENT_LOOP_H
#define EVENT_LOOP_H

#include <functional>
#include <vector>

class EventLoop
{
public:
    using Task = std::function<void()>;

    void run();
    void addTask(Task task);
    void stop();

private:
    bool running = false;
    std::vector<Task> tasks;
};

#endif // EVENT_LOOP_H
