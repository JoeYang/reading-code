#include <iostream>
#include <vector>

// Appends n squared values to a list and prints the first element
// that was stored before any appends began.
void process(int n) {
    std::vector<int> v;
    v.push_back(42);

    // Cache a reference to the first element for later use.
    const int& first = v[0];

    // Grow the vector — may trigger reallocation.
    for (int i = 1; i <= n; ++i)
        v.push_back(i * i);

    // first still points to the original element... right?
    std::cout << "first element: " << first << '\n';
}

int main() {
    process(32);   // 32 push_backs virtually guarantee reallocation
    return 0;
}
