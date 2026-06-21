# Template parameter taken by value causes unnecessary deep copy
- category: 05-templates-metaprogramming
- difficulty: 2
- lenses-tested: [performance, clarity]
- learning-objective: Recognize that an unconstrained template parameter passed by value copies the entire argument, even for large containers; const reference is almost always the correct default for read-only access.

## Correctness
The logic is correct: both loops produce the same sum and the consistency check
never fires. The function returns the expected value.

## Clarity
`sum_twice(T container)` looks like a generic algorithm. The by-value parameter
appears innocuous for small `T` (e.g. `int`, `double`) but is silently
catastrophic for large containers. There is no `const&` nor any comment warning
about the copy. A caller who passes a large `std::vector` cannot tell from the
signature that a full copy will be made.

## Performance
When called with `std::vector<int>(1'000'000)`, the template is instantiated
as `sum_twice(std::vector<int> container)`. At the call site a deep copy is
performed: 1 million integers allocated and copied before the function body
runs. The copy is completely unnecessary because the function only reads the
container. On a hot trading path, or for larger containers, this allocation and
copy is a significant and avoidable cost.

## Error & side-effects
No incorrect resource handling. The copied vector is destroyed when the function
returns, so there is no leak. The issue is purely unnecessary overhead.

## Intended flaws
- [performance] Template parameter `T container` is taken by value, forcing a deep copy of the entire argument (1 M ints) on every call, even though the function never modifies it.
- [clarity] The function signature does not communicate that the caller's container will be copied; using `const T&` would be self-documenting and zero-cost.

## Suggested improvements
- Change the signature to `template <class T> long sum_twice(const T& container)`.
  This is the correct default for any read-only generic parameter.
- If the function needs to mutate a local copy, make that explicit: `T local = container;`
  inside the body — this makes the copy visible and intentional.
- Consider constraining `T` with a concept (e.g. `std::ranges::range`) so the
  interface is both self-documenting and type-safe.
