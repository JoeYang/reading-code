# Baseline Assessment — 2026-06-21

First baseline for the C++ code-reading trainer. 6 snippets, one per tier,
difficulty 2–4. Graded 1–5 per lens (1 missed · 2 partial · 3 solid ·
4 thorough · 5 expert).

## Per-snippet results

### 1. 02-data-structures / iterator-invalidation (diff 3)
- Lenses tested: correctness, error-and-side-effects
- User: described what the code does mechanically; missed the dangling-reference / use-after-free from vector reallocation.
- Scores — correctness 1, clarity 2, performance 1, error 1
- Follow-up learning (strong): asked how to safely keep the first element, *why* a reference dangles on resize, and whether a vector reallocates on every push_back. Learned reference-vs-value-vs-index and geometric (2×) growth.

### 2. 06-modern-cpp-idioms / pessimizing-move (diff 2)
- Lenses tested: performance, clarity
- User: thought `std::move` performs a copy (inverted — it enables a move); thought the vector was zero-filled (it's 0..n-1 via iota). Missed that `return std::move(local)` pessimizes (defeats NRVO).
- Scores — correctness 2, clarity 2, performance 1, error 1

### 3. 09-cpu-and-codegen / unpredictable-branch (diff 3)
- Lenses tested: performance, clarity
- User: spotted two passes + "don't need to store each element" (valid but tangential); missed branch misprediction (the lesson: ~50% random branch → pipeline flushes). Learned the branchless `total += (v>thr)*v` fix.
- Scores — correctness 2, clarity 2, performance 2, error 1

### 4. 10-atomics-memory-model / relaxed-publish (diff 4)
- Lenses tested: correctness, performance
- User: asked what `memory_order_relaxed` means, then correctly concluded the result is unguaranteed / "sometimes works, sometimes not, which makes it bad" — the right correctness verdict (data race, no happens-before). Strongest reasoning of the set.
- Scores — correctness 3, clarity 1, performance 1, error 2

### 5. 13-wire-protocols-parsing / reinterpret-header (diff 4)
- Lenses tested: correctness, error-and-side-effects
- User chose "walk me through it" — TEACH-THROUGH, not graded. Covered: missing bounds check (OOB read; struct sizeof 8 with padding vs 6-byte wire), strict-aliasing + alignment UB, endianness ignored. Safe idiom: bounds-check → memcpy per field at wire offsets → ntohs/ntohl.
- Scores — not assessed (revisit in first quiz).

### 6. 15-trading-components / double-price-bestbid (diff 3)
- Lenses tested: correctness, performance
- User (best answer): nailed the O(n) linear-scan-on-hot-path performance flaw and the unsorted-vector scaling concern; caught the empty-book `-1.0` sentinel and the remove-only-one / duplicate-price gap. Missed the headline correctness flaw: floating-point `==` on prices (use integer ticks).
- Scores — correctness 3, clarity 2, performance 4, error 2

## Aggregated scores (category × lens)

| category | correctness | clarity | performance | error-and-side-effects |
|---|---|---|---|---|
| 02-data-structures | 1 | 2 | 1 | 1 |
| 06-modern-cpp-idioms | 2 | 2 | 1 | 1 |
| 09-cpu-and-codegen | 2 | 2 | 2 | 1 |
| 10-atomics-memory-model | 3 | 1 | 1 | 2 |
| 13-wire-protocols-parsing | — | — | — | — |
| 15-trading-components | 3 | 2 | 4 | 2 |

## Observations

**Strengths**
- Concurrency reasoning: reached the correct verdict on the relaxed-publish data race (with light scaffolding).
- Order-book / systems design: identified the O(n) hot-path scan and unsorted-storage scaling issue immediately.
- Excellent "why" follow-up questions; learns fast from worked examples and diagrams.

**Weaknesses (first-quiz targets)**
- Object lifetime / UB: dangling references, vector invalidation (02), and move semantics (06).
- Microarchitecture-aware performance: branch prediction (09); the habit of pivoting from algorithmic to hardware cost.
- Error & side-effects lens: consistently the lowest — tends to focus on the happy path and miss silent-failure modes.
- Wire-protocol parsing (13): not yet assessed — known gap, quiz next.

**Note on calibration:** early answers were terse (still learning the four-lens format); the trajectory across the session was clearly upward (02 → 15). Scores reflect this first cold read, not ceiling.
