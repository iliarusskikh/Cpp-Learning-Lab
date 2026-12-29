// https://en.cppreference.com/w/cpp/language/attributes/noreturn
// [[noreturn]] tells the compiler this function does not return,
// so code after the call is not treated as reachable.
#include <iostream>
#include <stdexcept>
#include <string>

[[noreturn]] void fail(const char* message)
{
    throw std::runtime_error(message); // throw an exception and return control to the caller
}

int main()
{
    try {
        fail("stopped"); // since the function is [[noreturn]], the code after the call is not treated as reachable
        std::cerr << "fail() returned\n";
        return 0;
    } catch (const std::runtime_error& e) {
        // continue execution after the call to fail()
        // catch the exception and check if the message is "stopped"
        if (std::string(e.what()) == "stopped") {   
            std::cout << "OK: noreturn\n";
            return 1;
        }
    }
    return 0;
}
