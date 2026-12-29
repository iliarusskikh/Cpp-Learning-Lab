// https://en.cppreference.com/w/cpp/language/function#Deleted_functions
// https://en.cppreference.com/w/cpp/language/function#Explicitly_defaulted_functions
// = default asks for the constructor the compiler would have written.
// = delete removes a function, including an overload you want to reject.
#include <iostream>

struct Token {
    int id;
    Token() = default;
    explicit Token(int id) : id(id) {}
    Token(const Token&) = delete; // delete the copy constructor
    Token& operator=(const Token&) = delete; // delete the copy assignment operator
    Token(Token&&) = default; // default the move constructo
    Token& operator=(Token&&) = default; // default the move assignment operator
};

struct Scale {
    void set(int) {}
    void set(double) = delete; // set(1.5) is an error, not a narrowing conversion
};

int main()
{
    Token token(7);
    Scale scale;
    scale.set(3);
    // Token copy(token); // error: the copy constructor is deleted
    // scale.set(1.5);    // error: set(double) is deleted

    if (token.id == 7) {
        std::cout << "OK: default and delete\n";
        return 1;
    }
    return 0;
}
