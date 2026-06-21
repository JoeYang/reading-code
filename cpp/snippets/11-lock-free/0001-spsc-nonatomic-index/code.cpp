#include <cstddef>
#include <iostream>
#include <thread>

// A single-producer / single-consumer ring buffer.
// Claim: producer pushes 0..N-1, consumer pops them all and sums to N*(N-1)/2.

static const size_t CAP = 8;  // power-of-two capacity

struct Ring {
    int data[CAP];
    size_t head = 0;  // next slot to write (producer)
    size_t tail = 0;  // next slot to read  (consumer)
};

Ring ring;

void produce(int n) {
    for (int i = 0; i < n; ++i) {
        while (ring.head - ring.tail == CAP) {
            // full: wait for the consumer to drain a slot
        }
        ring.data[ring.head % CAP] = i;
        ring.head += 1;  // publish the new item
    }
}

void consume(int n, long* out_sum) {
    long sum = 0;
    for (int i = 0; i < n; ++i) {
        while (ring.head == ring.tail) {
            // empty: wait for the producer
        }
        sum += ring.data[ring.tail % CAP];
        ring.tail += 1;  // free the slot
    }
    *out_sum = sum;
}

int main() {
    const int N = 1000;
    long sum = 0;
    std::thread c(consume, N, &sum);
    std::thread p(produce, N);
    p.join();
    c.join();
    std::cout << "sum = " << sum << " (expected " << (long)N * (N - 1) / 2 << ")\n";
    return 0;
}
