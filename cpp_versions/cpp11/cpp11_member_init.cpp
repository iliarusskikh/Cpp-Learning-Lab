// https://en.cppreference.com/w/cpp/language/data_members#Member_initialization
// A default member initializer is used when a constructor does not
// mention that member in its initializer list.
#include <iostream>

struct Config {
    int retries = 3;
    bool verbose = false;

    Config() = default;
    explicit Config(int retries) : retries(retries) {}
};

int main()
{
    Config defaults;
    Config custom(9);

    if (defaults.retries == 3 && defaults.verbose == false
        && custom.retries == 9 && custom.verbose == false) {
        std::cout << "OK: member initializers\n";
        return 1;
    }
    return 0;
}
