# read after transfer of ownership
- category: 01-syntax
- difficulty: 3
- lenses-tested: [correctness]
- learning-objective: recognize use of a moved-from object.

## Correctness
`outbox.push_back(std::move(payload))` transfers ownership of `payload`'s
contents into the vector. After this call, `payload` is in a valid-but-unspecified
state — the C++ standard guarantees the object is destructible and assignable, but
makes no promise about its value or size. On libstdc++ and libc++ the string is
typically left empty, so `payload.size()` returns `0`, and the log line reads
`queued 0 bytes` — the intended count of 14 (the length of `"ORDER:AAPL:100"`)
is never recorded. The `outbox.back()` print is correct because the data is now
in the vector.

## Clarity
The move and the subsequent read of `payload.size()` are two lines apart with
nothing in between to signal that `payload` was given away. The code reads as
though `payload` is still valid and populated, which is the source of confusion.

## Performance
The move itself is correct and cheap — a string move is O(1). The problem is
logical, not a performance issue.

## Error & side-effects
The failure is silent. No exception is thrown, no assertion fires. The program
runs to completion and prints a plausible-looking byte count that happens to be
wrong. This kind of silent corruption is particularly dangerous on a trading
system where byte counts feed downstream accounting or logging.

## Intended flaws
- [correctness] `payload` is read (`payload.size()`) after its contents have
  been transferred into `outbox` via `std::move`. The object is in a
  valid-but-unspecified state; the size is not guaranteed to be the original
  length, and on common implementations it is zero.

## Suggested improvements
- Capture the size before the move:
  ```cpp
  const std::size_t sz = payload.size();
  outbox.push_back(std::move(payload));
  std::cout << "queued " << sz << " bytes\n";
  ```
- Alternatively, if the value is still needed after queuing, do not move it —
  pass `payload` directly (by value or const reference) to `push_back` and let
  the vector copy it.
