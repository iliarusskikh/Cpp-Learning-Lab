// https://en.cppreference.com/w/cpp/thread/async
// https://en.cppreference.com/w/cpp/thread/future
// https://en.cppreference.com/w/cpp/thread/promise
// std::async runs a function and hands back a future. Pass
// std::launch::async to require another thread; the default policy
// is allowed to wait until get() is called.
// A promise is the other half of a future you fill in yourself.
#include <future>
#include <iostream>

int add(int a, int b)
{
    return a + b;
}

int main()
{
    std::future<int> sum = std::async(std::launch::async, add, 20, 22);

    std::promise<int> promised;
    std::future<int> from_promise = promised.get_future();
    promised.set_value(7);

    if (sum.get() == 42 && from_promise.get() == 7) {
        std::cout << "OK: async, future, promise\n";
        return 1;
    }
    return 0;
}
