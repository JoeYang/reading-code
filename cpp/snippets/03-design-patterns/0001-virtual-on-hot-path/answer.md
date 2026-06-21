# Virtual dispatch on a hot-path loop
- category: 03-design-patterns
- difficulty: 3
- lenses-tested: [performance, clarity]
- learning-objective: Recognize that runtime virtual dispatch inside a tight inner loop prevents inlining, pollutes the branch-target buffer, and incurs an indirect call per iteration — costs that compound to measurable latency at scale.

## Correctness
The logic is correct: `run` accumulates `strat->compute(i)` for each iteration
and returns the total. No out-of-bounds access or UB is present.

## Clarity
The polymorphic Strategy pattern is idiomatic and easy to read in isolation.
The concern is context: the comment says "many iterations" yet the interface
offers no hint that the call site is latency-sensitive. A reader needs to look
at both the interface AND the call site to see the mismatch.

## Performance
`strat->compute(i)` is an indirect virtual call resolved through the vtable at
runtime on every one of the 50 million iterations. Costs:
- The compiler cannot inline `DoubleIt::compute` even though the concrete type
  is known at the call site — the base-pointer type hides it.
- Each iteration loads the vtable pointer, dereferences it to find the function
  address, and performs an indirect branch — that is branch-target-buffer
  pressure and an extra memory load.
- No auto-vectorisation: the loop body is not visible to the compiler as a
  simple arithmetic operation.
A template/CRTP design or a direct call to `DoubleIt::compute` lets the
compiler inline, constant-fold, and auto-vectorise the body to near-zero cost.

## Error & side-effects
No resource or error-handling issues. The virtual destructor is correctly
declared. The loop runs entirely inside a single thread.

## Intended flaws
- [performance] Virtual dispatch (`strat->compute`) called 50 million times inside the inner loop defeats inlining and prevents auto-vectorisation; a zero-cost alternative (template/CRTP) exists.
- [clarity] The Strategy interface gives no indication that callers may use it on a hot path; a reader of the interface alone cannot assess the performance risk.

## Suggested improvements
- Template the `run` function on the strategy type so the concrete `compute`
  is visible and can be inlined:
  ```cpp
  template <class S>
  long run(const S& strat, int n) { ... }
  ```
- Or use CRTP: `template <class Derived> struct Strategy { ... }`.
- If runtime polymorphism is genuinely needed, document the performance
  implication; consider `std::function` with a known-inline-able target
  or a function-pointer approach that at least makes the cost explicit.
- At a minimum, move hot-path strategy selection outside the loop (e.g. a
  branch before the loop selecting a concrete implementation).
