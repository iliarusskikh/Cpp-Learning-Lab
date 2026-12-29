// https://en.cppreference.com/w/cpp/language/list_initialization
// Braces initialize objects and containers, and they reject narrowing
// conversions that parentheses would allow.
#include <initializer_list>
#include <iostream>
#include <vector>

struct Widget {
    int n;
    Widget() : n(1) {}
};

int sum(std::initializer_list<int> values)
{
    int total = 0;
    for (int value : values)
        total += value;
    return total;
}

int main()
{
    Widget value{};
    // Widget function(); // declares a function, not a Widget

    int x{5};
    int y = {6};
    // int bad{3.14}; // error: narrowing conversion is not allowed

    std::vector<int> xs{1, 2, 3, 4};

    if (value.n == 1 && x == 5 && y == 6 && xs.size() == 4 && sum({10, 20, 30}) == 60) {
        std::cout << "OK: initializer list\n";
        return 1;
    }
    return 0;
}
