#pragma once

#include "ThreadPool.h"

class TaskScheduler {
private:
    ThreadPool pool;

public:
    explicit TaskScheduler(size_t threadCount)
        : pool(threadCount) {}

    template<typename Func, typename... Args>
    auto execute(Func&& func, Args&&... args) {

        return pool.submit(
            Task::Priority::MEDIUM,
            std::chrono::milliseconds(0),
            std::forward<Func>(func),
            std::forward<Args>(args)...
        );
    }

    template<typename Func, typename... Args>
    auto executeWithPriority(Task::Priority priority,
                             Func&& func,
                             Args&&... args) {

        return pool.submit(
            priority,
            std::chrono::milliseconds(0),
            std::forward<Func>(func),
            std::forward<Args>(args)...
        );
    }

    template<typename Func, typename... Args>
    auto scheduleAfter(std::chrono::milliseconds delay,
                       Func&& func,
                       Args&&... args) {

        return pool.submit(
            Task::Priority::MEDIUM,
            delay,
            std::forward<Func>(func),
            std::forward<Args>(args)...
        );
    }

    void shutdown() {
        pool.shutdown();
    }

    void printMetrics() {
        pool.printMetrics();
    }
};