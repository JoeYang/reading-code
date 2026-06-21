# b-advanced: capacity, reserve, emplace, iterators
- concept: 02-data-structures / iterator-invalidation
- bucket: b-advanced
- learning-objective: distinguish size from capacity; use reserve to avoid reallocation; emplace_back to construct in place; iterator traversal.

## What the code does
Reserves capacity 4 before inserting, constructs Points in place with
`emplace_back`, traverses with explicit iterators, then prints size vs capacity.

## Key points to observe
- `reserve(n)` sets capacity up front so subsequent `push_back`/`emplace_back`
  up to n do NOT reallocate — important on hot paths and for reference validity.
- `capacity()` ≥ `size()`; capacity changes only on reallocation.
- `emplace_back(args...)` constructs the element in place from constructor args,
  avoiding a temporary + move that `push_back(Point{...})` would do.
- Iterators (`begin()`/`end()`) are the general traversal primitive; range-for
  is sugar over them.

## Try
- `bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/b-advanced:b-advanced`
- Expected: cap after reserve = 4, the two points, size = 2 with cap >= 4.
