#include <iostream>
#include <cstring>

// A simple buffer class that owns a heap-allocated integer array.
class Buffer {
public:
    explicit Buffer(int n) : size_(n), data_(new int[n]) {
        for (int i = 0; i < n; ++i) data_[i] = i;
        std::cout << "Buffer(" << n << ") constructed\n";
    }
    ~Buffer() {
        std::cout << "Buffer destroyed, data_=" << (void*)data_ << '\n';
        delete[] data_;  // will be called twice for the same pointer
    }

    int size() const { return size_; }
    int at(int i) const { return data_[i]; }

private:
    int  size_;
    int* data_;
    // No copy constructor or copy-assignment operator defined.
};

void print_buffer(Buffer b) {    // pass-by-value: copies the object
    std::cout << "first element: " << b.at(0) << '\n';
}   // b is destroyed here — deletes the same pointer

int main() {
    Buffer buf(8);
    print_buffer(buf);     // compiler-generated copy; two Buffers own data_
    std::cout << "back in main\n";
    return 0;
}   // buf is destroyed here — double-free
