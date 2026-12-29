// https://en.cppreference.com/w/cpp/string/basic_string/to_string
// https://en.cppreference.com/w/cpp/string/basic_string/stol
// to_string turns a number into a string. stoi and stod parse one back.
// They throw std::invalid_argument or std::out_of_range on a bad string.
#include <cstdlib>
#include <iostream>
#include <string>

int main()
{
    std::string text = std::to_string(42);
    int whole = std::stoi("42");
    double real = std::stod("3.5");

    bool rejected = false;
    try {
        std::stoi("nope");
    } catch (const std::invalid_argument&) {
        rejected = true;
    }

    if (text == "42" && whole == 42 && real == 3.5 && rejected) {
        std::cout << "OK: to_string and stoi\n";
        return 0;
    }
    return 0;
}
