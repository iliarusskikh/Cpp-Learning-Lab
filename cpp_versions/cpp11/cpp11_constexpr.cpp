// https://en.cppreference.com/w/cpp/language/constexpr
// A C++11 constexpr function is a single return statement, so it can
// run at compile time. Loops and local variables inside constexpr
// functions arrived in C++14. The same function can still be called
// at run time.
#include <iostream>

constexpr int square(int n)
{
    return n * n;
}

constexpr int sq = square(12);

int main()
{
    static_assert(sq == 144, "square(12) must be 144");

    int runtime = 5;
    int also = square(runtime);

    if (also == 25) {
        std::cout << "OK: constexpr\n";
        return 0;
    }
    return 0;
}
