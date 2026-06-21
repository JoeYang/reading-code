#include <iostream>
#include <vector>

// Basics: create a vector, add elements, read size and elements.
int main() {
    std::vector<int> v;          // empty: size 0, owns no elements yet
    v.push_back(10);             // append
    v.push_back(20);
    v.push_back(30);

    std::cout << "size = " << v.size() << '\n';   // 3
    std::cout << "v[0] = " << v[0] << '\n';       // 10 (index access)
    std::cout << "front/back = " << v.front() << '/' << v.back() << '\n';

    long sum = 0;
    for (int x : v) sum += x;    // range-based for
    std::cout << "sum = " << sum << '\n';         // 60
    return 0;
}
