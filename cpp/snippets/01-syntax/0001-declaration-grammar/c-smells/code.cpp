#include <iostream>

// Several "pointers" on one line — read this declaration carefully.
int main() {
    int a = 1, b = 2, c = 3;

    // The '*' binds to the declarator, not to the type. Only p is int*.
    // q and val are plain int, despite sitting on the same line as int*.
    int* p = &a, q = b, val = c;

    std::cout << "*p  = " << *p << '\n';    // 1
    std::cout << "q   = " << q << '\n';     // 2  (an int, not a pointer)
    std::cout << "val = " << val << '\n';   // 3  (an int, not a pointer)
    return 0;
}
