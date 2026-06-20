# C++ Trainer — Vertical Slice Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build the minimal end-to-end experience of the C++ code-reading trainer — a runnable Bazel build, one teaching snippet per topic (17), a snippet index, progress scaffolding, and the three slash commands — so the user can try the full quiz loop before authoring more content.

**Architecture:** Snippets are tiny C++ programs (each its own Bazel target) that deliberately contain flaws; a hidden `answer.md` per snippet is the grading key. The "engine" is three project slash commands (`/cpp-assess`, `/cpp-quiz`, `/cpp-progress`) that Claude executes in-session: show code → user reasons across 4 lenses → Claude grades against `answer.md` → write progress. No application code beyond the snippets and a thin Bazel wrapper.

**Tech Stack:** Bazel (bzlmod, `rules_cc`), C++20, Markdown slash commands, Markdown progress logs.

---

## Notes on this plan's style

This is a **content + thin-build** slice, not a typical code project, so the plan adapts standard TDD:

- For the **Bazel build**, "the test" is `bazel build //...` and `bazel run` succeeding.
- For **snippets**, the verification is: the snippet builds & runs, and its `answer.md` honestly lists every planted flaw (per `.claude/rules/snippet-authoring.md`).
- For **slash commands** (Markdown prompt files), there is no unit test; verification is a manual dry-run described in the final task.

Task 2 writes ONE complete exemplar snippet (full code) to lock the format and prove the toolchain. Task 3 authors the other 16 from a precise per-snippet spec table + the authoring recipe — deliberately NOT pre-writing 16 full bodies here, since that would duplicate the execution work; the spec rows are detailed enough to be unambiguous.

---

## File structure

```
reading-code/
├── MODULE.bazel                       # bzlmod root; rules_cc dep
├── .bazelversion                      # pin Bazel version
├── tools/
│   ├── BUILD.bazel                    # empty package marker
│   └── snippet.bzl                    # cc_snippet() macro
├── cpp/
│   ├── README.md                      # curriculum index (6 tiers, 17 categories)
│   └── snippets/
│       ├── index.md                   # generated catalog (selection source)
│       ├── 01-syntax/0001-dangling-reference-return/{code.cpp,answer.md,BUILD.bazel}
│       ├── 02-data-structures/0001-iterator-invalidation/...
│       ├── ... (one snippet dir per category 03..17) ...
│       └── 17-undefined-behavior/0001-signed-overflow/...
├── progress/
│   ├── profile.md                     # skill matrix + weaknesses + dates
│   ├── assessment/.gitkeep
│   └── sessions/.gitkeep
├── .claude/commands/
│   ├── cpp-assess.md
│   ├── cpp-quiz.md
│   └── cpp-progress.md
├── java/{README.md,.gitkeep}          # placeholder
└── python/{README.md,.gitkeep}        # placeholder
```

---

### Task 1: Bazel scaffolding

**Files:**
- Create: `MODULE.bazel`
- Create: `.bazelversion`
- Create: `tools/BUILD.bazel`
- Create: `tools/snippet.bzl`

- [ ] **Step 1: Confirm Bazel is installed**

Run: `bazel --version`
Expected: a version string (e.g. `bazel 7.x` or `8.x`). If `command not found`, STOP and escalate — do not auto-install per global rules.

- [ ] **Step 2: Pin the Bazel version**

Create `.bazelversion` with the installed version (verified 2026-06-20: `bazel 9.1.0`):

```
9.1.0
```

- [ ] **Step 3: Write `MODULE.bazel`**

```python
module(
    name = "reading_code",
    version = "0.1.0",
)

bazel_dep(name = "rules_cc", version = "0.2.19")
```

Note: `rules_cc 0.2.19` was verified against the Bazel Central Registry as the
newest stable release compatible with Bazel 9 (the 0.2.x series targets Bazel 8/9;
`0.0.x`/`0.1.0` are too old / yanked). `@rules_cc//cc:defs.bzl` still re-exports
`cc_binary` in 0.2.19, so the macro in Step 5 is correct. If a future Bazel needs
a different version, check https://registry.bazel.build/modules/rules_cc.

- [ ] **Step 4: Write `tools/BUILD.bazel`** (empty package marker so the `.bzl` is loadable)

```python
# Intentionally empty: marks tools/ as a Bazel package so snippet.bzl is loadable.
```

- [ ] **Step 5: Write `tools/snippet.bzl`**

```python
"""Thin wrapper to turn each teaching snippet into a runnable target."""

load("@rules_cc//cc:defs.bzl", "cc_binary")

def cc_snippet(name, srcs = ["code.cpp"], copts = None, **kwargs):
    """Build one snippet as a runnable cc_binary.

    Each snippet directory has a BUILD.bazel containing a single
    cc_snippet(name = "<dir-slug>") call; srcs defaults to code.cpp.
    """
    cc_binary(
        name = name,
        srcs = srcs,
        copts = (copts or []) + ["-std=c++20"],
        **kwargs
    )
```

- [ ] **Step 6: Verify the build graph loads** (no targets yet, should still succeed)

Run: `bazel build //...`
Expected: `INFO: Build completed successfully` with 0 targets (or a "no targets found" notice — both are acceptable; the point is no load/syntax error).

- [ ] **Step 7: Commit**

```bash
git add MODULE.bazel .bazelversion tools/
git commit -m "feat(build): minimal Bazel scaffolding with cc_snippet macro"
```

---

### Task 2: Exemplar snippet (locks format + proves toolchain)

**Files:**
- Create: `cpp/snippets/01-syntax/0001-dangling-reference-return/code.cpp`
- Create: `cpp/snippets/01-syntax/0001-dangling-reference-return/answer.md`
- Create: `cpp/snippets/01-syntax/0001-dangling-reference-return/BUILD.bazel`

- [ ] **Step 1: Write `code.cpp`** (deliberate flaw: returns a reference to a local)

```cpp
#include <iostream>
#include <string>

// Returns a greeting for the given name.
const std::string& make_greeting(const std::string& name) {
    std::string greeting = "Hello, " + name + "!";
    return greeting;  // returns reference to a local
}

int main() {
    const std::string& g = make_greeting("world");
    std::cout << g << '\n';
    return 0;
}
```

- [ ] **Step 2: Write `BUILD.bazel`**

```python
load("//tools:snippet.bzl", "cc_snippet")

cc_snippet(name = "0001-dangling-reference-return")
```

- [ ] **Step 3: Write `answer.md`** (the hidden grading key)

```markdown
# Dangling reference returned from a function
- category: 01-syntax
- difficulty: 2
- lenses-tested: [correctness, error-and-side-effects]
- learning-objective: Recognize that returning a reference to a local object is undefined behavior.

## Correctness
`make_greeting` returns `const std::string&` bound to `greeting`, a function-local
object destroyed when the function returns. Reading `g` in `main` is use of a
dangling reference — undefined behavior. It may "work" by luck on a given build.

## Clarity
Signature *looks* like a cheap no-copy accessor, which misleads the reader into
trusting the returned reference. The intent (return a freshly built string)
contradicts the return type.

## Performance
The (broken) attempt to avoid a copy is moot. Returning by value `std::string`
is correct and, with RVO / move, costs nothing extra here.

## Error & side-effects
No crash is guaranteed, so the bug is silent — the worst kind. No diagnostic
unless built with sanitizers (`-fsanitize=address`).

## Intended flaws
- [correctness] Returns reference to a local (`greeting`) → dangling reference / UB.
- [clarity] Return type implies a stable borrow that does not exist.

## Suggested improvements
- Return by value: `std::string make_greeting(const std::string& name)`.
- Or, if a borrow is truly intended, pass an output buffer or return a value the
  caller owns. Build with `-fsanitize=address,undefined` while developing.
```

- [ ] **Step 4: Build and run**

Run: `bazel run //cpp/snippets/01-syntax/0001-dangling-reference-return:0001-dangling-reference-return`
Expected: it compiles, links, and runs. Output may be `Hello, world!` or garbage, and the process may exit non-zero / crash — ALL of these confirm it *runs*; for UB snippets a non-zero exit is acceptable. The only failure that matters here is a *compile/link* error.

- [ ] **Step 5: Verify whole-repo build is green**

Run: `bazel build //...`
Expected: `Build completed successfully`, 1 target built.

- [ ] **Step 6: Commit**

```bash
git add cpp/snippets/01-syntax/
git commit -m "feat(snippets): add exemplar 01-syntax dangling-reference snippet"
```

---

### Task 3: The remaining 16 snippets

**Authoring recipe (apply to every row in the table below):**

For category `NN-...` create `cpp/snippets/NN-.../0001-<slug>/` with three files:

1. `code.cpp` — a small, self-contained program with a `main()` that compiles and runs under C++20, containing the listed deliberate flaw(s). Keep it readable in 2–4 minutes. Do NOT clang-format it.
2. `BUILD.bazel`:
   ```python
   load("//tools:snippet.bzl", "cc_snippet")

   cc_snippet(name = "0001-<slug>")
   ```
3. `answer.md` — same structure as the Task 2 exemplar: front matter (`category, difficulty, lenses-tested, learning-objective`), one section per lens (**Correctness, Clarity, Performance, Error & side-effects**), **Intended flaws** (each tied to a lens), **Suggested improvements**. Every planted flaw must appear under Intended flaws; never list a flaw the code lacks.

**Per-snippet spec table** (slug, difficulty, lenses, the concept, and the planted flaw):

| Category | slug | diff | lenses | Concept & deliberate flaw |
|---|---|---|---|---|
| 02-data-structures | iterator-invalidation | 3 | correctness, error-and-side-effects | Hold a pointer/iterator into a `std::vector`, then `push_back` (reallocation) and dereference the stale pointer → use-after-realloc. |
| 03-design-patterns | virtual-on-hot-path | 3 | performance, clarity | A `Strategy` interface with a virtual `compute()` called in a tight loop over millions of ticks. Flaw: runtime virtual dispatch where a template/CRTP would be zero-cost; also indirection hurts inlining. |
| 04-advanced-cpp | rule-of-three-double-free | 3 | correctness, error-and-side-effects | Class owns a raw `int*` (new in ctor, delete in dtor) but defines no copy ctor/assignment. Copying it → double free. |
| 05-templates-metaprogramming | template-by-value-copy | 2 | performance, clarity | `template <class T> T twice(T x)` taking a large container by value, copied on every call. Flaw: unnecessary copies; should take `const T&`. (Compiles & runs.) |
| 06-modern-cpp-idioms | pessimizing-move | 2 | performance, clarity | `return std::move(local);` from a function returning by value, defeating RVO/NRVO. Flaw: the move pessimizes; plain `return local;` is faster. |
| 07-memory-management | heap-alloc-in-loop | 3 | performance, error-and-side-effects | Hot loop does `new int[n]` / `delete[]` each iteration (or `std::vector` reallocated inside the loop). Flaw: per-iteration heap traffic on the hot path; hoist/pool it. |
| 08-cache-and-data-layout | false-sharing | 4 | performance, correctness | Struct with two counters on the same cache line, incremented by two threads. Flaw: false sharing destroys throughput; fix with alignment/padding (`alignas(64)`). |
| 09-cpu-and-codegen | unpredictable-branch | 3 | performance, clarity | Sum only elements `> threshold` over a large *random* array using an `if` in the loop. Flaw: data-dependent branch mispredicts; a branchless / sorted approach is far faster. |
| 10-atomics-memory-model | relaxed-publish | 4 | correctness, performance | Producer writes `payload` then sets `ready` with `memory_order_relaxed`; consumer reads `ready` then `payload`. Flaw: relaxed gives no happens-before → consumer may see stale `payload`; needs release/acquire. |
| 11-lock-free | spsc-nonatomic-index | 4 | correctness, performance | Single-producer/single-consumer ring buffer whose `head`/`tail` are plain `size_t` (not `std::atomic`), with no ordering. Flaw: data race / torn visibility across threads. |
| 12-networking-kernel-bypass | partial-recv | 3 | correctness, error-and-side-effects | A message reader that ignores the byte count returned by a read call and assumes the whole message arrived in one call, then parses `buf` as complete. Flaw: short reads & error (-1) unhandled; framing broken. **Do NOT call the real `recv()`/sockets** — define a local stub `ssize_t fake_recv(char* buf, size_t len)` that fills only part of `buf` and returns a short count (e.g. `len/2`); the snippet calls `fake_recv` so it runs deterministically with no network. |
| 13-wire-protocols-parsing | reinterpret-header | 4 | correctness, error-and-side-effects | Parse a byte buffer by `reinterpret_cast<const Msg*>(buf)` and read multi-byte fields directly. Flaw: no length/bounds check (OOB), ignores endianness, and strict-aliasing/alignment UB. |
| 14-time-and-measurement | wrong-clock | 2 | correctness, clarity | Measure a latency interval with `std::chrono::system_clock` (wall clock, can jump/NTP). Flaw: should use `steady_clock` for durations; also measuring a near-empty loop. |
| 15-trading-components | double-price-bestbid | 3 | correctness, performance | Tiny order book that stores price as `double` and finds best bid by linear scan, comparing prices with `==`. Flaw: floating-point equality on prices + O(n) best-bid; use integer ticks + an ordered structure. |
| 16-error-and-side-effects | exception-control-flow | 3 | error-and-side-effects, performance | Hot-path function uses `throw`/`catch` for an ordinary "not found" case and `new`s a buffer that leaks on the early-return path (no RAII). Flaw: exceptions for control flow + leak; use error codes/`std::optional` + RAII. |
| 17-undefined-behavior | signed-overflow | 3 | correctness, clarity | Loop or hash computes `int` arithmetic that overflows (e.g. `int sum` accumulating large values, or `a*b` exceeding INT_MAX). Flaw: signed overflow is UB; use unsigned/`int64_t` and document intent. |

- [ ] **Step 1: Author all 16 snippet directories** per the recipe + table above (each = `code.cpp` + `BUILD.bazel` + `answer.md`). For snippets that use `std::thread` (08, 10, 11) pass `-pthread` to BOTH compile and link so gcc enables threading in cflags as well as ldflags:

```python
load("//tools:snippet.bzl", "cc_snippet")

cc_snippet(
    name = "0001-false-sharing",
    copts = ["-pthread"],
    linkopts = ["-pthread"],
)
```

- [ ] **Step 2: Build everything**

Run: `bazel build //...`
Expected: `Build completed successfully`, 17 targets built. Fix any compile errors (snippets must compile — the flaws are not build errors).

- [ ] **Step 3: Spot-run three snippets across tiers**

Run each and confirm it runs (output may vary):
```bash
bazel run //cpp/snippets/06-modern-cpp-idioms/0001-pessimizing-move:0001-pessimizing-move
bazel run //cpp/snippets/09-cpu-and-codegen/0001-unpredictable-branch:0001-unpredictable-branch
bazel run //cpp/snippets/15-trading-components/0001-double-price-bestbid:0001-double-price-bestbid
```
Expected: each compiles and runs. Note: UB/crash snippets (e.g. 04 double-free,
01 dangling reference) may exit non-zero or abort at runtime — that is acceptable
and is itself the lesson. The pass criterion for the build is that all 17 targets
**compile and link** (`bazel build //...` is green); runtime non-zero exit codes
do not fail this task.

- [ ] **Step 4: Commit** (split into 2 commits to respect the 400-line limit — tiers 2–4 then tiers 5–6)

```bash
git add cpp/snippets/0[2-9]-* cpp/snippets/1[01]-*
git commit -m "feat(snippets): add tier 2-4 topic snippets (02-11)"
git add cpp/snippets/1[2-7]-*
git commit -m "feat(snippets): add tier 5-6 topic snippets (12-17)"
```

---

### Task 4: Snippet index + curriculum README

**Files:**
- Create: `cpp/snippets/index.md`
- Create: `cpp/README.md`

- [ ] **Step 1: Write `cpp/snippets/index.md`** — one row per snippet, the selection source for the commands:

```markdown
# Snippet Index

Hand-maintained catalog — the selection source for /cpp-assess and /cpp-quiz.
Update this table whenever a snippet is added or removed. Columns:
`id | category | difficulty | lenses-tested | title`

| id | category | difficulty | lenses-tested | title |
|---|---|---|---|---|
| 01/0001 | 01-syntax | 2 | correctness, error-and-side-effects | dangling-reference-return |
| 02/0001 | 02-data-structures | 3 | correctness, error-and-side-effects | iterator-invalidation |
| 03/0001 | 03-design-patterns | 3 | performance, clarity | virtual-on-hot-path |
| 04/0001 | 04-advanced-cpp | 3 | correctness, error-and-side-effects | rule-of-three-double-free |
| 05/0001 | 05-templates-metaprogramming | 2 | performance, clarity | template-by-value-copy |
| 06/0001 | 06-modern-cpp-idioms | 2 | performance, clarity | pessimizing-move |
| 07/0001 | 07-memory-management | 3 | performance, error-and-side-effects | heap-alloc-in-loop |
| 08/0001 | 08-cache-and-data-layout | 4 | performance, correctness | false-sharing |
| 09/0001 | 09-cpu-and-codegen | 3 | performance, clarity | unpredictable-branch |
| 10/0001 | 10-atomics-memory-model | 4 | correctness, performance | relaxed-publish |
| 11/0001 | 11-lock-free | 4 | correctness, performance | spsc-nonatomic-index |
| 12/0001 | 12-networking-kernel-bypass | 3 | correctness, error-and-side-effects | partial-recv |
| 13/0001 | 13-wire-protocols-parsing | 4 | correctness, error-and-side-effects | reinterpret-header |
| 14/0001 | 14-time-and-measurement | 2 | correctness, clarity | wrong-clock |
| 15/0001 | 15-trading-components | 3 | correctness, performance | double-price-bestbid |
| 16/0001 | 16-error-and-side-effects | 3 | error-and-side-effects, performance | exception-control-flow |
| 17/0001 | 17-undefined-behavior | 3 | correctness, clarity | signed-overflow |
```

- [ ] **Step 2: Write `cpp/README.md`** — the 6-tier / 17-category map (copy the curriculum table from the design spec, plus a one-line "how to read this folder" intro pointing at `index.md` and the slash commands).

- [ ] **Step 3: Commit**

```bash
git add cpp/snippets/index.md cpp/README.md
git commit -m "docs(cpp): add snippet index and curriculum README"
```

---

### Task 5: Progress scaffolding

**Files:**
- Create: `progress/profile.md`
- Create: `progress/assessment/.gitkeep`
- Create: `progress/sessions/.gitkeep`

- [ ] **Step 1: Write `progress/profile.md`** (empty starting matrix; dates blank until first assessment)

```markdown
# Progress Profile

- baseline_done: false
- last_quiz: null
- next_due: null      # set to last_quiz + 7 days after each session
- quiz_count: 0       # number of weekly quizzes completed (for trend)

## Skill matrix (category × lens, 1–5; blank = not yet assessed)

| category | correctness | clarity | performance | error-and-side-effects |
|---|---|---|---|---|
| 01-syntax |  |  |  |  |
| 02-data-structures |  |  |  |  |
| 03-design-patterns |  |  |  |  |
| 04-advanced-cpp |  |  |  |  |
| 05-templates-metaprogramming |  |  |  |  |
| 06-modern-cpp-idioms |  |  |  |  |
| 07-memory-management |  |  |  |  |
| 08-cache-and-data-layout |  |  |  |  |
| 09-cpu-and-codegen |  |  |  |  |
| 10-atomics-memory-model |  |  |  |  |
| 11-lock-free |  |  |  |  |
| 12-networking-kernel-bypass |  |  |  |  |
| 13-wire-protocols-parsing |  |  |  |  |
| 14-time-and-measurement |  |  |  |  |
| 15-trading-components |  |  |  |  |
| 16-error-and-side-effects |  |  |  |  |
| 17-undefined-behavior |  |  |  |  |

## Ranked weaknesses
_(populated after the baseline assessment: lowest cells first)_
```

- [ ] **Step 2: Create the two empty dirs with `.gitkeep`** so they are tracked.

- [ ] **Step 3: Commit**

```bash
git add progress/
git commit -m "feat(progress): add profile template and session/assessment dirs"
```

---

### Task 6: Slash commands (the UX)

**Files:**
- Create: `.claude/commands/cpp-assess.md`
- Create: `.claude/commands/cpp-quiz.md`
- Create: `.claude/commands/cpp-progress.md`

- [ ] **Step 1: Write `.claude/commands/cpp-assess.md`**

```markdown
---
description: One-time baseline assessment across all tiers; seeds the skill matrix.
---

You are running the **baseline assessment** for the C++ code-reading trainer.

Rules:
- NEVER read `answer.md` aloud or show it to the user before they have answered.
- Grade strictly per the rubric: 1 missed · 2 partial · 3 solid · 4 thorough · 5 expert.

Steps:
1. Read `progress/profile.md`. If `baseline_done` is already `true`, warn the user
   that re-running will overwrite their baseline and reset the matrix, and ask them
   to confirm before continuing. If they decline, stop.
2. Read `cpp/snippets/index.md`. Select ~6 snippets spread across the 6 tiers and a
   range of difficulties (do not do all 17 — keep the baseline ~20–30 min).
3. For each selected snippet, in order:
   a. Show the user the contents of that snippet's `code.cpp` (only the code).
   b. Ask them to analyze it across the four lenses: correctness, clarity,
      performance, error & side-effects. Wait for their answer.
   c. Read the snippet's `answer.md`. Score each lens 1–5. Give concise feedback:
      what they caught, what they missed, and the key takeaway.
4. Aggregate scores into a category × lens table.
5. Write `progress/assessment/baseline.md` (the full transcript of scores + notes).
6. Update `progress/profile.md`: fill the matrix cells you assessed, set
   `baseline_done: true`, `last_quiz` = today (use the current date from context),
   `next_due` = today + 7 days, `quiz_count` stays 0, and populate "Ranked
   weaknesses" (lowest cells first).
7. Summarize: strongest areas, weakest areas, and what the first weekly quiz will target.
```

- [ ] **Step 2: Write `.claude/commands/cpp-quiz.md`**

```markdown
---
description: Weekly adaptive quiz targeting the user's weakest areas.
---

You are running a **weekly quiz** for the C++ code-reading trainer.

Rules:
- NEVER show `answer.md` before the user has answered.
- Rubric: 1 missed · 2 partial · 3 solid · 4 thorough · 5 expert.

Steps:
1. Read `progress/profile.md`. If `baseline_done` is false, tell the user to run
   `/cpp-assess` first and stop. Otherwise note whether today (current date from
   context) is on/after `next_due` ("quiz is due/overdue") or early.
2. From the "Ranked weaknesses" and the matrix, pick the 3–4 weakest
   category × lens combinations. Use `cpp/snippets/index.md` to choose snippets
   whose `lenses-tested` overlap those weak lenses/categories.
3. For each snippet: show `code.cpp`, ask for analysis across the 4 lenses, then
   read `answer.md`, score each lens 1–5, and give concise feedback.
4. Update each assessed matrix cell with an **exponential moving average** so
   recent performance is weighted (this tracks progress, not lifetime average):
   `new = round(0.4 * score + 0.6 * old)`. If the cell was blank, use `score`
   directly. (α=0.4 is intentional: improvement shows within a couple of sessions
   without one bad answer erasing all history.)
5. Set `last_quiz` = today, `next_due` = today + 7 days, increment `quiz_count`
   by 1, and re-rank weaknesses.
6. Append a log to `progress/sessions/<YYYY-MM-DD>-quiz.md` (snippets seen,
   per-lens scores, notes).
7. Summarize progress vs last time and what improved / still needs work.
```

- [ ] **Step 3: Write `.claude/commands/cpp-progress.md`**

```markdown
---
description: Report the skill matrix, weaknesses, trend, and next-due date. No quiz.
---

You are reporting **progress** for the C++ code-reading trainer. Do not quiz.

Steps:
1. Read `progress/profile.md`. If it does not exist or `baseline_done` is false,
   tell the user to run `/cpp-assess` first and stop.
2. Print the category × lens matrix.
3. Print the ranked weaknesses (lowest cells first).
4. Show the trend: report `quiz_count` from `profile.md`, and (if any) the dates
   of the first and most recent files in `progress/sessions/`.
5. State `last_quiz` and `next_due`, and whether a quiz is currently due/overdue
   relative to today's date (from context).
6. Recommend what to focus on next.
```

- [ ] **Step 4: Commit**

```bash
git add .claude/commands/
git commit -m "feat(commands): add cpp-assess, cpp-quiz, cpp-progress slash commands"
```

---

### Task 7: Root README + language placeholders

**Files:**
- Modify: `README.md`
- Create: `java/README.md`, `java/.gitkeep`
- Create: `python/README.md`, `python/.gitkeep`

- [ ] **Step 1: Rewrite `README.md`** with: one-paragraph purpose, the three commands and when to use each, the build commands (`bazel build //...`, `bazel run //cpp/snippets/<cat>/<id>:<id>`), and a pointer to the design spec. Keep it concise per global docs rules.

- [ ] **Step 2: Add `java/README.md` and `python/README.md`** each containing a single line: `Placeholder — curriculum for this language is not built yet. See ../cpp/.` Add `.gitkeep` in each (or rely on the README to track the dir).

- [ ] **Step 3: Commit**

```bash
git add README.md java/ python/
git commit -m "docs: project README usage and language placeholders"
```

---

### Task 8: End-to-end smoke test of the UX

- [ ] **Step 1: Full build is green**

Run: `bazel build //...`
Expected: `Build completed successfully`, 17 targets.

- [ ] **Step 2: Dry-run the assessment loop manually (no command infra needed)**

In this session, simulate `/cpp-assess` for ONE snippet to confirm the loop reads cleanly: pick `06-modern-cpp-idioms/0001-pessimizing-move`, display its `code.cpp`, confirm `answer.md` is NOT shown first, and confirm the grading rubric + profile-update steps make sense end-to-end. (No file writes in the dry run.)

- [ ] **Step 3: Confirm answer-hiding invariant**

Verify no command file instructs revealing `answer.md` before the user answers (grep the three command files for `answer.md` and read the surrounding lines).

Run: `grep -n "answer.md" .claude/commands/*.md`
Expected: every mention is preceded by a "never show before answering" guard or occurs in a post-answer grading step.

- [ ] **Step 4: Final review + report**

Confirm: 17 snippets build & run, index has 17 rows, profile matrix has 17 category rows, three commands exist. Report the snippet count and any snippet whose flaw could not be made to compile (should be none).

---

## Self-Review (completed by plan author)

**Spec coverage:**
- Quiz engine = 3 slash commands → Task 6. ✓
- Curated snippets, 17 categories → Tasks 2–3. ✓
- Snippet+hidden-answer format + must-compile + no-format → Tasks 2–3 (recipe) + enforced by `.claude/rules/snippet-authoring.md`. ✓
- index.md → Task 4. ✓
- progress profile (category × lens, dates, weaknesses) + sessions + baseline → Task 5 (scaffold) + Task 6 (populated by commands). ✓
- Grading rubric → embedded in command files (Task 6). ✓
- Cadence (manual, next_due tracking) → cpp-quiz/cpp-progress (Task 6). ✓
- Minimal Bazel build + cc_snippet + _noncompiling exclusion → Task 1 (no _noncompiling needed in this slice; all snippets compile). ✓
- Layout-for-all, content-for-cpp → java/python placeholders Task 7. ✓
- Deferred (out of slice, documented): per-category READMEs, >1 snippet per category, additional `0002+` snippets.

**Placeholder scan:** No "TBD"/"handle edge cases" steps. Snippet bodies for Task 3 are specified by an explicit per-snippet table (concept + flaw + difficulty + lenses), not left vague. The `.bazelversion` and `rules_cc` version are real values with an explicit "verify against registry" instruction.

**Type/name consistency:** `cc_snippet(name=...)` signature defined in Task 1 is used identically in Tasks 2–3. Snippet target label pattern `//cpp/snippets/<cat>/<id>:<id>` is consistent across run commands. Matrix columns (correctness/clarity/performance/error-and-side-effects) match between profile.md (Task 5), the command grading steps (Task 6), and answer.md front matter (Tasks 2–3).
```
