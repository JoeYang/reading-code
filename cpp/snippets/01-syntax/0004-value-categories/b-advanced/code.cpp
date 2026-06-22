#include <iostream>
#include <string>

void sink(const std::string&) { std::cout << "copy-path (const&)\n"; }
void sink(std::string&&)      { std::cout << "move-path (&&)\n"; }

int main() {
    std::string s = "hello";

    sink(s);                    // s is an lvalue   -> const& overload (copy-path)
    sink(std::string("tmp"));   // a prvalue temp   -> && overload   (move-path)
    sink(std::move(s));         // std::move makes s an xvalue -> && overload

    std::string&& rr = std::string("bound");  // rvalue ref binds a temporary
    std::cout << "rr = " << rr << '\n';        // bound
    return 0;
}
