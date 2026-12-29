// https://en.cppreference.com/w/cpp/language/decltype
// decltype yields the type of an expression. A parenthesized name
// is an lvalue, so decltype((n)) is a reference.
// Trailing return types let a function name its return type after
// the parameters, which is where a C++11 template can use decltype.
#include <iostream>
#include <type_traits>

template <typename A, typename B>
auto add(A a, B b) -> decltype(a + b) //с++11 ,с++14 auto add(A a, B b) 
{
    return a + b;
}

int main()
{
    int n = 1;
    decltype(n) copy = 2;     // int
    decltype((n)) alias = n;  // int&
    alias = 5;

    auto mixed = add(1, 2.5);
    static_assert(std::is_same<decltype(mixed), double>::value, "int + double is double");

    if (n == 5 && copy == 2 && mixed == 3.5) {
        std::cout << "OK: decltype\n";
        return 1;
    }
    return 0;
}
