// https://en.cppreference.com/w/cpp/language/range-for
// Range-for walks every element of an array or a container.
// Bind by value to copy, by reference to modify, and by const
// reference when the element should only be read.
#include <iostream>
#include <vector>

int main()
{
    int raw[] = {1, 2, 3, 4};
    int sum = 0;
    for (int x : raw) // bind by value to copy
        sum += x;

    std::vector<int> xs{1, 2, 3, 4}; 
    for (int& x : xs) // bind by reference to modify
        x *= 2;

    int doubled = 0;
    for (const int& x : xs) // const reference when the element should only be read
        doubled += x;

    if (sum == 10 && doubled == 20) {
        std::cout << "OK: range-for\n";
        return 1;
    }
    return 0;
}
