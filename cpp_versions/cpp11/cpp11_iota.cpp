// https://en.cppreference.com/w/cpp/algorithm/iota
// std::iota fills a range with consecutive values.
// std::begin and std::end (C++11) accept both arrays and containers.
#include <iostream>
#include <iterator>
#include <numeric>

int main()
{
    int a[10];

    std::iota(std::begin(a), std::end(a), 0);

    for (auto i : a)
        std::cout << i << " ";
    std::cout << "\n";

    if (a[0] == 0 && a[9] == 9) {
        std::cout << "OK: iota\n";
        return 1;
    }
    return 0;
}
