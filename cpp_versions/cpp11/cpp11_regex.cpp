// https://en.cppreference.com/w/cpp/regex
// std::regex compiles a pattern. regex_search finds it inside a larger
// string, and the match object holds each parenthesized group.
#include <iostream>
#include <regex>
#include <string>

int main()
{
    std::regex date("(\\d{4})-(\\d{2})-(\\d{2})");
    std::string text = "shipped 2026-11-15 ok";
    std::smatch match;

    if (std::regex_search(text, match, date)
        && match.size() == 4
        && match[1].str() == "2026"
        && match[2].str() == "11"
        && match[3].str() == "15") {
        std::cout << "OK: regex\n";
        return 1;
    }
    return 0;
}
