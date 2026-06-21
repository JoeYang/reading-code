# Data-dependent branch causes high mispredict rate on random input
- category: 09-cpu-and-codegen
- difficulty: 3
- lenses-tested: [performance, clarity]
- learning-objective: Recognize that a conditional accumulation over random data causes ~50% branch mispredictions; a branchless formulation (predicated add or conditional move) eliminates the mispredict penalty and often allows auto-vectorisation.

## Correctness
The function is correct: it sums all elements strictly greater than `threshold`
using a fixed-seed RNG, so the result is deterministic and reproducible across
runs. No overflow risk for 10 M values in range [0, 999] accumulated into a
`long`.

## Clarity
The intent is clear and the code is easy to read. The potential problem is not
visible in the source: nothing signals that the data is randomly distributed or
that the branch will be unpredictable at runtime. A reader who sees only the
function body would consider it idiomatic. The mismatch between the code's
appearance and its runtime cost on random data is the lesson.

## Performance
`if (v > threshold)` where `v` is uniformly distributed in [0, 999] and
`threshold = 500` means the branch is taken ~49.9% of the time — effectively
a coin flip. Modern CPUs use dynamic branch predictors (bimodal, TAGE, etc.)
that learn patterns. A 50% random branch is unlearnable; the predictor will
mispredict roughly half the 10 million iterations, flushing the pipeline on
each mispredict (typical penalty: 10–20 cycles on modern out-of-order cores).

A branchless alternative:
```cpp
total += (long)(v > threshold) * v;
```
The comparison produces 0 or 1; multiplying by `v` either adds `v` or adds 0.
No conditional branch is generated; the compiler emits a `cmov` or a
multiply-by-mask. With no branch mispredictions, this loop can also be
auto-vectorised using SIMD instructions, further multiplying throughput.

An alternative: sort the array first so the `if` is taken monotonically — this
makes the branch perfectly predictable but adds O(N log N) sorting cost that
dwarfs the benefit for a one-shot pass.

## Error & side-effects
No resource or correctness issues. The function is pure and side-effect-free.
`long` is large enough that no overflow occurs for the given parameters.

## Intended flaws
- [performance] The `if (v > threshold)` branch on uniformly distributed random data is taken ~50% of the time and is therefore maximally unpredictable; each mispredict flushes the pipeline and costs 10–20 cycles, adding up across 10 million iterations.
- [clarity] The code looks correct and idiomatic but gives no hint that the branch will mispredict badly on random input; the performance cliff is invisible from the source alone.

## Suggested improvements
- Replace the conditional with a branchless predicated add:
  ```cpp
  total += (long)(v > threshold) * v;
  ```
  This generates a comparison + conditional-move or multiply, no branch, and
  enables the compiler to auto-vectorise with SIMD.
- Profile with `perf stat` or Intel VTune to confirm branch mispredict rate
  before and after the change.
- Document in comments that the function is designed for random/unsorted input
  and uses a branchless path for that reason.
- If sorting the input is acceptable upstream, sorting first makes a simple
  `if` branch perfectly predictable and allows early exit.
