# Exceptions as control flow + a leak on the throw path
- category: 16-error-and-side-effects
- difficulty: 3
- lenses-tested: [error-and-side-effects, performance]
- learning-objective: Recognize that using exceptions for an expected outcome ("not found") is both costly and obscures flow, and that raw `new` with an early-exit/throw path leaks — RAII (unique_ptr) is the correct ownership model.

## Correctness
The happy path is correct: `lookup(2)` returns `20`, and the missing-key case is
caught in `main`, so the program runs to completion and prints both lines. There
is no logic error in *what* it computes; the problems are in *how* it signals and
manages resources.

## Clarity
"Not found" is an ordinary, expected result of a lookup, not an exceptional
condition. Modeling it with `throw` means the caller cannot tell from the
signature that a normal miss is possible, must wrap calls in `try`/`catch`, and
the control flow jumps non-locally. A `bool`/`std::optional`/error-code return
makes the contract explicit and keeps the flow linear and readable. Using
exceptions for expected outcomes is a recognized anti-pattern that hurts both
readability and reasoning about flow.

## Performance
Throwing and catching is expensive relative to a normal return. The "zero-cost
exceptions" model (table-based unwinding, the common ABI on x86-64/AArch64) makes
the *non-throwing* path free, but the *throwing* path is slow: it walks unwind
tables, runs cleanup, and performs a global lookup. On a hot path where misses
are common (e.g. an order not in a book, a symbol not in a map), paying tens to
hundreds of nanoseconds (or more) per miss to throw/catch is a serious latency
defect. Expected outcomes must use cheap returns; reserve exceptions for truly
exceptional, rare faults.

## Error & side-effects
There is a **memory leak on the not-found path**. `scratch` is allocated with
raw `new[]`, and it is only `delete[]`d on the successful-return branch. When the
function `throw`s, that `delete[]` is skipped and the 256-byte allocation is
leaked. Every missed lookup leaks; on a hot path with frequent misses this is an
unbounded leak. This is the classic raw-`new`-without-RAII bug: any path that
leaves the scope before the manual `delete` (an exception, an early `return`, or
a future edit adding one) leaks the resource. RAII (a smart pointer or
stack buffer) releases on *every* exit path, including stack unwinding.

(The exception object itself is handled correctly — caught by reference, no slicing — so the leak is specifically the `scratch` buffer, not the exception.)

## Intended flaws
- [error-and-side-effects] Raw `new char[256]` is freed only on the success branch; the `throw` path skips `delete[]`, leaking the buffer on every not-found lookup. No RAII guards the resource against the non-happy exit.
- [error-and-side-effects] / [performance] "Not found" — an expected outcome — is signaled with an exception (exceptions as control flow), which obscures the flow and makes the common-miss path pay the slow throw/catch cost instead of a cheap return.

## Suggested improvements
- Signal the expected outcome with a value, not an exception:
  ```cpp
  std::optional<int> lookup(int key);   // empty == not found, cheap return
  ```
- Manage the buffer with RAII so it is freed on every path:
  ```cpp
  auto scratch = std::make_unique<char[]>(256);  // freed on return AND on throw
  ```
  or, since it is small and short-lived, use a stack array (`char scratch[256];`)
  and avoid the heap entirely.
- Reserve `throw` for genuinely exceptional, rare failures (corrupt state,
  unrecoverable I/O error), never for routine "absent" results on a hot path.
