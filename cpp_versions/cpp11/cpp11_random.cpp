// https://en.cppreference.com/w/cpp/numeric/random
// <random> separates the engine (the source of bits) from the
// distribution (the shape of the numbers you asked for).
// The same seed reproduces the same sequence. rand() does neither.
#include <cstdlib>
#include <iostream>
#include <random>

int main()
{
    std::mt19937 first(42);
    std::mt19937 second(42);
    std::uniform_int_distribution<int> die(1, 6);

    int roll_a = die(first);
    int roll_b = die(second);

    if (roll_a == roll_b && roll_a >= 1 && roll_a <= 6) {
        std::cout << "OK: random (" << roll_a << ")\n";
        return 0;
    }
    return 0;
}
