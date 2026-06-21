# Signed integer overflow is undefined behavior
- category: 17-undefined-behavior
- difficulty: 3
- lenses-tested: [correctness, clarity]
- learning-objective: Understand that signed integer overflow is UB in C++ (not defined two's-complement wraparound), so the compiler may assume it never happens and optimize accordingly — the result is unreliable, not merely "wrapped."

## Correctness
Both computations overflow a 32-bit `int` (`INT_MAX = 2,147,483,647`):

- `sum(1..100000) = 100000 * 100001 / 2 = 5,000,050,000`, which exceeds
  `INT_MAX`. The repeated `sum += i` overflows partway through the loop.
- `a * b = 100000 * 100000 = 10,000,000,000`, also far over `INT_MAX`. Crucially
  `a * b` is computed in `int` (both operands are `int`, no promotion to a wider
  type) *before* being stored, so the multiplication itself overflows; widening
  `product` to `long` would not help.

**Signed integer overflow is undefined behavior** in C++ ([expr] / [basic]),
unlike unsigned arithmetic which is defined modular wraparound. It is *not*
guaranteed two's-complement wraparound. The program will typically print some
wrapped/garbage value (e.g. `705032704` for the sum), but the standard places no
constraint on the result, and the bug is not just "wrong number":

- The compiler is permitted to **assume overflow never occurs** and optimize on
  that assumption. For example, `i <= N` loop conditions and `a*b` bounds may be
  treated as if they cannot overflow, so under optimization the program may
  produce a *different* wrong answer, an "impossible" branch, or even an infinite
  loop in related patterns (the classic `for (int i = 0; i <= n; ++i)` where the
  compiler proves `i` never wraps).
- With `-fsanitize=undefined` the overflow is reported as a runtime UB error;
  with `-ftrapv` it traps. So "it printed a number" is not evidence of
  correctness.

The exact printed values are therefore implementation/optimization-dependent and
must not be relied upon — observing a wrapped value is the lesson, not a contract.

## Clarity
The code reads as ordinary integer arithmetic; nothing signals that the
magnitudes blow past `INT_MAX`. The intent (compute a sum / a product) is clear,
but the type choice silently makes the intent unachievable. A reader has to know
the value ranges and that `int` is (almost always) 32-bit to spot it — the type
is the bug.

## Performance
Not a performance snippet. (Tangentially: signed types are sometimes preferred in
hot loops precisely because the compiler may assume no overflow and vectorize/
strength-reduce more aggressively — but that same assumption is what makes
overflowing them UB rather than benign wraparound.)

## Error & side-effects
No exceptions or resources, but UB is the worst kind of silent error: it can pass
casual testing (a wrapped value still prints), then change behavior under a new
compiler, optimization level, or architecture. Detection requires UBSan
(`-fsanitize=undefined`) or `-ftrapv`; ordinary builds give no warning by default
for runtime overflow.

## Intended flaws
- [correctness] `sum += i` overflows `int` while summing 1..100000 (result 5,000,050,000 > INT_MAX) — signed overflow is undefined behavior, so the accumulated value is unreliable, not a defined wrap.
- [correctness] `int product = a * b` computes `100000 * 100000` in `int` (no widening before the multiply), overflowing `INT_MAX` — again signed-overflow UB; widening `product` alone does not fix it.
- [clarity] The `int` type choice silently contradicts the value ranges the code intends to compute; nothing in the code signals the overflow.

## Suggested improvements
- Use a type wide enough for the range, and ensure the *operation* is done in
  that type:
  ```cpp
  long long sum = 0;
  for (int i = 1; i <= N; ++i) sum += i;          // accumulates in 64-bit

  long long product = 1LL * a * b;                 // multiply in 64-bit
  // or: auto product = static_cast<long long>(a) * b;
  ```
  Note the cast/`1LL` must apply to an operand of the multiply, not just the
  result variable, so the multiplication itself is 64-bit.
- For values that genuinely cannot fit, detect overflow explicitly with
  `__builtin_mul_overflow` / `__builtin_add_overflow` (or C++26
  `std::add_sat`/checked arithmetic) and handle the error.
- Build with `-fsanitize=undefined` (or `-ftrapv` in debug) to catch signed
  overflow at runtime; never assume two's-complement wrap for signed types.
