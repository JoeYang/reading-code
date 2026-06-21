#include <iostream>

// Sums the first N positive integers and also multiplies two factors.
// Claim: prints sum(1..N) and the product a*b.

int main() {
    const int N = 100000;

    // Accumulate the sum in an int.
    int sum = 0;
    for (int i = 1; i <= N; ++i) {
        sum += i;            // sum(1..100000) = 5000050000, far over INT_MAX
    }

    // Multiply two large factors in int arithmetic.
    int a = 100000;
    int b = 100000;
    int product = a * b;     // 10,000,000,000 > INT_MAX (2,147,483,647)

    std::cout << "sum     = " << sum << '\n';
    std::cout << "product = " << product << '\n';
    return 0;
}
