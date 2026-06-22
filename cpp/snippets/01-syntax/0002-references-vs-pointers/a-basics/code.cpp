#include <iostream>

int main() {
    int x = 10;
    int& r = x;       // r is an alias for x: bound once, can never re-bind
    r = 20;           // writes through the alias -> x becomes 20
    std::cout << "x = " << x << '\n';     // 20

    int y = 5;
    int* p = &x;      // p points at x
    std::cout << "*p = " << *p << '\n';   // 20
    p = &y;           // a pointer CAN be reseated to point elsewhere
    std::cout << "*p = " << *p << '\n';   // 5
    *p = 99;          // write through the pointer -> y becomes 99
    std::cout << "y = " << y << '\n';     // 99

    int* np = nullptr;            // a pointer can be null; a reference cannot
    std::cout << "np is null: " << (np == nullptr) << '\n';  // 1
    return 0;
}
