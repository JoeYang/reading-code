#include <iostream>
#include <numeric>

// Process each of N batches: allocate a work buffer, fill it, sum it.
long process_batches(int batches, int batch_size) {
    long total = 0;
    for (int b = 0; b < batches; ++b) {
        int* buf = new int[batch_size];          // allocate every iteration
        for (int i = 0; i < batch_size; ++i)
            buf[i] = b * batch_size + i;
        for (int i = 0; i < batch_size; ++i)
            total += buf[i];
        delete[] buf;                            // free every iteration
    }
    return total;
}

int main() {
    long result = process_batches(10'000, 256);
    std::cout << "total: " << result << '\n';
    return 0;
}
