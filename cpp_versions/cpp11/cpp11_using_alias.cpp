// https://en.cppreference.com/w/cpp/language/type_alias
// using introduces a type name. Unlike typedef, it can be a template.
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using Dictionary = std::map<std::string, int>;

template <typename T>
using Vec = std::vector<T>;

template <typename Key, typename Value>
using Map = std::map<Key, Value>;

int main()
{
    Dictionary ages;
    ages["ada"] = 36;

    Vec<int> xs;
    xs.push_back(1);

    Map<std::string, int> scores;
    scores["ada"] = 100;

    if (ages["ada"] == 36 && xs.front() == 1 && scores["ada"] == 100) {
        std::cout << "OK: using alias\n";
        return 0;
    }
    return 0;
}
