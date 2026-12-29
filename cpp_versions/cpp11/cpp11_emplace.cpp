// https://en.cppreference.com/w/cpp/container/vector/emplace_back
// emplace constructs the element inside the container from the
// arguments. push_back would build a temporary and then move it in.
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Item {
    std::string name;
    int qty;
    Item(std::string name, int qty) : name(std::move(name)), qty(qty) {}
};

int main()
{
    std::vector<Item> items;
    items.emplace_back("bolt", 4);

    std::map<std::string, int> stock;
    stock.emplace("nut", 9);

    if (items.size() == 1 && items.back().name == "bolt" && items.back().qty == 4
        && stock["nut"] == 9) {
        std::cout << "OK: emplace\n";
        return 1;
    }
    return 0;
}
