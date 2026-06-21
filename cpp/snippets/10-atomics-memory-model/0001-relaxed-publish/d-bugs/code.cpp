#include <atomic>
#include <iostream>
#include <thread>

// Publishes a computed payload from a producer thread to a consumer thread.
// Claim: the consumer prints the payload (42) once the producer signals ready.

int payload = 0;                 // plain (non-atomic) data
std::atomic<bool> ready{false};  // the "is the payload ready?" flag

void producer() {
    payload = 42;                                   // 1. write the data
    ready.store(true, std::memory_order_relaxed);   // 2. announce it
}

void consumer() {
    while (!ready.load(std::memory_order_relaxed)) {
        // spin until the producer says it's ready
    }
    std::cout << "payload = " << payload << '\n';    // expects 42
}

int main() {
    std::thread p(producer);
    std::thread c(consumer);
    p.join();
    c.join();
    return 0;
}
