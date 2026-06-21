# False sharing between adjacent atomic counters
- category: 08-cache-and-data-layout
- difficulty: 4
- lenses-tested: [performance, correctness]
- learning-objective: Recognize that two independently written fields sharing a cache line cause false sharing — each write by one core invalidates the cache line on the other core, forcing unnecessary cache-coherence traffic that serializes what should be parallel work.

## Correctness
The final values `a` and `b` are both correct (each equals `ITERS = 50 000 000`).
`memory_order_relaxed` is sufficient here because neither counter depends on the
other; only the local thread touches each counter. No data race exists.

## Clarity
The struct looks clean: two named counters, each clearly "owned" by one thread.
There is nothing in the code that hints at a cache-line interaction. A reader
must know about CPU cache geometry (typically 64-byte cache lines) to spot the
hazard. The lack of any alignment annotation or padding is the silent flaw.

## Performance
`std::atomic<long>` is 8 bytes. Two of them fit together in 16 bytes — well
within a single 64-byte cache line. When thread 1 increments `a`, it writes
to the cache line. The CPU's MESI (or similar) cache-coherence protocol
invalidates the copy of that cache line in every other core's cache, including
the core running thread 2, which is concurrently modifying `b` on the SAME
line. Thread 2 must re-fetch the line from thread 1's core before it can write
`b`. This ping-pong repeats for every iteration of both loops — 100 million
cross-core invalidations for what should be two fully independent accumulators.

The result is dramatically lower throughput than a single-threaded version;
the threads run nearly in serial despite touching logically separate data.

Fix: pad each counter to its own cache line with `alignas(64)`:
```cpp
struct Counters {
    alignas(64) std::atomic<long> a{0};
    alignas(64) std::atomic<long> b{0};
};
```
With padding, each counter lives on its own cache line and the threads no
longer invalidate each other's data.

## Error & side-effects
No correctness bug or resource safety issue. The false sharing is a pure
performance defect. The program will always produce the correct counts; it
will just take far longer than expected for independent parallel counters.

## Intended flaws
- [performance] `Counters::a` and `Counters::b` share a cache line; concurrent writes by two threads cause cache-line ping-pong (false sharing), serializing the threads and destroying parallel throughput.
- [correctness] The struct layout implies the fields are independent, but the hardware-level interaction means write performance is coupled — the struct layout is misleading about the true cost model.

## Suggested improvements
- Add `alignas(64)` to each counter field so each occupies its own cache line:
  ```cpp
  alignas(64) std::atomic<long> a{0};
  alignas(64) std::atomic<long> b{0};
  ```
- Alternatively, insert explicit padding between the fields:
  ```cpp
  std::atomic<long> a{0};
  char pad[64 - sizeof(std::atomic<long>)];
  std::atomic<long> b{0};
  ```
- Use `std::hardware_destructive_interference_size` (C++17) instead of the
  magic constant 64 for portability.
- In real HFT systems, avoid sharing any struct between hot-path threads;
  prefer thread-local accumulators that are merged at the end.
