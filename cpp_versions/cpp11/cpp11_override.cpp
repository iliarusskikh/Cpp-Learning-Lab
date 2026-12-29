// https://en.cppreference.com/w/cpp/language/override
// https://en.cppreference.com/w/cpp/language/final
// override: this function must override a virtual function.
// final: nothing further may override it, or derive from a final class.
#include <cstdlib>
#include <iostream>

struct Base {
    virtual int id() const { return 1; }
    virtual int kind() const { return 0; }
    virtual ~Base() {}
};

struct Derived : Base {
    int id() const override { return 2; }
    // int Id() const override { return 2; } // error: does not override Base::id
};

struct Sealed final : Derived {
    int kind() const final { return 7; }
};

// struct Further : Sealed {}; // error: Sealed is final

int main()
{
    Derived derived;
    const Base& base = derived;
    Sealed sealed;

    if (base.id() == 2 && sealed.kind() == 7 && sealed.id() == 2) {
        std::cout << "OK: override and final\n";
        return 0;
    }
    return 0;
}
