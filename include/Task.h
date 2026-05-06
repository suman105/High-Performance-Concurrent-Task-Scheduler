#pragma once

#include <functional>
#include <chrono>

class Task {
public:
    enum class Priority {
        HIGH = 0,
        MEDIUM = 1,
        LOW = 2
    };

    std::function<void()> func;
    Priority priority;
    std::chrono::steady_clock::time_point executeAt;
    uint64_t taskId;

    Task(std::function<void()> f,
         Priority p,
         std::chrono::steady_clock::time_point t,
         uint64_t id)
        : func(std::move(f)),
          priority(p),
          executeAt(t),
          taskId(id) {}
};

class TaskComparator {
public:
    bool operator()(const Task& a, const Task& b) {
        if (a.executeAt == b.executeAt) {
            return static_cast<int>(a.priority) > static_cast<int>(b.priority);
        }

        return a.executeAt > b.executeAt;
    }
};