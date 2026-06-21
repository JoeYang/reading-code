#include <iostream>
#include <vector>
#include <numeric>

// Returns the sum of all elements in the container, computed twice
// for cross-checking purposes.
template <class T>
long sum_twice(T container) {    // container taken by value
    long a = 0;
    for (auto x : container) a += x;

    long b = 0;
    for (auto x : container) b += x;

    if (a != b) {
        std::cerr << "consistency error!\n";
        return -1;
    }
    return a;
}

int main() {
    std::vector<int> big(1'000'000);
    std::iota(big.begin(), big.end(), 0);   // fill with 0..999999

    long result = sum_twice(big);           // deep-copies 1 M ints
    std::cout << "sum: " << result << '\n';
    return 0;
}
