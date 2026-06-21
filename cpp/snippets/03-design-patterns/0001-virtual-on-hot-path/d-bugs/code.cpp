#include <iostream>
#include <memory>

// Compute an accumulated result over many iterations using a pluggable strategy.
struct Strategy {
    virtual long compute(int x) const = 0;
    virtual ~Strategy() = default;
};

struct DoubleIt : Strategy {
    long compute(int x) const override { return x * 2L; }
};

long run(const Strategy* strat, int n) {
    long acc = 0;
    for (int i = 0; i < n; ++i)
        acc += strat->compute(i);   // virtual dispatch every iteration
    return acc;
}

int main() {
    DoubleIt d;
    long result = run(&d, 50'000'000);
    std::cout << "result: " << result << '\n';
    return 0;
}
