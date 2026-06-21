#include <iostream>
#include <thread>
#include <atomic>

// Two independent counters incremented by separate threads.
struct Counters {
    std::atomic<long> a{0};   // thread 1 owns this
    std::atomic<long> b{0};   // thread 2 owns this
};

static const int ITERS = 50'000'000;

void increment_a(Counters& c) {
    for (int i = 0; i < ITERS; ++i)
        c.a.fetch_add(1, std::memory_order_relaxed);
}

void increment_b(Counters& c) {
    for (int i = 0; i < ITERS; ++i)
        c.b.fetch_add(1, std::memory_order_relaxed);
}

int main() {
    Counters c;
    std::thread t1(increment_a, std::ref(c));
    std::thread t2(increment_b, std::ref(c));
    t1.join();
    t2.join();
    std::cout << "a=" << c.a.load() << "  b=" << c.b.load() << '\n';
    return 0;
}
