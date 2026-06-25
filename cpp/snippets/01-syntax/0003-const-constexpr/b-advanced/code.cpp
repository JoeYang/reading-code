#include <iostream>
#include <array>

// constexpr: may be evaluated at compile time (or run time).
constexpr int square(int n) { return n * n; }

// consteval: MUST be evaluated at compile time (an immediate function).
consteval int cube(int n) { return n * n * n; }

// constinit: guarantees this static is initialized at compile time
// (rules out the static-initialization-order problem).
constinit int g_start = square(4);   // 16, at compile time

int main() {
    constexpr int s = square(5);          // 25, at compile time
    std::array<int, square(3)> arr{};     // size 9 — needs a compile-time value
    constexpr int c = cube(2);            // 8, forced at compile time

    std::cout << "s        = " << s << '\n';            // 25
    std::cout << "arr.size = " << arr.size() << '\n';   // 9
    std::cout << "c        = " << c << '\n';            // 8
    std::cout << "g_start  = " << g_start << '\n';      // 16
    return 0;
}
