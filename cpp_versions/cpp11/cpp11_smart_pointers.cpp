// https://en.cppreference.com/w/cpp/memory/unique_ptr
// https://en.cppreference.com/w/cpp/memory/shared_ptr
// https://en.cppreference.com/w/cpp/memory/weak_ptr
// unique_ptr has one owner. shared_ptr counts owners.
// weak_ptr watches a shared object without keeping it alive.
// std::make_shared is C++11. std::make_unique arrived in C++14,
// so a C++11 unique_ptr is built with new.
#include <iostream>
#include <memory>

struct Node {
    int value;
    explicit Node(int value) : value(value) {}
};

struct CountedDelete {
    int* hits;
    void operator()(int* p) const
    {
        ++*hits;
        delete p;
    }
};

int main()
{
    std::unique_ptr<Node> sole(new Node(1));
    std::unique_ptr<Node> taken(std::move(sole));

    std::shared_ptr<Node> first = std::make_shared<Node>(2);
    std::shared_ptr<Node> second = first;
    std::weak_ptr<Node> watch = first;
    long owners = first.use_count();
    bool alive = !watch.expired();
    second.reset(); // decrement the reference count
    first.reset();

    int hits = 0;
    {
        std::unique_ptr<int, CountedDelete> custom(new int(5), CountedDelete{&hits});
    }

    if (!sole && taken && taken->value == 1 && owners == 2 && alive
        && watch.expired() && hits == 1) {
        std::cout << "OK: smart pointers\n";
        return 1;
    }
    return 0;
}
