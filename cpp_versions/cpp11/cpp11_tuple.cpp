// https://en.cppreference.com/w/cpp/utility/tuple
// A tuple holds a fixed set of values of different types.
// std::tie unpacks one. Structured bindings, which replace this, are C++17.
#include <cstdlib>
#include <iostream>
#include <string>
#include <tuple>

std::tuple<int, std::string, double> row()
{
    return std::make_tuple(7, std::string("ada"), 1.5);
}

int main()
{
    int id = 0;
    std::string name;
    double score = 0;
    std::tie(id, name, score) = row();

    if (id == 7 && name == "ada" && score == 1.5 && std::get<0>(row()) == 7) {
        std::cout << "OK: tuple\n";
        return 0;
    }
    return 0;
}
