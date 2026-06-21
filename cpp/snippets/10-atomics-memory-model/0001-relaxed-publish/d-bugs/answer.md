# Relaxed publish: no happens-before between data and flag
- category: 10-atomics-memory-model
- difficulty: 4
- lenses-tested: [correctness, performance]
- learning-objective: Understand that memory_order_relaxed creates no happens-before edge, so a flag published relaxed does not synchronize the non-atomic data it is meant to guard — a data race / UB that release/acquire (or seq_cst) fixes.

## Correctness
The program is broken by the C++ memory model, even though it will almost
always print `payload = 42` on x86.

`memory_order_relaxed` guarantees only atomicity and modification-order
consistency *for the atomic object itself* (`ready`). It establishes **no
happens-before relationship** with any other memory operation. Specifically, the
producer's `payload = 42` (a write to a plain `int`) is *not* ordered before the
consumer's read of `payload` by any inter-thread synchronization edge.

Concretely:
- The producer's relaxed store on `ready` does not *release* the prior write to
  `payload`.
- The consumer's relaxed load on `ready` does not *acquire* anything.
- Therefore there is no synchronizes-with edge, hence no happens-before edge
  between `payload = 42` and `std::cout << payload`.

Two independent problems follow:
1. **Data race on `payload`.** `payload` is a non-atomic object written by one
   thread and read by another with no happens-before ordering between the two
   accesses. That is a data race, which is undefined behavior in C++. (Note the
   race exists regardless of the value that happens to print.)
2. **No visibility guarantee.** Even ignoring the formal race, nothing forces
   the data write to become visible before, or together with, the flag. The
   consumer may legally observe `ready == true` while `payload` is still `0`
   (or any intermediate value), because the compiler and the CPU are both free
   to reorder the two independent relaxed/plain stores.

### Why it "works" on x86 anyway
x86-64 has a strong hardware memory model (essentially TSO): ordinary stores are
not reordered with other stores, and loads are not reordered with other loads.
So at the *hardware* level the producer's two stores retire in program order and
the consumer sees them in order — the bug is masked. But this is luck of the
target, not correctness:
- The **compiler** is still permitted to reorder the plain `payload` write past
  the relaxed `ready` store (they are independent), reintroducing the bug after
  optimization even on x86.
- On a **weakly ordered architecture (ARM, POWER, RISC-V)**, the hardware itself
  may make `ready` visible before `payload`, and the consumer will read a stale
  `payload` of 0.
The standard is the contract; "passes on my x86 box" does not make racy code
correct.

## Clarity
The intent is reasonably clear from the structure (write data, set flag, spin,
read data). The trap is that `relaxed` *reads as if* it just means "an atomic
flag," when in fact the ordering argument is the whole point. A reader who
treats `std::atomic` as automatically providing publish/subscribe semantics will
miss it.

## Performance
Relaxed loads/stores are the cheapest atomic operations (no fences on x86), so
the author may have chosen `relaxed` for speed. The correct fix — release store
/ acquire load — is *also* essentially free on x86 (no extra fence instructions
for store-release or load-acquire under TSO) and cheap even on ARM (a one-sided
barrier), so there is no real performance justification for the unsynchronized
version. The busy-wait spin loop itself burns a core; in production a backoff or
`wait()`/`notify` would be preferable, but that is a separate concern.

## Error & side-effects
The failure is silent: no crash, no diagnostic, usually the "right" answer on
x86. That makes it dangerous — it survives testing on common hardware and then
corrupts data on an ARM deployment or after a compiler upgrade. Only a thread
sanitizer (`-fsanitize=thread`) reliably flags the data race.

## Intended flaws
- [correctness] The producer publishes `payload` with a `relaxed` store on `ready` and the consumer reads it after a `relaxed` load — no happens-before edge, so the access to the non-atomic `payload` across threads is a data race (UB), and a stale `payload` may be observed.
- [performance] `relaxed` was presumably chosen for speed, but release/acquire is equally cheap on x86 and cheap on ARM, so the unsafe ordering buys nothing.

## Suggested improvements
- Use release/acquire to create the synchronizes-with edge:
  ```cpp
  payload = 42;
  ready.store(true, std::memory_order_release);   // releases prior writes
  while (!ready.load(std::memory_order_acquire)) {} // acquires them
  ```
  The release store synchronizes-with the acquire load that reads it, giving a
  happens-before edge from `payload = 42` to the consumer's read, removing the
  race and guaranteeing visibility.
- `memory_order_seq_cst` (the default) is also correct and only marginally more
  expensive.
- Build with `-fsanitize=thread` in CI to catch this class of bug.
- Even with correct ordering, prefer `ready.wait(false)` / `notify_one()`
  (C++20) over a raw spin loop to avoid burning a core.
