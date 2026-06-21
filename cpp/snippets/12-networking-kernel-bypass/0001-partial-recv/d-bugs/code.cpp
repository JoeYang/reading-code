#include <cstring>
#include <iostream>
#include <sys/types.h>  // ssize_t

// Reads one fixed-size message off a connection and prints it.
// Claim: after the read, `buf` holds the whole 16-byte message.

// Stand-in for a real recv(): fills only PART of the buffer and returns a
// short count, exactly as a real recv() does on a partial TCP segment.
// (A real recv() would also return -1 on error; this stub never does.)
ssize_t fake_recv(char* buf, size_t len) {
    size_t got = len / 2;            // only half the message arrived this time
    std::memset(buf, 'X', got);      // bytes that did arrive
    return (ssize_t)got;             // <-- caller must honor this count
}

int main() {
    const size_t MSG_LEN = 16;
    char buf[MSG_LEN];

    // Assume one read returns the entire message.
    fake_recv(buf, MSG_LEN);         // return value ignored!

    // Parse buf as if all 16 bytes are valid.
    std::cout << "message: ";
    for (size_t i = 0; i < MSG_LEN; ++i) {
        std::cout << buf[i];
    }
    std::cout << '\n';
    return 0;
}
