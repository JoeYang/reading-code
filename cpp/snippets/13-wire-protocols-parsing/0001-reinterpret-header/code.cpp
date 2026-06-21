#include <cstdint>
#include <iostream>

// Parses a wire message header out of a received byte buffer.
// Wire format (big-endian on the wire): u16 msg_type, u32 seq_num.
// Claim: prints the message type and sequence number.

#pragma pack(push, 1)
struct Header {
    uint16_t msg_type;
    uint32_t seq_num;
};
#pragma pack(pop)

void parse(const char* buf) {
    // Treat the raw bytes as a Header and read the fields directly.
    const Header* h = reinterpret_cast<const Header*>(buf);
    std::cout << "msg_type = " << h->msg_type << '\n';
    std::cout << "seq_num  = " << h->seq_num << '\n';
}

int main() {
    // A 6-byte header on the wire: type = 0x0001, seq = 0x000004D2 (1234).
    char buf[6] = {0x00, 0x01, 0x00, 0x00, 0x04, (char)0xD2};
    parse(buf);
    return 0;
}
