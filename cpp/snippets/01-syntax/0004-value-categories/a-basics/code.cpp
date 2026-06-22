#include <iostream>

int make() { return 42; }   // the call expression is a prvalue (a pure value)

int main() {
    int x = 10;             // x is an lvalue: it has a name and an address
    int* px = &x;           // you can take the address of an lvalue
    std::cout << "*px = " << *px << '\n';   // 10

    // &make();             // would NOT compile: a prvalue has no address
    const int& r = make();  // a temporary binds to const& (lifetime extended)
    std::cout << "r   = " << r << '\n';     // 42

    const int& r2 = x + 5;  // x + 5 is also a prvalue
    std::cout << "r2  = " << r2 << '\n';    // 15
    return 0;
}
