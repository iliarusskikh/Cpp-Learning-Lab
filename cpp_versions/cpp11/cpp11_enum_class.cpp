// https://en.cppreference.com/w/cpp/language/enum
// enum class scopes its names and does not convert to int on its own,
// so two enumerations can both have an enumerator called green.
#include <iostream>

enum class Color { red, green, blue };
enum class Alert { green, yellow, red };

enum class Bit : unsigned {
    read = 1,
    write = 2,
    exec = 4
};

int main()
{
    Color color = Color::green;
    Alert alert = Alert::green;
    // int n = color; // error: no implicit conversion to int

    unsigned flags = static_cast<unsigned>(Bit::read) | static_cast<unsigned>(Bit::write);

    if (color == Color::green && alert == Alert::green && flags == 3) {
        std::cout << "OK: enum class\n";
        return 1;
    }
    return 0;
}
