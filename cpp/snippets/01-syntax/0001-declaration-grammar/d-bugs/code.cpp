#include <iostream>

// Adjust both sides of a quote by writing through pointers to each price.
int main() {
    int bid = 100;
    int ask = 102;

    // Intent: pbid and pask each alias one price so we can tighten the quote.
    int* pbid = &bid, pask = ask;   // read this declaration carefully

    *pbid -= 1;   // bid: 100 -> 99
    pask  -= 1;   // lower the ask price

    std::cout << "bid = " << bid << '\n';   // 99
    std::cout << "ask = " << ask << '\n';
    return 0;
}
