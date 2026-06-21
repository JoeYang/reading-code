# Vector reference invalidated by reallocation
- category: 02-data-structures
- difficulty: 3
- lenses-tested: [correctness, error-and-side-effects]
- learning-objective: Recognize that any reference, pointer, or iterator into a std::vector is invalidated by operations that reallocate (push_back, insert, resize, reserve).

## Correctness
`first` is a `const int&` bound to `v[0]` at the moment when the vector holds
one element. The subsequent loop calls `push_back` 32 times. Because the vector
starts with default capacity (typically 1 or 0 on common implementations),
reallocation is essentially certain. After reallocation the internal buffer is
freed and replaced; `first` now refers to deallocated memory. Reading `first`
is undefined behavior — the output may look correct by chance but is not.

## Clarity
The variable name `first` and the comment "Cache a reference to the first
element for later use" make the intent sound safe. Nothing in the code signals
the reallocation hazard, so the flaw is invisible to a casual reader.

## Performance
No performance concern beyond the accidental UB. Correct code would use an
index (`v[0]`) rather than a persisted reference, which is equally fast.

## Error & side-effects
The bug is silent: there is no assertion or diagnostic. Under AddressSanitizer
the read would be flagged as a heap-use-after-free. In release builds the old
memory may still contain `42` (not yet overwritten), masking the defect.
The correct value might print, giving false confidence.

## Intended flaws
- [correctness] Reference `first` is captured before a reallocation-triggering loop; dereferencing it afterward is use-after-free / undefined behavior.
- [error-and-side-effects] No crash or diagnostic in typical release builds; bug is silent and may only surface under sanitizers or different allocators.

## Suggested improvements
- Use an index: `size_t first_idx = 0;` and print `v[first_idx]` after the loop.
- Or call `v.reserve(n + 1)` before taking any reference (eliminates reallocation,
  but this is fragile — safer to just use an index).
- Document the invalidation rule: any `push_back` / `insert` / `resize` may
  invalidate ALL existing references, pointers, and iterators into a `std::vector`.
