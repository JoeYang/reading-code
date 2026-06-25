#include <iostream>
#include <string>

// A plain rvalue-reference parameter on a NON-template function.
// It is not a forwarding reference; it only accepts rvalues.
void take(std::string&& s) { std::cout << "took: " << s << '\n'; }

int main() {
    const std::string name = "Dana";

    // std::move on a const object yields a const xvalue, which binds to the
    // const& overload — so this copies rather than moves.
    std::string copy = std::move(name);
    std::cout << "copy = " << copy << '\n';   // Dana
    std::cout << "name = " << name << '\n';   // Dana

    take(std::string("temp"));   // must be an rvalue; take(name) would not compile
    return 0;
}
