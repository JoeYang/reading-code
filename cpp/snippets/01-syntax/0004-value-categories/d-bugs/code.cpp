#include <iostream>
#include <string>
#include <vector>

// Queue a message, then log how many bytes were queued.
int main() {
    std::string payload = "ORDER:AAPL:100";
    std::vector<std::string> outbox;

    outbox.push_back(std::move(payload));

    std::cout << "queued " << payload.size() << " bytes\n";
    std::cout << "stored: " << outbox.back() << '\n';
    return 0;
}
