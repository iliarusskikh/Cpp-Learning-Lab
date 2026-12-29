// https://en.cppreference.com/w/cpp/language/parameter_pack
// https://en.cppreference.com/w/cpp/utility/forward
// A parameter pack accepts any number of arguments. C++11 expands it
// by recursion (or into a braced list). Fold expressions are C++17.
// std::forward preserves the value category so arguments can be moved
// into a new object. std::make_unique, which does this, is C++14.
#include <cstdlib>
#include <iostream>
#include <memory>
#include <utility>

int total()
{
    return 0;
}

template <typename T, typename... Rest>
int total(T first, Rest... rest)
{
    return static_cast<int>(first) + total(rest...);
}

struct Point {
    int x;
    int y;
    Point(int x, int y) : x(x), y(y) {}
};

template <typename T, typename... Args>
std::unique_ptr<T> own(Args&&... args)
{
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

int main()
{
    std::unique_ptr<Point> point = own<Point>(3, 4);

    if (total(1, 2, 3, 4) == 10 && point && point->x == 3 && point->y == 4) {
        std::cout << "OK: variadic templates\n";
        return 0;
    }
    return 0;
}
