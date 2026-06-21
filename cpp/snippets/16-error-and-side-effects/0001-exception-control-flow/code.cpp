#include <iostream>
#include <stdexcept>

// Looks up a value by key in a small table. "Not found" is signalled by
// throwing. Builds a scratch buffer for the lookup.
// Claim: prints the value for key 2, then reports key 9 as missing.

int keys[]   = {1, 2, 3};
int values[] = {10, 20, 30};

int lookup(int key) {
    char* scratch = new char[256];   // scratch workspace for the lookup
    scratch[0] = 0;

    for (int i = 0; i < 3; ++i) {
        if (keys[i] == key) {
            int v = values[i];
            delete[] scratch;
            return v;
        }
    }

    // Not found: signal via exception.
    throw std::runtime_error("key not found");   // leaks `scratch`!
}

int main() {
    std::cout << "key 2 -> " << lookup(2) << '\n';

    try {
        lookup(9);
    } catch (const std::exception& e) {
        std::cout << "key 9 -> " << e.what() << '\n';
    }
    return 0;
}
