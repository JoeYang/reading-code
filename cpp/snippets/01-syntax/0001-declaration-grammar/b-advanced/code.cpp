#include <iostream>

struct Order { int qty; };

int add(int a, int b) { return a + b; }

// Trailing return type: the return type is written after the parameters.
auto mul(int a, int b) -> int { return a * b; }

int main() {
    // fp: a pointer to a function taking (int, int) and returning int.
    int (*fp)(int, int) = &add;

    // The same type, tamed behind an alias so the declaration reads cleanly.
    using BinOp = int (*)(int, int);
    BinOp op = &mul;

    std::cout << "fp(2,3) = " << fp(2, 3) << '\n';  // 5
    std::cout << "op(2,3) = " << op(2, 3) << '\n';  // 6

    // A pointer to a data member, applied with .* on an object.
    int Order::* pm = &Order::qty;
    Order o{100};
    std::cout << "o.*pm   = " << o.*pm << '\n';      // 100
    return 0;
}
