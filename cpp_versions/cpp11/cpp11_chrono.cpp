// https://en.cppreference.com/w/cpp/chrono
// <chrono> is a family of units, not a bag of integers. Adding a
// minute and 30 seconds yields 90 seconds.
// Duration literals such as 30s and 20ms are C++14. In C++11, write
// std::chrono::seconds(30).
#include <chrono>
#include <iostream>

int main()
{
    std::chrono::minutes one(1);
    std::chrono::seconds half(30);
    auto total = one + half;

    std::chrono::milliseconds as_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(half);

    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();

    if (total.count() == 90 && as_ms.count() == 30000 && end >= start) {
        std::cout << "OK: chrono\n";
        return 1;
    }
    return 0;
}
