// https://en.cppreference.com/w/cpp/thread/thread
// https://en.cppreference.com/w/cpp/thread/lock_guard
// std::thread starts work that main must join (or detach) before the
// thread object is destroyed. lock_guard locks a mutex for the rest
// of the scope, including when the scope is left by an exception.
#include <cstdlib>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main()
{
    int counter = 0;
    std::mutex mutex;
    std::vector<std::thread> workers;

    for (int i = 0; i < 4; ++i) {
        workers.emplace_back([&counter, &mutex] {
            for (int n = 0; n < 1000; ++n) {
                std::lock_guard<std::mutex> lock(mutex);
                ++counter;
            }
        });
    }

    for (auto& worker : workers)
        worker.join();

    if (counter == 4000) {
        std::cout << "OK: thread and lock_guard\n";
        return 0;
    }
    return 0;
}
