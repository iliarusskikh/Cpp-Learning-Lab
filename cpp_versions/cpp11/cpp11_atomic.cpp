// https://en.cppreference.com/w/cpp/atomic/atomic
// atomic<int> makes the increment indivisible. A plain int shared by
// these two threads would be a data race.
// join() synchronizes with the worker, so the load below sees both adds.
#include <atomic>
#include <iostream>
#include <thread>

int main()
{
    std::atomic<int> counter(0);

    std::thread left([&counter] {
        for (int i = 0; i < 1000; ++i)
            counter.fetch_add(1, std::memory_order_relaxed);
    });
    std::thread right([&counter] {
        for (int i = 0; i < 1000; ++i)
            counter.fetch_add(1, std::memory_order_relaxed);
    });

    left.join();
    right.join();

    if (counter.load() == 2000) {
        std::cout << "OK: atomic\n";
        return 1;
    }
    return 0;
}
