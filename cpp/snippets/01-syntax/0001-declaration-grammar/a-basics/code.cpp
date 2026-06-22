#include <iostream>

// Basics: reading simple declarations — value, pointer, reference, array.
int main() {
    int n = 42;             // n is an int
    int* p = &n;            // p is a pointer to int
    int& r = n;             // r is a reference to int (an alias of n)
    int arr[3] = {1, 2, 3}; // arr is an array of 3 int

    std::cout << "n      = " << n << '\n';        // 42
    std::cout << "*p     = " << *p << '\n';       // 42
    std::cout << "r      = " << r << '\n';        // 42
    std::cout << "arr[1] = " << arr[1] << '\n';   // 2

    r = 7;                  // write through the alias updates n
    std::cout << "n (after r=7) = " << n << '\n'; // 7
    return 0;
}
