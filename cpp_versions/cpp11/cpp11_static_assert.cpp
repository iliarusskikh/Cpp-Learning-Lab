// https://en.cppreference.com/w/cpp/language/static_assert
// static_assert fails compilation when its condition is false.
// The message argument is required in C++11 (it became optional in C++17).
// The _v variable templates (std::is_trivial_v) are C++17; use ::value.
#include <cstdint>
#include <iostream>
#include <type_traits>

template <typename T>
struct Storage {
    static_assert(std::is_trivial<T>::value, "Storage requires a trivial type");
    T value;
};

int main()
{
    static_assert(sizeof(std::uint32_t) == 4, "uint32_t is 4 bytes");

    Storage<int> stored;
    stored.value = 7;

    if (stored.value == 7) {
        std::cout << "OK: static_assert\n";
        return 1;
    }
    return 0;
}
