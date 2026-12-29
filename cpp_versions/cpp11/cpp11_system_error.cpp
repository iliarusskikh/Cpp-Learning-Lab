// https://en.cppreference.com/w/cpp/error/system_error
// error_code carries a portable error value plus the category that
// knows how to turn it into a message. system_error is the exception
// that wraps one.
#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <string>
#include <system_error>

int main()
{
    std::error_code missing(ENOENT, std::system_category());
    std::system_error error(missing, "open");
    std::string what = error.what();

    if (missing == std::errc::no_such_file_or_directory
        && missing.value() == ENOENT
        && what.find("open") != std::string::npos) {
        std::cout << "OK: system_error (" << what << ")\n";
        return 0;
    }
    return 0;
}
