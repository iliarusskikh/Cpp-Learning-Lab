// https://en.cppreference.com/w/cpp/language/noexcept_spec
// https://en.cppreference.com/w/cpp/utility/move_if_noexcept
// noexcept promises a function does not throw. Containers move from
// an element only when that move is noexcept; otherwise they copy,
// so a throw cannot lose the value. std::move_if_noexcept encodes that choice.
#include <cstdlib>
#include <iostream>
#include <type_traits>
#include <utility>

struct Fast {
    Fast() {}
    Fast(const Fast&) {}
    Fast(Fast&&) noexcept {}
};

struct Careful {
    Careful() {}
    Careful(const Careful&) {}
    Careful(Careful&&) {}
};

void quiet() noexcept {}
void loud() {}

int main()
{
    static_assert(noexcept(quiet()), "quiet does not throw"); // noexcept(quiet()) is true because quiet() does not throw
    static_assert(!noexcept(loud()), "loud may throw"); // noexcept(loud()) is false because loud() may throw
    static_assert(std::is_nothrow_move_constructible<Fast>::value, "Fast move is noexcept"); // std::is_nothrow_move_constructible<Fast>::value is true because Fast move is noexcept
    static_assert(!std::is_nothrow_move_constructible<Careful>::value, "Careful move may throw"); // std::is_nothrow_move_constructible<Careful>::value is false because Careful move may throw

    Fast fast;
    Careful careful;
    static_assert(std::is_rvalue_reference<decltype(std::move_if_noexcept(fast))>::value,
                  "Fast is moved");
    static_assert(std::is_lvalue_reference<decltype(std::move_if_noexcept(careful))>::value,
                  "Careful is copied");

    std::cout << "OK: noexcept\n";
    return 0;
}
