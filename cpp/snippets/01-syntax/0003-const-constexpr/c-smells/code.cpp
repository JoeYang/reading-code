#include <iostream>

// Top-level const on a by-value parameter. It only affects the body;
// to every caller the signature reads identically.
int doubler(const int n) { return n * 2; }

// A macro constant has no type and ignores scope (pure text substitution).
#define MAX_QTY 1000
constexpr int kMaxQty = 1000;   // typed and scoped

int main() {
    std::cout << "doubler(21) = " << doubler(21) << '\n';  // 42
    std::cout << "MAX_QTY     = " << MAX_QTY << '\n';       // 1000
    std::cout << "kMaxQty     = " << kMaxQty << '\n';       // 1000
    return 0;
}
