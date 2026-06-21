# Per-iteration heap allocation in a hot loop
- category: 07-memory-management
- difficulty: 3
- lenses-tested: [performance, error-and-side-effects]
- learning-objective: Recognize that allocating and freeing heap memory inside a tight loop adds allocator lock contention, TLB pressure, and non-deterministic latency; the fix is to hoist the allocation out of the loop and reuse the buffer.

## Correctness
The logic is correct: `process_batches` allocates a fresh buffer each
iteration, fills it, sums it, and frees it. The result is the expected
arithmetic total. There are no out-of-bounds accesses.

## Clarity
The `new`/`delete` pair is paired within the loop, so there is no obvious
leak. However, it is not immediately clear why the buffer is recreated each
iteration — to a careful reader the allocation looks like it could be hoisted
with no change to the result. The lack of a comment explaining the intent
leaves ambiguity.

## Performance
`new int[batch_size]` calls into the allocator every iteration (10 000 calls)
and `delete[]` calls the deallocator symmetrically. Allocator calls are:
- Non-deterministic in latency (lock acquisition, freelist search, potential
  mmap/sbrk for large allocations).
- Cache-cold: newly allocated memory may not be in L1/L2; accessing it
  immediately after allocation incurs cache-miss penalties.
- TLB-pressuring: repeated allocation/free can fragment virtual memory and
  cause TLB misses.
The batch size (256 ints = 1 KB) is small enough that a single stack array
or a pre-allocated buffer would stay resident in L1 cache and cost nothing
to "allocate" per iteration.

## Error & side-effects
The paired `new`/`delete` within the loop means no leak under normal control
flow. However:
- An exception thrown between `new` and `delete` (e.g. during the fill or
  sum, if that code could throw) would leak the buffer. The code currently
  cannot throw, but future modifications might introduce that risk.
- There is no RAII wrapper; a raw `new[]` + `delete[]` pair is brittle and
  violates modern C++ idioms.

## Intended flaws
- [performance] `new`/`delete` called 10 000 times inside the loop introduces allocator overhead, non-deterministic latency, and cache-miss pressure on each fresh allocation, all avoidable by hoisting the buffer outside the loop.
- [error-and-side-effects] Raw `new[]`/`delete[]` with no RAII wrapper is leak-prone if any throwing code is added between them in the future.

## Suggested improvements
- Hoist the buffer out of the loop and reuse it:
  ```cpp
  std::vector<int> buf(batch_size);
  for (int b = 0; b < batches; ++b) {
      // fill and sum buf ...
  }
  ```
  One allocation, `batch_size` ints live in cache across iterations.
- Alternatively, for sub-256-int batches, use a stack array:
  `int buf[256];` — no heap traffic at all.
- If heap allocation is truly needed per batch (variable size, large), at
  least use a pool allocator or `std::pmr::monotonic_buffer_resource` to
  eliminate lock contention.
