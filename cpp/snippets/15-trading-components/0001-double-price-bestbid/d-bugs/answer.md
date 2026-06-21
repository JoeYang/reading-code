# Order book: double prices and linear best-bid scan
- category: 15-trading-components
- difficulty: 3
- lenses-tested: [correctness, performance]
- learning-objective: Recognize that prices should be integer ticks, not doubles (floating-point == is unreliable), and that best-bid lookup should be O(log n)/O(1) via an ordered container, not an O(n) linear scan.

## Correctness
Prices are stored as `double`, and `remove()` compares them with `==`. Binary
floating point cannot represent most decimal price increments exactly: `100.10`
is stored as the nearest representable binary value. The literal `100.10` in
`add` and the literal `100.10` passed to `remove` happen to be the *same* token
in this file, so they round identically and the removal works in this program.
But the moment the price to remove arrives from a different computation — a sum
(`100.00 + 0.10`), a parse of a decimal string, an exchange-supplied value, or a
tick arithmetic (`base + n * tick_size`) — the result can differ from the stored
`double` by one ULP, and `price == x` returns false, so the level is silently
not removed. Relying on exact `==` for `double` prices is a latent correctness
bug; that it appears to work here is an artifact of using identical literals.

`best_bid()` is logically correct (it returns the maximum price), but returns a
sentinel `-1.0` for an empty book, which a caller could mistake for a real
(negative) price rather than "no bids" — a minor correctness/interface wrinkle.

## Clarity
The API reads clearly. The hazards are not visible at the surface: `double`
looks like the natural type for a price, and `==` looks like an ordinary
comparison. A reader must bring the domain knowledge that exchange prices are
discrete ticks and that float equality is unsafe.

## Performance
Both operations are O(n) linear scans over the level vector:
- `best_bid()` scans every level on each call. The best bid is read on the hot
  path on essentially every market-data update; an O(n) scan per quote does not
  scale and adds avoidable latency.
- `remove()` is O(n) to find the price plus O(n) to shift elements after the
  `vector::erase`.

A price-keyed ordered container (e.g. `std::map<int_ticks, Level>` or a sorted
array / flat structure) gives O(log n) lookup/removal and O(log n) (or O(1) with
a cached top-of-book pointer) best-bid retrieval. Production books typically keep
top-of-book cached and use an array indexed by tick for O(1) access.

## Error & side-effects
No leaks or exceptions. The notable issue is the silent-failure mode: a
`remove()` that does not match simply returns having done nothing, with no
indication the level is still in the book — which would leave a stale level and
corrupt the book state. There is also no handling of duplicate prices or of the
empty-book case beyond the `-1.0` sentinel.

## Intended flaws
- [correctness] `remove()` compares `double` prices with `==`; floating-point equality is unreliable for decimal prices, so a price that differs by one ULP (e.g. from arithmetic or parsing) fails to match and the level is silently not removed. (It only works here because identical literals round identically.)
- [performance] `best_bid()` is an O(n) linear scan called on the hot path, and `remove()` is O(n) search plus O(n) erase-shift; an ordered/keyed structure would give O(log n) or O(1).

## Suggested improvements
- Store prices as **integer ticks** (`int64_t price_ticks = round(price / tick_size)`).
  Integer comparison is exact, so `==`/ordering are reliable, and integers are
  faster than doubles. Convert to/from display price only at the edges.
- Keep levels in a price-ordered container keyed by tick:
  ```cpp
  std::map<int64_t, int, std::greater<>> bids;  // highest price first
  // best bid:
  int64_t best = bids.begin()->first;           // O(1) front, O(log n) insert/erase
  bids.erase(price_ticks);                       // O(log n), exact key match
  ```
  Or cache top-of-book for O(1) best-bid reads.
- Make `best_bid()` return a status / `std::optional` for the empty book instead
  of a magic `-1.0`, and have `remove()` report whether a level was actually
  removed.
