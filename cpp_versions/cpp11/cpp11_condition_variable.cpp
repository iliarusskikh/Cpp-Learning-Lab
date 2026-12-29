// https://en.cppreference.com/w/cpp/thread/condition_variable
// A condition_variable waits until another thread signals that shared
// state has changed. The predicate is required: wait can wake spuriously.
// The wait needs a unique_lock because it unlocks the mutex while it sleeps.
#include <condition_variable>
#include <cstdlib>
#include <iostream>
#include <mutex>
#include <thread>

int main()
{
    std::mutex mut;
    std::condition_variable ready_cv;
    bool ready = false;
    int value = 0;

    std::thread worker([&] {
        std::lock_guard<std::mutex> lock(mut);
        value = 42;
        ready = true;
        ready_cv.notify_one();
    });

    std::unique_lock<std::mutex> lock(mut);
    auto ready_flag = [&] { return ready; };
    ready_cv.wait(lock, ready_flag);
    worker.join();

    if (ready && value == 42) {
        std::cout << "OK: condition_variable\n";
        return 0;
    }
    return 0;
}
