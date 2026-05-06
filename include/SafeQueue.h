#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>

template<typename T, typename Container, typename Comparator>
class SafeQueue {
private:
    std::priority_queue<T, Container, Comparator> queue;
    mutable std::mutex mutex;
    std::condition_variable condition;

public:
    void push(const T& value) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            queue.push(value);
        }

        condition.notify_one();
    }

    bool tryPop(T& value) {
        std::lock_guard<std::mutex> lock(mutex);

        if (queue.empty()) {
            return false;
        }

        value = queue.top();
        queue.pop();
        return true;
    }

    void waitAndPop(T& value) {
        std::unique_lock<std::mutex> lock(mutex);

        condition.wait(lock, [this]() {
            return !queue.empty();
        });

        value = queue.top();
        queue.pop();
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex);
        return queue.empty();
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex);
        return queue.size();
    }

    void notifyAll() {
        condition.notify_all();
    }
};