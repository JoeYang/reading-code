# Timing an interval with system_clock instead of steady_clock
- category: 14-time-and-measurement
- difficulty: 2
- lenses-tested: [correctness, clarity]
- learning-objective: Know that interval/duration measurement must use a monotonic clock (steady_clock); system_clock is a wall clock that can jump or run backward (NTP, DST, manual set), so subtracting two readings can yield wrong or negative durations.

## Correctness
The elapsed time is computed by subtracting two `system_clock::now()` readings.
`std::chrono::system_clock` represents wall-clock (civil) time and is **not
monotonic**: it can be stepped forward or backward at any moment by NTP slew/step
corrections, manual clock changes, or (depending on platform configuration)
leap-second handling. If the wall clock is adjusted between `start` and `end`,
`end - start` can be far too large, far too small, or even **negative** — and
because the difference is cast to a signed `microseconds` count, a backward jump
yields a negative "elapsed" value, which is nonsensical for a duration.

The correct clock for measuring an interval is `std::chrono::steady_clock`,
which is guaranteed monotonic (never decreases) and whose tick rate is constant;
it is the only standard clock suitable for stopwatch-style measurement. (Note:
`high_resolution_clock` is often just an alias for one of the other two and may
even alias `system_clock`, so it is not a safe substitute by name.)

Under normal conditions with no clock adjustment the program prints a plausible
number, which is exactly why the bug hides — it only manifests when the wall
clock happens to move during the measured window.

## Clarity
The variable names (`start`, `end`, `elapsed`) and the `microseconds` cast all
correctly communicate "I am measuring a duration." That intent directly
contradicts the chosen clock: a reader who knows the chrono clocks will see the
mismatch immediately, while one who treats all three clocks as interchangeable
will not. Using `system_clock` for a stopwatch is a readability/intent flaw as
much as a correctness one.

## Performance
Not primarily a performance snippet, but two incidental notes:
- The clock choice does not affect measurement overhead materially here.
- `do_work()` returns `acc` and the result is printed, so the loop is observable
  and will not be optimized away — the measurement is of real work. (If the
  result were unused, the optimizer could elide the loop and the timing would
  measure nothing; that pitfall is avoided here by consuming `result`.)

## Error & side-effects
No resource or exception issues. The "error" is a silent measurement fault: a
clock jump produces a wrong or negative duration with no diagnostic. In a
latency-sensitive context (e.g. logging tick-to-trade latency), a wall-clock
jump could corrupt a histogram or trigger false alarms.

## Intended flaws
- [correctness] Uses `system_clock` (a non-monotonic wall clock) to measure an interval; an NTP/DST/manual adjustment between the two `now()` calls makes `end - start` wrong or negative. The monotonic `steady_clock` is required for durations.
- [clarity] The names and `microseconds` cast advertise a duration measurement, contradicting the wall-clock choice — misleading intent for any reader.

## Suggested improvements
- Use the monotonic clock for the interval:
  ```cpp
  auto start = std::chrono::steady_clock::now();
  long result = do_work();
  auto end = std::chrono::steady_clock::now();
  auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
  ```
- Reserve `system_clock` for timestamps that must map to civil time (log lines,
  on-wire timestamps), never for measuring elapsed time.
- For sub-microsecond hot-path profiling, consider a higher-resolution monotonic
  source (e.g. `rdtsc` with a calibrated frequency), but `steady_clock` is the
  correct portable default.
