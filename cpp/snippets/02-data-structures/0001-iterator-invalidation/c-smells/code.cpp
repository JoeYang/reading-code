#include <iostream>
#include <vector>

// SMELL: building a known-size vector with repeated push_back and no reserve,
// so the buffer reallocates several times as it grows.
std::vector<int> build_squares(int n) {
    std::vector<int> v;            // no reserve, capacity starts tiny
    for (int i = 0; i < n; ++i)
        v.push_back(i * i);        // reallocates at 1,2,4,8,16,... as it grows
    return v;
}

int main() {
    auto v = build_squares(1000);
    std::cout << "size = " << v.size()
              << "  last = " << v.back() << '\n';
    return 0;
}
