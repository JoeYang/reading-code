# c-smells: known-size fill without reserve
- concept: 02-data-structures / iterator-invalidation
- bucket: c-smells
- learning-objective: recognize the anti-pattern of growing a known-size vector via push_back without reserve, and the reallocation cost it incurs.

## The smell
`build_squares` knows it will produce `n` elements, but starts with an empty
vector and `push_back`s n times with no `reserve`. As the vector grows it
reallocates geometrically (capacity 1→2→4→8→…), each reallocation allocating a
new buffer and copying all existing elements. The result is correct, but the
work is O(n) extra copies and several allocations that were avoidable.

## Why it matters
- On a hot path, repeated reallocation + copy is wasted latency and memory
  traffic, and it churns the allocator.
- Each reallocation also invalidates any outstanding references/iterators — the
  same hazard the d-bugs snippet exploits.

## The better way
```cpp
std::vector<int> v;
v.reserve(n);                 // one allocation up front
for (int i = 0; i < n; ++i)
    v.push_back(i * i);       // no further reallocation
```
Reserve when the final size is known (or approximable). For trivially-sized,
known data, constructing with a size and assigning is also fine.

## Try
- `bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/c-smells:c-smells`
- Expected: size = 1000, last = 998001. (Correct output — the smell is the
  avoidable reallocation cost, not a wrong result.)
