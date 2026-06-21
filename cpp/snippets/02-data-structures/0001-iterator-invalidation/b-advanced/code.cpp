#include <iostream>
#include <vector>

struct Point { int x, y; };

// Advanced: capacity vs size, reserve to avoid reallocation, emplace_back,
// iterator-based traversal.
int main() {
    std::vector<Point> v;
    v.reserve(4);                       // pre-allocate capacity 4 up front
    std::cout << "cap after reserve = " << v.capacity() << '\n';

    v.emplace_back(1, 2);               // construct in place (no temporary)
    v.emplace_back(3, 4);

    // Iterator-based traversal (equivalent to range-for under the hood).
    for (auto it = v.begin(); it != v.end(); ++it)
        std::cout << "(" << it->x << "," << it->y << ") ";
    std::cout << '\n';

    std::cout << "size = " << v.size()
              << "  cap = " << v.capacity() << '\n';  // size 2, cap still >= 4
    return 0;
}
