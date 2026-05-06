#include "TaskScheduler.h"

#include <iostream>
#include <vector>
#include <chrono>
#include <thread>

int heavyComputation(int id) {

    std::cout << "Task " << id
              << " running on thread "
              << std::this_thread::get_id()
              << std::endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    return id * id;
}

int main() {

    const size_t threadCount = std::thread::hardware_concurrency();

    TaskScheduler scheduler(threadCount);

    std::vector<std::future<int>> futures;

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 1; i <= 20; ++i) {

        auto future = scheduler.executeWithPriority(
            (i % 3 == 0)
                ? Task::Priority::HIGH
                : Task::Priority::MEDIUM,

            heavyComputation,
            i
        );

        futures.push_back(std::move(future));
    }

    auto delayedTask = scheduler.scheduleAfter(
        std::chrono::milliseconds(3000),
        []() {
            std::cout << "Delayed task executed after 3 seconds\n";
            return 100;
        }
    );

    int total = 0;

    for (auto& future : futures) {
        total += future.get();
    }

    std::cout << "\nTotal Result = " << total << std::endl;

    std::cout << "Delayed Task Result = "
              << delayedTask.get()
              << std::endl;

    auto end = std::chrono::high_resolution_clock::now();

    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end - start
    );

    std::cout << "\nExecution Time: "
              << duration.count()
              << " ms\n";

    scheduler.printMetrics();

    scheduler.shutdown();

    return 0;
}