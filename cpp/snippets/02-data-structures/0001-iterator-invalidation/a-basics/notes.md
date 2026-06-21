# a-basics: using std::vector
- concept: 02-data-structures / iterator-invalidation
- bucket: a-basics
- learning-objective: read basic std::vector usage — construction, push_back, size, element access, range-for.

## What the code does
Creates an empty `std::vector<int>`, appends 10/20/30, then reads `size()`,
indexed elements, `front()`/`back()`, and sums via a range-based for loop.

## Key points to observe when you run it
- `size()` reports the number of elements (3), independent of capacity.
- `v[i]`, `front()`, `back()` read elements; all are O(1).
- Range-based `for (int x : v)` iterates by value here (a copy of each int).

## Try
- `bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/a-basics:a-basics`
- Expected: size = 3, v[0] = 10, front/back = 10/30, sum = 60.
