#include <iostream>
#include <vector>
#include <numeric>

// Build and return a freshly populated vector.
std::vector<int> make_data(int n) {
    std::vector<int> result(n);
    std::iota(result.begin(), result.end(), 0);
    return std::move(result);   // explicit move — looks helpful
}

int main() {
    auto data = make_data(1'000'000);
    std::cout << "size: " << data.size()
              << "  first: " << data[0]
              << "  last: "  << data.back() << '\n';
    return 0;
}
