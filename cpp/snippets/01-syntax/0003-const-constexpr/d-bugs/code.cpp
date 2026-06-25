#include <iostream>

// Bump a constant limit at run time by casting away const.
int main() {
    const int base_limit = 100;

    int* hack = const_cast<int*>(&base_limit);
    *hack = 250;                          // raise the limit

    std::cout << "base_limit = " << base_limit << '\n';
    std::cout << "*hack      = " << *hack << '\n';
    return 0;
}
