// https://en.cppreference.com/w/cpp/language/initializer_list#Delegating_constructor
// https://en.cppreference.com/w/cpp/language/using_declaration#Inheriting_constructors
// A delegating constructor calls another constructor of the same class.
// using Base::Base; a derived class inherits the base constructors.
#include <iostream>

struct Point {
    int x;
    int y;

    Point(int x, int y) : x(x), y(y) {}
    Point() : Point(0, 0) {}
    explicit Point(int value) : Point(value, value) {}
};

struct Labeled : Point {
    using Point::Point; // inherit the base constructors
};

int main()
{
    Point origin;
    Point square(3);
    Labeled named(1, 2);
    Labeled also(4);

    if (origin.x == 0 && origin.y == 0 && square.x == 3 && square.y == 3
        && named.x == 1 && named.y == 2 && also.x == 4 && also.y == 4) {
        std::cout << "OK: delegating and inheriting constructors\n";
        return 1;
    }
    return 0;
}
