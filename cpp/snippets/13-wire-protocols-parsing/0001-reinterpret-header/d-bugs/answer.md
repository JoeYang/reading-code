# Parsing a wire header via reinterpret_cast
- category: 13-wire-protocols-parsing
- difficulty: 4
- lenses-tested: [correctness, error-and-side-effects]
- learning-objective: Recognize the three independent bugs in casting a byte buffer to a struct pointer — strict-aliasing/alignment UB, missing bounds checks, and ignored endianness — and that the safe idiom is memcpy field-by-field plus explicit endian conversion after a length check.

## Correctness
The function reads the wrong numbers, for three separate reasons:

1. **Endianness ignored.** The comment says the wire format is big-endian, but
   `h->msg_type` / `h->seq_num` are read with the host's native byte order. On a
   little-endian host (x86, ARM-LE) the bytes `00 01` are interpreted as
   `0x0100 = 256`, not `0x0001 = 1`; `00 00 04 D2` becomes `0xD2040000`, not
   `1234`. The printed values are wrong on every little-endian machine. The code
   only happens to be correct on a big-endian host — the opposite of "portable."

2. **Strict-aliasing violation (UB).** `buf` is a `char` array. Accessing those
   bytes through a `const Header*` lvalue reads the storage as a `Header`, an
   object that was never created there. With the sole exception of `char`-family
   types aliasing other objects, accessing an object through a glvalue of an
   unrelated type violates the strict-aliasing rule ([basic.lval]) and is
   undefined behavior. (`char*` may alias a `Header`, but a `Header*` may not
   alias a `char` buffer.) Compilers exploit this for optimization, so it can
   miscompile under `-O2`.

3. **Alignment UB.** `buf` is a `char[6]` with only `char` (1-byte) alignment.
   `Header` contains a `uint32_t`, which requires 4-byte alignment. Forming and
   dereferencing a `Header*` to misaligned storage is undefined behavior even
   before any aliasing concern; on strict-alignment targets it faults, and even
   on x86 it defeats the assumptions the optimizer makes. `#pragma pack(1)`
   makes the *struct* layout 6 bytes with no internal padding, but it does
   **not** make the underlying `char` buffer suitably aligned for the cast.

## Clarity
The cast reads as a fast, obvious "overlay the struct on the bytes" idiom, which
is exactly why it is dangerous — it looks idiomatic and self-documenting while
hiding three category errors. The `#pragma pack` adds false confidence that the
layout has been "handled."

## Performance
The reinterpret_cast overlay looks like the zero-copy fast path, but the correct
`memcpy`-per-field approach compiles to the same loads on a sane optimizer (the
`memcpy` of a few bytes is elided), plus a byte-swap that is a single `bswap`/
`rev` instruction. So the safe version is not measurably slower; the unsafe
version trades correctness for an illusory speed gain.

## Error & side-effects
- **No bounds check.** `parse` takes a bare `const char*` with no length. If the
  buffer were shorter than 6 bytes (a truncated or malicious message), the reads
  run past the end — an out-of-bounds read, UB and a potential information leak /
  crash. Any wire parser must validate that at least `sizeof(header)` bytes are
  present before touching fields. (Here `main` passes exactly 6 bytes, so it does
  not over-read at runtime, but the function as written offers no protection and
  would over-read on any short input — the planted flaw is the missing check.)
- Reading attacker-controlled bytes as a struct with no validation is a classic
  parsing vulnerability.

## Intended flaws
- [correctness] Fields are read in host byte order despite a big-endian wire format, so the decoded `msg_type`/`seq_num` are wrong on little-endian hosts (endianness ignored).
- [correctness] `reinterpret_cast<const Header*>(buf)` and the field reads violate strict aliasing (accessing a `char` buffer through an unrelated struct type) and alignment (a 1-byte-aligned buffer accessed as a struct containing a `uint32_t`) — undefined behavior.
- [error-and-side-effects] `parse` performs no length/bounds check before reading `sizeof(Header)` bytes, so any buffer shorter than 6 bytes causes an out-of-bounds read (UB / info leak).

## Suggested improvements
- Pass a length and check it, then `memcpy` each field and convert endianness:
  ```cpp
  bool parse(const char* buf, size_t len, uint16_t& type, uint32_t& seq) {
      if (len < 6) return false;                 // bounds check first
      uint16_t t; uint32_t s;
      std::memcpy(&t, buf,     sizeof t);        // no aliasing/alignment UB
      std::memcpy(&s, buf + 2, sizeof s);
      type = ntohs(t);                            // big-endian -> host
      seq  = ntohl(s);
      return true;
  }
  ```
  `std::memcpy` into a properly aligned local is the standard, defined way to
  reinterpret bytes; the copy is optimized away. In C++20, `std::endian` /
  `std::byteswap` (or `std::bit_cast` for whole-object copies) express this
  cleanly.
- Never trust the input length; validate before every field access, especially
  for variable-length payloads.
