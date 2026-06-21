# Ignoring the recv() byte count (partial reads)
- category: 12-networking-kernel-bypass
- difficulty: 3
- lenses-tested: [correctness, error-and-side-effects]
- learning-objective: Understand that a stream read (recv/read) returns however many bytes are available — possibly fewer than requested, or -1 on error — so framing requires looping on the returned count, never assuming one call yields a whole message.

## Correctness
TCP is a byte stream, not a message stream. `recv()` (here modeled by
`fake_recv`) returns the number of bytes actually placed in the buffer, which
may be anywhere from `1` to `len` for a successful read — a single segment, a
coalesced batch, or a fragment. The code calls `fake_recv(buf, MSG_LEN)` and
**discards the return value**, then parses all 16 bytes as if the whole message
arrived.

Because the stub returns `len/2 == 8` and writes only 8 bytes, bytes `buf[8..15]`
are never written. Reading them prints **uninitialized stack memory** (and
reading indeterminate values is itself UB for the trailing bytes). With a real
socket the same code would parse a half-received frame as if complete, producing
a corrupted or desynchronized message — and every subsequent read stays
misaligned because the unread half is still in the socket buffer (a framing
break that cascades).

## Clarity
The comment "Assume one read returns the entire message" states the wrong mental
model explicitly, which is good for a reader: the bug is the assumption, not a
typo. The flaw is conceptual, not syntactic.

## Performance
Not a performance snippet. (One incidental note: for fixed-size framing a single
`recv` into a buffer and a length-tracking loop is already optimal; no extra
copies are needed. The fix does not cost throughput.)

## Error & side-effects
Two distinct error-handling gaps:
1. **Short read not handled.** The returned count is ignored, so a partial
   message is treated as complete. Correct code loops until `MSG_LEN` bytes have
   accumulated, advancing the buffer pointer by each returned count.
2. **Error / EOF not handled.** A real `recv` returns `0` on orderly shutdown
   (peer closed) and `-1` on error (with `errno`, e.g. `EAGAIN`/`EWOULDBLOCK` on
   a non-blocking socket, `ECONNRESET`, `EINTR`). This code has no path for
   either; a `-1` would be silently treated as "message received" and the
   garbage buffer parsed. (The stub never returns `-1`, but the production code
   it stands in for must.)

Side effect: reading uninitialized `buf[8..15]` is undefined behavior and leaks
whatever was on the stack into the output.

## Intended flaws
- [correctness] The return value of `fake_recv` is ignored; the code assumes one read yields the entire 16-byte message and parses bytes that were never written (partial/short read mishandled → corrupted framing, uninitialized reads).
- [error-and-side-effects] No handling for a short count, for EOF (`0`), or for an error return (`-1`/`errno`); all are silently treated as a complete, valid message.

## Suggested improvements
- Loop until the full message is read, honoring the count and handling errors:
  ```cpp
  size_t got = 0;
  while (got < MSG_LEN) {
      ssize_t n = recv(fd, buf + got, MSG_LEN - got, 0);
      if (n == 0) { /* peer closed before full message */ break; }
      if (n < 0) {
          if (errno == EINTR) continue;            // retry
          /* EAGAIN/EWOULDBLOCK: return to the event loop; else real error */
          return -1;
      }
      got += (size_t)n;
  }
  if (got < MSG_LEN) { /* incomplete: do NOT parse */ }
  ```
- For variable-length protocols, read the length prefix first (with the same
  loop), then read exactly that many payload bytes; never assume message
  boundaries align with read boundaries.
- Initialize the buffer or only ever read `got` bytes to avoid touching
  uninitialized memory.
