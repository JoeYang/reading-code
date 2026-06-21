# Explicit std::move on return value defeats NRVO
- category: 06-modern-cpp-idioms
- difficulty: 2
- lenses-tested: [performance, clarity]
- learning-objective: Recognize that returning a named local variable with an explicit std::move suppresses Named Return Value Optimization (NRVO), which may force a move-construction where elision would have placed the object directly in the caller's storage at zero cost.

## Correctness
The function produces the correct result: a vector of size `n` filled with
`0..n-1`. The explicit `std::move` does not change observable behavior for the
caller.

## Clarity
`return std::move(result)` looks like a deliberate optimization — a reader
might assume the author is being careful to avoid a copy. In fact it signals a
misunderstanding of how return-value optimization works. Modern C++ style is
`return result;` because the compiler will either apply NRVO (zero cost) or at
worst implicitly treat the named return as an rvalue (move). The explicit
`std::move` is not only unnecessary but actively harmful.

## Performance
NRVO (Named Return Value Optimization) is a mandatory elision under C++17 only
for prvalue returns, but for named locals it is still permitted as an
optimization. When the compiler can apply NRVO, the local `result` is
constructed directly in the memory of the caller's `data` variable — no copy,
no move, zero overhead.

`return std::move(result)` converts the return expression to an rvalue
reference. This turns a potential elision (zero-cost construction in place) into
a move construction (pointer swap + nulling the source). Many compilers will
still optimize this away, but the standard does not guarantee it, and some
compiler/optimization-level combinations do emit a move. The worst case is
slightly more instructions and a lost elision opportunity.

## Error & side-effects
No resource safety issues. The vector is correctly owned and destroyed. No
exception-safety concern is introduced or removed by the explicit move.

## Intended flaws
- [performance] `return std::move(result)` suppresses NRVO: it converts the prvalue return into a move-construction rather than allowing the compiler to elide all copies and moves via in-place construction.
- [clarity] The explicit `std::move` misleads readers into thinking a copy was being prevented; it actually works against the language's built-in elision rules.

## Suggested improvements
- Write `return result;` — the compiler will apply NRVO (or at minimum treat
  the named variable as an implicit rvalue and move it) per the C++ standard.
- Never write `return std::move(local_variable)` when the type matches the
  function's return type. The rule is: trust the compiler for named local
  returns; only use `std::move` on a return if you are returning a function
  parameter or a member variable.
