#include <iostream>
#include <string>

struct Account {
    std::string owner;
    // Returning a reference to a member is fine: it lives as long as the Account.
    const std::string& name() const { return owner; }
};

// A const& parameter binds the argument without copying it.
std::size_t length_of(const std::string& s) { return s.size(); }

int main() {
    Account a{"Alice"};
    const std::string& n = a.name();         // no copy: n aliases a.owner
    std::cout << "name = " << n << '\n';      // Alice

    // Binding a temporary to a const& extends its lifetime to the reference's scope.
    const std::string& tmp = std::string("Bob") + "!";
    std::cout << "tmp  = " << tmp << '\n';    // Bob!

    std::cout << "len  = " << length_of("Charlie") << '\n';  // 7
    return 0;
}
