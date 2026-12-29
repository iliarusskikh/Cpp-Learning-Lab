// https://en.cppreference.com/w/cpp/language/lambda
// A lambda is a function object written where it is used.
// C++11 lambdas name every parameter type. Generic lambdas
// (auto parameters) and init-capture ([n = 0]) are C++14.
// std::erase_if is C++20, so the erase-remove idiom is the C++11 way.
#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    int offset = 10;
    auto add = [offset](int x) { return x + offset; };

    int start = 0;
    auto next = [start]() mutable { return ++start; }; // mutable is used to modify the captured variable

    std::vector<int> xs{1, 2, 3, 4, 5};
    int threshold = 3;
    xs.erase(std::remove_if(xs.begin(), xs.end(),
                            [threshold](int x) { return x < threshold; }),
             xs.end());

    int first = next();
    int second = next();

    if (add(5) == 15 && first == 1 && second == 2 && xs.size() == 3 && xs.front() == 3) {
        std::cout << "OK: lambda\n";
        return 1;
    }
    return 0;
}
