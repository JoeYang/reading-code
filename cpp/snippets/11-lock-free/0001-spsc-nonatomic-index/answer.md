# SPSC ring buffer with non-atomic indices
- category: 11-lock-free
- difficulty: 4
- lenses-tested: [correctness, performance]
- learning-objective: Recognize that a lock-free SPSC queue still requires atomic indices with release/acquire ordering — plain shared integers cross-thread are a data race (UB), giving torn/stale visibility, not a valid "lock-free" design.

## Correctness
The structure of an SPSC ring is right — one producer owns `head`, one consumer
owns `tail`, capacity is a power of two so `% CAP` is cheap, and `head - tail`
tracks occupancy. But the indices are plain `size_t` shared between two threads
with **no synchronization**, which is broken in two ways:

1. **Data race / UB.** `head` is written by the producer and read by the
   consumer; `tail` is written by the consumer and read by the producer. These
   are concurrent accesses to non-atomic objects with at least one writer and no
   happens-before ordering between them — a data race, which is undefined
   behavior under the C++ memory model. Once UB is invoked, no guarantee about
   the output holds.

2. **No happens-before for the payload.** Even setting aside the race on the
   indices themselves, the producer's `data[...] = i` write is published only by
   the subsequent `head += 1`. Because `head` is not an atomic with release
   semantics, there is no synchronizes-with / happens-before edge to the
   consumer's load of `head`. So the consumer can observe an advanced `head`
   while the corresponding slot write is not yet visible, and read a stale or
   garbage element.

Consequences in practice: the compiler may hoist or cache `ring.head` /
`ring.tail` in a register (the spin loops have no reason to re-read memory),
turning a wait loop into an infinite loop; or the consumer reads a slot before
the producer's store to it is visible; or `sum` ends up wrong. The "expected"
sum is therefore not guaranteed.

### Why it may still appear to work
On x86 with low optimization the plain word-sized loads/stores are atomic at the
hardware level and store/store + load/load are not reordered (TSO), so a debug
build often prints the right sum. This is luck, not correctness — the compiler
is free to keep `head`/`tail` in registers across the spin (a real, observed
failure mode), and weakly ordered CPUs (ARM/POWER) can reorder the slot write
past the index update. The code is still a data race regardless of output.

## Clarity
The intent is readable and the comments are accurate about *roles*. The flaw is
invisible at the surface: it looks like a textbook ring buffer, and a reader has
to know that "shared mutable integer across threads" must be `std::atomic` to
spot it. The single-producer/single-consumer ownership comments are correct and
are exactly what makes relaxed/acquire/release sufficient *once the types are
atomic*.

## Performance
The ambition (a lock-free SPSC queue with no mutex) is the right one for a hot
path. The fix does not add a mutex: making the indices `std::atomic<size_t>`
with release stores and acquire loads is essentially free on x86 (no fences
under TSO) and cheap on ARM. So correctness here costs effectively nothing —
there is no performance argument for the unsynchronized version. Reading the
*other* thread's index can be relaxed; each thread releases its own index and
acquires the peer's.

## Error & side-effects
No resource leak, but the silent data race is the danger: it can pass tests on
x86 and then hang (register-cached spin), corrupt data, or miscount on a
different optimization level, compiler, or architecture. Only ThreadSanitizer
(`-fsanitize=thread`) reliably reports it.

## Intended flaws
- [correctness] `head` and `tail` are plain `size_t` shared and concurrently written/read by two threads with no synchronization — a data race (UB); there is also no release/acquire edge publishing the slot writes, so the consumer can read stale/garbage elements or the spin loop may never re-read the index.
- [performance] The design is presented as lock-free but is actually unsynchronized; the correct atomic version with release/acquire is just as fast on x86/ARM, so the unsafe version buys no real speed.

## Suggested improvements
- Make the indices atomic and synchronize via release/acquire:
  ```cpp
  std::atomic<size_t> head{0};
  std::atomic<size_t> tail{0};

  // producer
  size_t h = head.load(std::memory_order_relaxed);          // own index: relaxed
  while (h - tail.load(std::memory_order_acquire) == CAP) {} // peer index: acquire
  data[h % CAP] = i;
  head.store(h + 1, std::memory_order_release);              // publish slot + index

  // consumer
  size_t t = tail.load(std::memory_order_relaxed);
  while (head.load(std::memory_order_acquire) == t) {}
  int v = data[t % CAP];
  tail.store(t + 1, std::memory_order_release);
  ```
  The producer's `release` store on `head` synchronizes-with the consumer's
  `acquire` load, giving a happens-before edge that makes the slot write visible.
- Add a backoff or `wait()`/`notify()` instead of a raw busy-spin.
- Build CI with `-fsanitize=thread`. Consider a vetted implementation
  (e.g. `boost::lockfree::spsc_queue`) rather than hand-rolling.
