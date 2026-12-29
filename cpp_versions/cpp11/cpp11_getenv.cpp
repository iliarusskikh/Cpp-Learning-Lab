// https://en.cppreference.com/w/cpp/utility/program/getenv
// getenv itself is the C library function. This file keeps a small
// portable wrapper that the rest of the lab can build on every platform.
#include <iostream>
#include <string>

std::string get_env_var(const std::string& key)
{
    const char* val = std::getenv(key.c_str());
    return val ? std::string(val) : std::string();
}

std::string get_home_dir()
{
#ifdef _WIN32
    return get_env_var("USERPROFILE");
#else
    return get_env_var("HOME");
#endif
}

int main()
{
    std::string home_dir = get_home_dir();
    if (home_dir.empty()) {
        std::cerr << "get_home_dir() failed\n";
        return 1;
    }

    // Same role as Python's os.getenv("API_KEY"): the value is whatever
    // the process was given, and a missing name comes back empty.
    std::string api_key = get_env_var("API_KEY");

    std::cout << "home directory: " << home_dir << "\n";
    if (api_key.empty())
        std::cout << "API_KEY is not set\n";
    else
        std::cout << "API_KEY length: " << api_key.size() << "\n";
    return 0;
}
