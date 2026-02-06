#include "ThreadPool.h"
using namespace std;

ThreadPool::ThreadPool(size_t threads) : stop(false) {
    for (size_t i = 0; i < threads; ++i) {
        workers.emplace_back([this] {
            while (true) {
                function<void()> task;

                {
                    unique_lock<std::mutex> lock(queueMutex);
                    condition.wait(lock, [this] {
                        return stop || !tasks.empty();
                    });

                    if (stop && tasks.empty())
                        return;

                    task = std::move(tasks.front());
                    tasks.pop();
                }

                task(); // execute outside lock
            }
        });
    }
}

void ThreadPool::enqueue(std::function<void()> task) {
    {
        unique_lock<mutex> lock(queueMutex);

        if (stop)
            throw std::runtime_error("enqueue on stopped ThreadPool");

        tasks.push(std::move(task));
    }
    condition.notify_one();
}

ThreadPool::~ThreadPool() {
    {
        unique_lock< mutex> lock(queueMutex);
        stop = true;
    }

    condition.notify_all();

    for (thread &worker : workers)
        worker.join();
}