// https://en.cppreference.com/w/cpp/language/move_constructor
// https://en.cppreference.com/w/cpp/utility/move
// A named object is an lvalue, even when the parameter type is T&&.
// std::move turns it into an rvalue so the move overload can run.
// The moved-from object stays valid; this Buffer leaves it empty.
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

int sink(const std::string&) { return 1; } // lvalue: copy
int sink(std::string&&) { return 2; }      // rvalue: steal

struct Buffer {
    int* data;
    std::size_t size;

    explicit Buffer(std::size_t n) : data(new int[n]()), size(n) {}

    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    Buffer(Buffer&& other) noexcept : data(other.data), size(other.size)
    {
        other.data = nullptr;
        other.size = 0;
    }

    Buffer& operator=(Buffer&& other) noexcept
    {
        if (this != &other) {
            delete[] data;
            data = other.data;
            size = other.size;
            other.data = nullptr;
            other.size = 0;
        }
        return *this;
    }

    ~Buffer() { delete[] data; }
};

int main()
{
    std::string name = "ada";
    int from_lvalue = sink(name); // copy
    int from_moved = sink(std::move(name)); // move
    int from_temp = sink(std::string("temp")); // move

    Buffer src(4); // lvalue
    Buffer dst(std::move(src)); // move

    if (from_lvalue == 1 && from_moved == 2 && from_temp == 2
        && dst.size == 4 && dst.data != nullptr && src.data == nullptr) {
        std::cout << "OK: move\n";
        return 1;
    }
    return 0;
}
