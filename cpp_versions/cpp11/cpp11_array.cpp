// https://en.cppreference.com/w/cpp/container/array
// std::array is a fixed-size container with the interface of a vector
// and the storage of a C array. The size is part of the type.
#include <array>
#include <iostream>

int main()
{
    std::array<int, 3> values = {{1, 2, 3}};

    if (values.size() == 3 && values.front() == 1 && values.at(1) == 2 && values.back() == 3) {
        std::cout << "OK: array\n";
        return 0;
    }
    return 0;
}
