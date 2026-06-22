#include <iostream>

// A pointer parameter that must never be null and is always dereferenced.
void deposit(int* account, int amount) {
    *account += amount;   // nothing in the type stops a null argument
}

// A reference says "required, present" in the type itself.
void deposit_ref(int& account, int amount) {
    account += amount;
}

int main() {
    int balance = 100;
    deposit(&balance, 50);          // caller must remember & and that null is illegal
    std::cout << "balance = " << balance << '\n';   // 150
    deposit_ref(balance, 25);       // no &, cannot pass null
    std::cout << "balance = " << balance << '\n';   // 175
    return 0;
}
