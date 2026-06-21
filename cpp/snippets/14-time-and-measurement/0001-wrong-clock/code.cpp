#include <chrono>
#include <iostream>

// Measures how long a piece of work takes, in microseconds.
// Claim: prints the elapsed time of the loop below.

long do_work() {
    long acc = 0;
    for (int i = 0; i < 1000000; ++i) {
        acc += i;
    }
    return acc;
}

int main() {
    using namespace std::chrono;

    auto start = system_clock::now();   // wall-clock timestamp
    long result = do_work();
    auto end = system_clock::now();     // wall-clock timestamp

    auto elapsed = duration_cast<microseconds>(end - start).count();
    std::cout << "result=" << result << " elapsed=" << elapsed << "us\n";
    return 0;
}
