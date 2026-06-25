#include <iostream>

struct Price {
    int ticks;
    int value() const { return ticks; }   // const member fn: cannot modify *this
};

int main() {
    const int limit = 100;     // a const object: cannot be reassigned
    std::cout << "limit = " << limit << '\n';   // 100

    int a = 1, b = 2;
    const int* pc = &a;        // pointer TO const: *pc is read-only; pc may move
    pc = &b;                   // ok: reseat the pointer
    std::cout << "*pc = " << *pc << '\n';        // 2

    int* const cp = &a;        // const pointer: cp is fixed; *cp is writable
    *cp = 7;                   // ok: write through it
    std::cout << "a = " << a << '\n';            // 7

    Price p{5};
    std::cout << "value = " << p.value() << '\n';// 5
    return 0;
}
