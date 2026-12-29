// https://en.cppreference.com/w/cpp/utility/functional/function
// https://en.cppreference.com/w/cpp/utility/functional/bind
// std::function stores any callable with a chosen signature.
// std::bind fixes some arguments now and leaves the rest for later.
// Bind copies its arguments; std::ref keeps a real reference instead.
// A lambda is usually the clearer choice. Bind remains the tool when
// you already have a function and only want to fill in an argument.
#include <functional>
#include <iostream>

int add(int a, int b)
{
    return a + b;
}

void increment(int& n)
{
    ++n;
}

struct Mul {
    int operator()(int a, int b) const { return a * b; }
};

int main()
{
    std::function<int(int, int)> op = add; // store the add function in the op variable; op is a function object that can be called with two int arguments and returns an int
    int sum = op(2, 3); // call the add function with 2 and 3

    op = Mul();
    int product = op(2, 3);

    using std::placeholders::_1;
    auto add10 = std::bind(add, _1, 10); // bind the add function to the first argument and 10
    int bound = add10(5);

    int value = 1;
    auto inc = std::bind(increment, std::ref(value)); // bind the increment function to the value variable
    inc();

    if (sum == 5 && product == 6 && bound == 15 && value == 2) {
        std::cout << "OK: function and bind\n";
        return 1;
    }
    return 0;
}
