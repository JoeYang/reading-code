#include <iostream>
#include <string>

// Returns a greeting for the given name.
const std::string& make_greeting(const std::string& name) {
    std::string greeting = "Hello, " + name + "!";
    return greeting;  // returns reference to a local
}

int main() {
    const std::string& g = make_greeting("world");
    std::cout << g << '\n';
    return 0;
}
