// https://en.cppreference.com/w/cpp/language/string_literal
// A raw string takes its characters as written. Backslashes and quotes
// do not need escapes. A custom delimiter is how a raw string holds )".
#include <iostream>
#include <string>

int main()
{
    std::string path = R"(C:\Users\ada\notes.txt)";
    std::string json = R"json({"ok": true})json";

    if (path == "C:\\Users\\ada\\notes.txt" && json == "{\"ok\": true}") {
        std::cout << "OK: raw string\n";
        return 1;
    }
    return 0;
}
