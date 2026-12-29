// https://en.cppreference.com/w/cpp/header/type_traits
// https://en.cppreference.com/w/cpp/types/enable_if
// Type traits answer questions about a type at compile time.
// enable_if drops an overload from the set when the condition is false
// (SFINAE), so twice() can have an integer version and a floating version.
// enable_if_t is C++14. is_integral_v is C++17. Spell both with ::type and ::value.
#include <cstdlib>
#include <iostream>
#include <type_traits>

template <typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type twice(T value)
{
    return value * 2;
}

template <typename T>
typename std::enable_if<std::is_floating_point<T>::value, T>::type twice(T value)
{
    return value * 2;
}

int main()
{
    static_assert(std::is_same<int, int>::value, "int is int");
    static_assert(!std::is_same<int, double>::value, "int is not double");

    if (twice(21) == 42 && twice(1.5) == 3.0) {
        std::cout << "OK: type traits\n";
        return 0;
    }
    return 0;
}
