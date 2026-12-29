// https://en.cppreference.com/w/cpp/language/auto
// auto deduces a variable's type from its initializer.
// Plain auto copies. auto& and const auto& do not.
// Function return-type deduction (auto f()) is C++14; use a trailing
// return type when a C++11 function's return type should be deduced.
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main()
{
    auto n = 42;                       // int
    auto title = std::string("cpp11"); // std::string
    const auto& borrowed = title;      // const std::string&

    std::vector<int> xs{1, 2, 3};
    auto copied = xs.front();
    auto& slot = xs.front();
    copied = 9; // the vector is unchanged
    slot = 8;   // the vector changes

    // >> closes two templates. C++11 no longer requires a space between them.
    std::map<std::string, std::vector<int>> groups;
    groups["odds"].push_back(1);
    auto it = groups.find("odds");

    if (n == 42 && borrowed == "cpp11" && copied == 9 && xs.front() == 8
        && it != groups.end() && it->second.front() == 1) {
        std::cout << "OK: auto\n";
        return 1;
    }
    return 0;
}
