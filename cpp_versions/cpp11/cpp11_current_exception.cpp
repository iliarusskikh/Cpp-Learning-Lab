// https://en.cppreference.com/w/cpp/error/current_exception
// exception_ptr stores a caught exception so it can be rethrown later,
// including on another thread.
#include <array>
#include <exception>
#include <iostream>

void handle_error_ptr(std::exception_ptr err_ptr)
{
    try {
        if (err_ptr)
            std::rethrow_exception(err_ptr); // rethrow the exception
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << "\n";
    }
}

int main()
{
    std::array<int, 1> x = {{42}};
    std::exception_ptr err_ptr;

    try {
        std::cout << x.at(1) << "\n"; // throw an exception
    } catch (...) {
        err_ptr = std::current_exception(); // store the exception in the err_ptr variable
    }

    handle_error_ptr(err_ptr);

    if (!err_ptr) {
        std::cerr << "expected an exception_ptr\n";
        return 1;
    }

    std::cout << "OK: exception handled\n";
    return 0;
}
