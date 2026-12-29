// https://en.cppreference.com/w/cpp/container/unordered_map
// unordered_map finds a key by its hash. Use it when you need lookup
// and do not need the keys in sorted order. std::map is the ordered tree.
#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_map>

int main()
{
    std::unordered_map<std::string, int> counts;
    counts.emplace("apple", 2);
    counts["pear"] = 5;
    counts["apple"] += 1;

    std::unordered_map<std::string, int>::iterator it = counts.find("apple");
    bool missing = counts.find("plum") == counts.end();

    if (it != counts.end() && it->second == 3 && counts["pear"] == 5 && missing) {
        std::cout << "OK: unordered_map\n";
        return 0;
    }
    return 0;
}
