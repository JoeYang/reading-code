# Progress Profile

- baseline_done: true
- last_quiz: 2026-06-21
- next_due: 2026-06-28     # set to last_quiz + 7 days after each session
- quiz_count: 0       # number of weekly quizzes completed (for trend)

## Skill matrix (category × lens, 1–5; blank = not yet assessed)

| category | correctness | clarity | performance | error-and-side-effects |
|---|---|---|---|---|
| 01-syntax |  |  |  |  |
| 02-data-structures | 1 | 2 | 1 | 1 |
| 03-design-patterns |  |  |  |  |
| 04-advanced-cpp |  |  |  |  |
| 05-templates-metaprogramming |  |  |  |  |
| 06-modern-cpp-idioms | 2 | 2 | 1 | 1 |
| 07-memory-management |  |  |  |  |
| 08-cache-and-data-layout |  |  |  |  |
| 09-cpu-and-codegen | 2 | 2 | 2 | 1 |
| 10-atomics-memory-model | 3 | 1 | 1 | 2 |
| 11-lock-free |  |  |  |  |
| 12-networking-kernel-bypass |  |  |  |  |
| 13-wire-protocols-parsing |  |  |  |  |
| 14-time-and-measurement |  |  |  |  |
| 15-trading-components | 3 | 2 | 4 | 2 |
| 16-error-and-side-effects |  |  |  |  |
| 17-undefined-behavior |  |  |  |  |

## Ranked weaknesses
_(lowest cells first; first /cpp-quiz should target these)_

1. 02-data-structures — correctness (1), performance (1), error-and-side-effects (1): missed dangling reference / vector invalidation.
2. 06-modern-cpp-idioms — performance (1), error (1): move semantics / NRVO not yet understood.
3. 10-atomics-memory-model — clarity (1), performance (1): got the correctness verdict but not the memory-ordering cost model.
4. 09-cpu-and-codegen — error (1); performance (2): branch-misprediction / microarchitecture awareness.
5. **error-and-side-effects lens overall** — lowest across the board (mostly 1–2): tends to miss silent-failure modes.
6. 13-wire-protocols-parsing — not assessed (teach-through); known gap, assess in first quiz.
7. Not yet assessed at all: 01, 03, 04, 05, 07, 08, 11, 12, 14, 16, 17.

Strengths to maintain: concurrency correctness (10), order-book/performance design (15-performance = 4).

## Learning progression (buckets studied per concept)

Marked by /cpp-learn. Legend: ✓ studied (date) · blank = not yet.

| topic | concept | a-basics | b-advanced | c-smells | d-bugs (quizzed) |
|---|---|---|---|---|---|
| 02-data-structures | 0001-iterator-invalidation |  |  |  |  |
