#include <iostream>
#include <vector>
#include <random>

// Sum all elements greater than a threshold in a large array.
long sum_above(const std::vector<int>& data, int threshold) {
    long total = 0;
    for (int v : data) {
        if (v > threshold)       // branch depends on random data
            total += v;
    }
    return total;
}

int main() {
    const int N = 10'000'000;
    const int THRESHOLD = 500;

    std::vector<int> data(N);
    std::mt19937 rng(42);                           // fixed seed — deterministic
    std::uniform_int_distribution<int> dist(0, 999);
    for (auto& x : data) x = dist(rng);

    long result = sum_above(data, THRESHOLD);
    std::cout << "sum: " << result << '\n';
    return 0;
}
