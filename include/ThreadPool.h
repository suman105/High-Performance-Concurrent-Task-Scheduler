#pragma once

#include <vector>
#include <thread>
#include <future>
#include <functional>
#include <chrono>
#include <atomic>
#include <memory>
#include <iostream>

#include "SafeQueue.h"
#include "Task.h"
#include "Metrics.h"

class ThreadPool {
public:
    explicit ThreadPool(size_t threadCount = std::thread::hardware_concurrency())
        : shutdownFlag(false), taskCounter(0) {
        for (size_t i = 0; i < threadCount; ++i) {
            workers.emplace_back([this]() {
                while (!shutdownFlag.load() || !taskQueue.empty()) {
                    Task task(std::function<void()>(), Task::Priority::LOW,
                              std::chrono::steady_clock::now(), 0);

                    if (!taskQueue.tryPop(task)) {
                        std::this_thread::sleep_for(std::chrono::milliseconds(1));
                        continue;
                    }

                    auto now = std::chrono::steady_clock::now();
                    if (task.executeAt > now) {
                        // Not ready yet: requeue and wait a bit
                        taskQueue.push(task);
                        std::this_thread::sleep_for(std::chrono::milliseconds(1));
                        continue;
                    }

                    metrics.activeThreads.fetch_add(1);
                    try {
                        task.func();
                        metrics.completedTasks.fetch_add(1);
                    } catch (...) {
                        metrics.failedTasks.fetch_add(1);
                    }
                    metrics.activeThreads.fetch_sub(1);
                }
            });
        }
    }

    ~ThreadPool() {
        shutdown();
    }

    template<typename Func, typename... Args>
    auto submit(Task::Priority priority,
                std::chrono::milliseconds delay,
                Func&& func,
                Args&&... args)
        -> std::future<typename std::invoke_result<Func, Args...>::type>
    {
        using ReturnType = typename std::invoke_result<Func, Args...>::type;

        auto boundTask = std::bind(
            std::forward<Func>(func),
            std::forward<Args>(args)...
        );

        auto packagedTask = std::make_shared<std::packaged_task<ReturnType()>>(
            std::move(boundTask)
        );

        std::future<ReturnType> future = packagedTask->get_future();

        auto wrapper = [packagedTask]() {
            (*packagedTask)();
        };

        uint64_t id = taskCounter.fetch_add(1);

        Task task(
            wrapper,
            priority,
            std::chrono::steady_clock::now() + delay,
            id
        );

        taskQueue.push(task);

        metrics.submittedTasks.fetch_add(1);

        return future;
    }

    void shutdown() {
        bool expected = false;
        if (shutdownFlag.compare_exchange_strong(expected, true)) {
            taskQueue.notifyAll();

            for (auto& worker : workers) {
                if (worker.joinable()) {
                    worker.join();
                }
            }

            std::cout << "ThreadPool shutdown complete\n";
            metrics.print();
        }
    }

    void printMetrics() {
        metrics.print();
    }

    size_t queueSize() const {
        return taskQueue.size();
    }

private:
    SafeQueue<Task, std::vector<Task>, TaskComparator> taskQueue;
    std::vector<std::thread> workers;
    std::atomic<bool> shutdownFlag;
    std::atomic<uint64_t> taskCounter;
    Metrics metrics;
};