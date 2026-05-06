#pragma once

#include <atomic>
#include <iostream>

class Metrics {
public:
    std::atomic<uint64_t> submittedTasks{0};
    std::atomic<uint64_t> completedTasks{0};
    std::atomic<uint64_t> failedTasks{0};
    std::atomic<uint64_t> activeThreads{0};

    void print() {
        std::cout << "\n========== Metrics ==========" << std::endl;
        std::cout << "Submitted Tasks : " << submittedTasks.load() << std::endl;
        std::cout << "Completed Tasks : " << completedTasks.load() << std::endl;
        std::cout << "Failed Tasks    : " << failedTasks.load() << std::endl;
        std::cout << "Active Threads  : " << activeThreads.load() << std::endl;
        std::cout << "=============================\n" << std::endl;
    }
};