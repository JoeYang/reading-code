# 4-Bucket Progression — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Restructure the trainer into a concept-first, 4-bucket progression (a-basics → b-advanced → c-smells → d-bugs) with per-concept Axiom+Mermaid `concept.html` reading pages and a `/cpp-learn` guided walkthrough, migrating the existing 17 snippets into their `d-bugs/` view and fully fleshing one reference concept to validate the loop.

**Architecture:** Each concept is a folder `cpp/snippets/<NN-topic>/<NNNN-slug>/` containing a self-contained `concept.html` plus four bucket subfolders, each a runnable `cc_snippet`. The existing 17 bug snippets move into `<concept>/d-bugs/` (mechanical git moves; BUILD content unchanged). Learning is Claude-in-the-loop via markdown slash commands; the quiz becomes the per-concept capstone. Bulk a/b/c content is authored in later plans.

**Tech Stack:** Bazel (bzlmod, rules_cc 0.2.19, C++20), Markdown slash commands, self-contained HTML (Axiom design via the `axiom-style` skill + vendored Mermaid.js), Markdown progress logs.

---

## Notes on this plan's style

- This is a **structure + content** change, not a typical TDD code project. "The test" for the Bazel parts is `bazel build //...` staying green at the new target labels; for snippets it is "compiles & runs"; for slash commands and `concept.html` it is a described manual verification.
- Migration (Task 1) is its own commit per the repo's commit rules (migrations are isolated).
- The reference concept (Tasks 6–10) is `02-data-structures/0001-iterator-invalidation` — its theme is "`std::vector` storage growth & reference/iterator validity." The existing d-bug becomes its `d-bugs/` view (from Task 1); Tasks 6–9 add `concept.html` + `a/b/c`.

---

## File structure (end state for this plan)

```
cpp/snippets/
├── index.md                                  # +concept,+bucket columns; new paths
├── <NN-topic>/<NNNN-slug>/d-bugs/{code.cpp,answer.md,BUILD.bazel}   # 17 migrated
└── 02-data-structures/0001-iterator-invalidation/
    ├── concept.html                          # NEW (Axiom + Mermaid)
    ├── a-basics/{code.cpp,notes.md,BUILD.bazel}      # NEW
    ├── b-advanced/{code.cpp,notes.md,BUILD.bazel}    # NEW
    ├── c-smells/{code.cpp,notes.md,BUILD.bazel}      # NEW
    └── d-bugs/{code.cpp,answer.md,BUILD.bazel}        # migrated in Task 1
.claude/commands/
├── cpp-learn.md        # NEW
├── cpp-quiz.md         # revised (source d-bugs)
├── cpp-assess.md       # revised (source d-bugs)
└── cpp-progress.md     # revised (matrix + progression)
progress/profile.md     # + progression tracker section
README.md, CLAUDE.md    # reframed wording
```

---

### Task 1: Migrate the 17 snippets into `<concept>/d-bugs/`

**Files:** move every `cpp/snippets/<NN-topic>/<NNNN-slug>/{code.cpp,answer.md,BUILD.bazel}` into a new `d-bugs/` subfolder of the same concept dir. Modify `cpp/snippets/index.md`.

- [ ] **Step 1: Confirm starting state**

Run: `bazel query 'kind("cc_binary", //...)' | wc -l`
Expected: `17`.

- [ ] **Step 2: Move each snippet's three files into a `d-bugs/` subfolder**

For every concept dir under `cpp/snippets/<NN-topic>/<NNNN-slug>/` that directly contains `code.cpp`, run (example for one; do all 17):

```bash
cd /home/joeyang/research/reading-code
for d in cpp/snippets/[0-9]*/0001-*/; do
  [ -f "$d/code.cpp" ] || continue   # guard: only concept dirs that still hold a snippet
  mkdir -p "$d/d-bugs"
  git mv "$d/code.cpp"     "$d/d-bugs/code.cpp"
  git mv "$d/answer.md"    "$d/d-bugs/answer.md"
  git mv "$d/BUILD.bazel"  "$d/d-bugs/BUILD.bazel"
done
```

The `[ -f "$d/code.cpp" ] || continue` guard makes the loop idempotent and safe to re-run: once a snippet has moved into `d-bugs/`, its concept dir no longer contains `code.cpp` directly, so the loop skips it (and never descends into later-added `a-basics/` etc.).

Note: `BUILD.bazel` content is unchanged — `load("//tools:snippet.bzl", ...)` is an absolute label, and `srcs` defaults to `code.cpp` which now sits next to the BUILD file inside `d-bugs/`. The Bazel package simply moves down one level.

- [ ] **Step 3: Verify the build at the new labels**

Run: `bazel build //...`
Expected: `Build completed successfully`, 17 targets. New labels look like
`//cpp/snippets/02-data-structures/0001-iterator-invalidation/d-bugs:0001-iterator-invalidation`.

Run: `bazel query 'kind("cc_binary", //...)' | grep -c '/d-bugs:'`
Expected: `17`.

- [ ] **Step 4: Update `cpp/snippets/index.md`** — add `concept` and `bucket` columns and fix the paths. Replace the table with:

```markdown
# Snippet Index

Hand-maintained catalog — the selection source for /cpp-learn, /cpp-assess and
/cpp-quiz. Update this table whenever a snippet is added or removed. Columns:
`topic | concept | bucket | difficulty | lenses-tested | title`

| topic | concept | bucket | difficulty | lenses-tested | title |
|---|---|---|---|---|---|
| 01-syntax | 0001-dangling-reference-return | d-bugs | 2 | correctness, error-and-side-effects | dangling-reference-return |
| 02-data-structures | 0001-iterator-invalidation | d-bugs | 3 | correctness, error-and-side-effects | iterator-invalidation |
| 03-design-patterns | 0001-virtual-on-hot-path | d-bugs | 3 | performance, clarity | virtual-on-hot-path |
| 04-advanced-cpp | 0001-rule-of-three-double-free | d-bugs | 3 | correctness, error-and-side-effects | rule-of-three-double-free |
| 05-templates-metaprogramming | 0001-template-by-value-copy | d-bugs | 2 | performance, clarity | template-by-value-copy |
| 06-modern-cpp-idioms | 0001-pessimizing-move | d-bugs | 2 | performance, clarity | pessimizing-move |
| 07-memory-management | 0001-heap-alloc-in-loop | d-bugs | 3 | performance, error-and-side-effects | heap-alloc-in-loop |
| 08-cache-and-data-layout | 0001-false-sharing | d-bugs | 4 | performance, correctness | false-sharing |
| 09-cpu-and-codegen | 0001-unpredictable-branch | d-bugs | 3 | performance, clarity | unpredictable-branch |
| 10-atomics-memory-model | 0001-relaxed-publish | d-bugs | 4 | correctness, performance | relaxed-publish |
| 11-lock-free | 0001-spsc-nonatomic-index | d-bugs | 4 | correctness, performance | spsc-nonatomic-index |
| 12-networking-kernel-bypass | 0001-partial-recv | d-bugs | 3 | correctness, error-and-side-effects | partial-recv |
| 13-wire-protocols-parsing | 0001-reinterpret-header | d-bugs | 4 | correctness, error-and-side-effects | reinterpret-header |
| 14-time-and-measurement | 0001-wrong-clock | d-bugs | 2 | correctness, clarity | wrong-clock |
| 15-trading-components | 0001-double-price-bestbid | d-bugs | 3 | correctness, performance | double-price-bestbid |
| 16-error-and-side-effects | 0001-exception-control-flow | d-bugs | 3 | error-and-side-effects, performance | exception-control-flow |
| 17-undefined-behavior | 0001-signed-overflow | d-bugs | 3 | correctness, clarity | signed-overflow |
```

- [ ] **Step 5: Commit the migration**

```bash
git add cpp/snippets/
git commit -m "refactor(snippets): migrate 17 snippets into <concept>/d-bugs/

Concept-first 4-bucket layout. BUILD content unchanged; targets now live
at //cpp/snippets/<topic>/<concept>/d-bugs:<name>. index.md gains concept
and bucket columns.

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

### Task 2: Add the `/cpp-learn` guided-walkthrough command

**Files:** Create `.claude/commands/cpp-learn.md`.

- [ ] **Step 1: Write `.claude/commands/cpp-learn.md`**

```markdown
---
description: Guided read-and-run walkthrough of a topic's concepts (basics → advanced → smells), with an optional capstone quiz.
argument-hint: <NN-topic or topic name>
---

You are running a **guided learning walkthrough** for the C++ code-reading trainer.

Goal: help the learner UNDERSTAND a concept by reading and running code, before
any quiz. This is teaching, not testing — explain freely and answer questions.

Input: `$ARGUMENTS` names a topic (e.g. `02-data-structures` or "data structures").
If empty, read `progress/profile.md` and suggest a topic (prefer one with unread
buckets or weak quiz scores), then ask which to do.

Steps:
1. Read `cpp/snippets/index.md`. Resolve the topic and list its concepts
   (`<NNNN-slug>`). If several, ask which concept; else use the only one.
2. Point the learner to the concept's reading page:
   "Open `cpp/snippets/<topic>/<concept>/concept.html` in your browser for the
   illustrated explanation." Briefly summarize what it covers. Wait for them to
   read; answer any questions.
3. Walk the buckets in order **a-basics → b-advanced → c-smells** (skip any that
   do not exist yet). For each present bucket:
   a. Show the contents of `<bucket>/code.cpp`.
   b. Read `<bucket>/notes.md` and explain what the code does, the key concept,
      and what to watch for. (notes.md is teaching material — you MAY show it.)
   c. Offer to run it: `bazel run //cpp/snippets/<topic>/<concept>/<bucket>:<name>`
      — run it (or have the learner run it), then explain the observed output.
   d. Pause for questions before moving on.
4. After a/b/c, OFFER the capstone quiz: "Want to test yourself on the d-bugs
   snippet for this concept?" If yes, run the quiz flow for `<concept>/d-bugs`:
   show its `code.cpp`, ask for analysis across the four lenses (correctness,
   clarity, performance, error & side-effects), then read `d-bugs/answer.md`,
   score each lens 1–5 (1 missed · 2 partial · 3 solid · 4 thorough · 5 expert),
   and give feedback. NEVER show `d-bugs/answer.md` before they answer.
5. Update the **progression tracker** in `progress/profile.md`: mark which
   buckets of this concept were studied today (date). If the quiz was taken,
   also update the category × lens matrix with those scores (exponential moving
   average: `new = round(0.4*score + 0.6*old)`; blank cell → use score).
6. Summarize what was covered and suggest the next concept or `/cpp-quiz`.
```

- [ ] **Step 2: Verify front matter + answer-hiding guard**

Run: `grep -n "answer.md\|description:" .claude/commands/cpp-learn.md`
Expected: a `description:` front-matter line, and every `answer.md` mention is a "never show before they answer" guard or a post-answer grading step.

- [ ] **Step 3: Commit**

```bash
git add .claude/commands/cpp-learn.md
git commit -m "feat(commands): add /cpp-learn guided walkthrough

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

### Task 3: Revise quiz/assess/progress commands to source `d-bugs/`

**Files:** Modify `.claude/commands/cpp-quiz.md`, `.claude/commands/cpp-assess.md`, `.claude/commands/cpp-progress.md`.

- [ ] **Step 1: In `cpp-assess.md`**, change the snippet-selection step so it selects `d-bugs` snippets. Replace the line that reads `cpp/snippets/index.md` selection instruction with:

```
2. Read `cpp/snippets/index.md`. Select ~6 snippets with `bucket = d-bugs`,
   spread across the 6 tiers and a range of difficulties (do not do all 17 —
   keep the baseline ~20–30 min). Show each snippet from its
   `<topic>/<concept>/d-bugs/code.cpp` path.
```

- [ ] **Step 2: In `cpp-quiz.md`**, change step 2 to select from `d-bugs`:

```
2. From the "Ranked weaknesses" and the matrix, pick the 3–4 weakest
   category × lens combinations. Use `cpp/snippets/index.md` to choose
   `bucket = d-bugs` snippets whose `lenses-tested` overlap those weak
   lenses/categories, reading each from `<topic>/<concept>/d-bugs/code.cpp`.
```

Also append to its rules block:
```
- If the learner has not studied a concept yet (see the progression tracker in
  profile.md), suggest `/cpp-learn <topic>` first, but do not force it.
```

Note: the spec mentions `/cpp-quiz` may *optionally* also sample `c-smells`. That
is deferred — for this plan the quiz sources `d-bugs` only (there is no `c-smells`
content yet except the reference concept). Sampling `c-smells` becomes worthwhile
once `c-smells` exists broadly, in a later plan.

- [ ] **Step 3: In `cpp-progress.md`**, add a step after the matrix to report progression. Insert after the "Print the ranked weaknesses" step:

```
4. Print the **progression tracker**: for each topic, which concepts and which
   a/b/c buckets have been studied (from the progression section of profile.md),
   and how many concepts remain unread.
```
(Renumber the subsequent steps.)

- [ ] **Step 4: Verify answer-hiding still holds**

Run: `grep -n "answer.md" .claude/commands/*.md`
Expected: every mention is a guard or a post-answer grading step; none reveal it early.

- [ ] **Step 5: Commit**

```bash
git add .claude/commands/cpp-quiz.md .claude/commands/cpp-assess.md .claude/commands/cpp-progress.md
git commit -m "feat(commands): source quizzes from d-bugs and report progression

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

### Task 4: Add the progression tracker to `progress/profile.md`

**Files:** Modify `progress/profile.md`.

- [ ] **Step 1: Append a progression section** to `progress/profile.md` (after the Ranked weaknesses section):

```markdown

## Learning progression (buckets studied per concept)

Marked by /cpp-learn. Legend: ✓ studied (date) · blank = not yet.

| topic | concept | a-basics | b-advanced | c-smells | d-bugs (quizzed) |
|---|---|---|---|---|---|
| 02-data-structures | 0001-iterator-invalidation |  |  |  |  |
```

(Only the reference concept is listed now; /cpp-learn appends rows as concepts are studied.)

- [ ] **Step 2: Commit**

```bash
git add progress/profile.md
git commit -m "feat(progress): add learning-progression tracker

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

### Task 5: Reframe README and CLAUDE.md wording

**Files:** Modify `README.md`, `CLAUDE.md`.

- [ ] **Step 1: In `README.md`**, change the purpose paragraph and command table to lead with the learning path. Replace the "How it works" table so `/cpp-learn` is first:

```markdown
| Command | Purpose |
|---|---|
| `/cpp-learn <topic>` | Guided read-and-run walkthrough: concept page → basics → advanced → smells, then an optional quiz |
| `/cpp-assess` | One-time baseline across tiers (samples the d-bugs bank) |
| `/cpp-quiz` | Capstone quiz targeting weak areas (samples d-bugs) |
| `/cpp-progress` | Skill matrix, weaknesses, and learning progression |
```

And update the purpose sentence to: "An interactive, Claude-in-the-loop path for learning to **read** low-latency / HFT C++ trading code — read an illustrated concept page, then read and run progressively trickier code (basics → advanced → smells), with a bug-finding quiz as the capstone."

Update the Layout block to show the concept-first 4-bucket tree (concept.html + a/b/c/d).

- [ ] **Step 2: In `CLAUDE.md`**, update the "Interaction model" table to add `/cpp-learn` (first row) and note the 4-bucket structure; update the Architecture bullet for snippets to: "`cpp/snippets/<topic>/<concept>/{a-basics,b-advanced,c-smells,d-bugs}/` — each concept has a `concept.html` (Axiom+Mermaid) plus four buckets; `a/b/c` carry visible `notes.md`, `d-bugs` carries hidden `answer.md`."

- [ ] **Step 3: Add the `notes.md` convention to `.claude/rules/snippet-authoring.md`** — append a short section so future authors know the new file type:

```markdown

## notes.md (a/b/c buckets)
`a-basics`, `b-advanced`, and `c-smells` snippets carry a `notes.md` instead of
an `answer.md`. Unlike `answer.md`, `notes.md` is **teaching material and is
shown to the learner** during `/cpp-learn`. It states: what the code does, the
key concept(s), what to observe when run, and (for `c-smells`) the smell + the
better way. Only `d-bugs` keeps a hidden `answer.md`.
```

- [ ] **Step 4: Verify docs reframed / no stale claims**

Run: `grep -n "cpp-learn" README.md CLAUDE.md`
Expected: both mention `/cpp-learn`.

Run: `grep -n "notes.md" .claude/rules/snippet-authoring.md`
Expected: the new notes.md section is present.

- [ ] **Step 5: Commit**

```bash
git add README.md CLAUDE.md .claude/rules/snippet-authoring.md
git commit -m "docs: reframe to interactive read-run-then-quiz learning path

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

### Task 6: Reference concept — `concept.html` (Axiom + Mermaid)

**Files:** Create `cpp/snippets/vendor/mermaid.min.js` (vendored once, shared) and `cpp/snippets/02-data-structures/0001-iterator-invalidation/concept.html`.

Note: neither file is a Bazel source — the concept dir has no `BUILD.bazel` (only its `d-bugs/` subdir does), so `concept.html` and the vendored JS are plain data files opened in a browser. They will not appear in `bazel build //...`; that is expected.

- [ ] **Step 1: Invoke the `axiom-style` skill** to author the page in the Axiom design language. The page is a single HTML reading page (one concept) explaining "`std::vector` storage growth & reference/iterator validity," rendered offline.

- [ ] **Step 2: Author `concept.html`** with these sections (Axiom styling: warm paper, indigo accent, serif display + sans body, hairline borders, no gradients, no emoji):
  1. Title + one-paragraph intro: what a `std::vector` is (contiguous, owns a heap buffer with size ≤ capacity).
  2. "How growth works" — geometric growth (2× on libstdc++); reallocation only when `size == capacity`.
  3. A **Mermaid diagram** showing reallocation: old buffer freed, new buffer allocated, a cached reference left dangling at the old address. Use a `flowchart` or `graph`.
  4. "Validity rules" — which operations invalidate references/pointers/iterators (push_back, insert, resize, reserve), and that values/indices survive.
  5. "Reading checklist" — questions to ask when reading vector code.

- [ ] **Step 3: Vendor Mermaid once for offline use** — download the Mermaid minified bundle to a single shared location so concept pages stay small (the bundle is committed once, not inlined per page):

```bash
cd /home/joeyang/research/reading-code
mkdir -p cpp/snippets/vendor
# fetch a pinned Mermaid version (example v11); if offline already vendored, skip.
curl -fsSL https://cdn.jsdelivr.net/npm/mermaid@11/dist/mermaid.min.js \
  -o cpp/snippets/vendor/mermaid.min.js
test -s cpp/snippets/vendor/mermaid.min.js && echo "vendored mermaid OK"
```
In `concept.html`, reference it by **relative path** (no network at view time):
`<script src="../../vendor/mermaid.min.js"></script>` then
`mermaid.initialize({ startOnLoad: true, theme: "neutral" });` and put diagrams in
`<pre class="mermaid">…</pre>` blocks. (The curl is the only network use, at
*authoring* time; the rendered page loads Mermaid from the local relative path.)

- [ ] **Step 4: Verify it renders offline with no network dependency**

Run: `grep -n 'mermaid' cpp/snippets/02-data-structures/0001-iterator-invalidation/concept.html`
Expected: a `<script src="../../vendor/mermaid.min.js">` reference and at least one `class="mermaid"` block.

Run (must produce NO output — catches CDNs and protocol-relative URLs):
```bash
grep -nE 'src="https?:|src="//|cdn|unpkg|jsdelivr|cloudflare|googleapis' \
  cpp/snippets/02-data-structures/0001-iterator-invalidation/concept.html
```
Expected: no matches (the page pulls nothing from the network at view time).

Manually confirm: open the file in a browser with networking disabled — the
Mermaid diagram renders and Axiom styling (warm paper, indigo accent, serif
display) is applied.

- [ ] **Step 5: Commit**

```bash
git add cpp/snippets/vendor/mermaid.min.js cpp/snippets/02-data-structures/0001-iterator-invalidation/concept.html
git commit -m "docs(concept): add Axiom+Mermaid concept page for vector references

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

### Task 7: Reference concept — `a-basics`

**Files:** Create `cpp/snippets/02-data-structures/0001-iterator-invalidation/a-basics/{code.cpp,notes.md,BUILD.bazel}`.

- [ ] **Step 1: Write `a-basics/code.cpp`** (clean, correct, idiomatic basics — no flaw):

```cpp
#include <iostream>
#include <vector>

// Basics: create a vector, add elements, read size and elements.
int main() {
    std::vector<int> v;          // empty: size 0, owns no elements yet
    v.push_back(10);             // append
    v.push_back(20);
    v.push_back(30);

    std::cout << "size = " << v.size() << '\n';   // 3
    std::cout << "v[0] = " << v[0] << '\n';       // 10 (index access)
    std::cout << "front/back = " << v.front() << '/' << v.back() << '\n';

    long sum = 0;
    for (int x : v) sum += x;    // range-based for
    std::cout << "sum = " << sum << '\n';         // 60
    return 0;
}
```

- [ ] **Step 2: Write `a-basics/BUILD.bazel`**

```python
load("//tools:snippet.bzl", "cc_snippet")

cc_snippet(name = "a-basics")
```

- [ ] **Step 3: Write `a-basics/notes.md`** (visible teaching script):

```markdown
# a-basics: using std::vector
- concept: 02-data-structures / iterator-invalidation
- bucket: a-basics
- learning-objective: read basic std::vector usage — construction, push_back, size, element access, range-for.

## What the code does
Creates an empty `std::vector<int>`, appends 10/20/30, then reads `size()`,
indexed elements, `front()`/`back()`, and sums via a range-based for loop.

## Key points to observe when you run it
- `size()` reports the number of elements (3), independent of capacity.
- `v[i]`, `front()`, `back()` read elements; all are O(1).
- Range-based `for (int x : v)` iterates by value here (a copy of each int).

## Try
- `bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/a-basics:a-basics`
- Expected: size = 3, v[0] = 10, front/back = 10/30, sum = 60.
```

- [ ] **Step 4: Build & run**

Run: `bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/a-basics:a-basics`
Expected: prints `size = 3`, `v[0] = 10`, `front/back = 10/30`, `sum = 60`.

- [ ] **Step 5: Commit**

```bash
git add cpp/snippets/02-data-structures/0001-iterator-invalidation/a-basics/
git commit -m "feat(concept): add a-basics for vector references concept

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

### Task 8: Reference concept — `b-advanced`

**Files:** Create `cpp/snippets/02-data-structures/0001-iterator-invalidation/b-advanced/{code.cpp,notes.md,BUILD.bazel}`.

- [ ] **Step 1: Write `b-advanced/code.cpp`** (idioms: capacity/size, reserve, emplace_back, iterators):

```cpp
#include <iostream>
#include <vector>

struct Point { int x, y; };

// Advanced: capacity vs size, reserve to avoid reallocation, emplace_back,
// iterator-based traversal.
int main() {
    std::vector<Point> v;
    v.reserve(4);                       // pre-allocate capacity 4 up front
    std::cout << "cap after reserve = " << v.capacity() << '\n';

    v.emplace_back(1, 2);               // construct in place (no temporary)
    v.emplace_back(3, 4);

    // Iterator-based traversal (equivalent to range-for under the hood).
    for (auto it = v.begin(); it != v.end(); ++it)
        std::cout << "(" << it->x << "," << it->y << ") ";
    std::cout << '\n';

    std::cout << "size = " << v.size()
              << "  cap = " << v.capacity() << '\n';  // size 2, cap still >= 4
    return 0;
}
```

- [ ] **Step 2: Write `b-advanced/BUILD.bazel`**

```python
load("//tools:snippet.bzl", "cc_snippet")

cc_snippet(name = "b-advanced")
```

- [ ] **Step 3: Write `b-advanced/notes.md`**:

```markdown
# b-advanced: capacity, reserve, emplace, iterators
- concept: 02-data-structures / iterator-invalidation
- bucket: b-advanced
- learning-objective: distinguish size from capacity; use reserve to avoid reallocation; emplace_back to construct in place; iterator traversal.

## What the code does
Reserves capacity 4 before inserting, constructs Points in place with
`emplace_back`, traverses with explicit iterators, then prints size vs capacity.

## Key points to observe
- `reserve(n)` sets capacity up front so subsequent `push_back`/`emplace_back`
  up to n do NOT reallocate — important on hot paths and for reference validity.
- `capacity()` ≥ `size()`; capacity changes only on reallocation.
- `emplace_back(args...)` constructs the element in place from constructor args,
  avoiding a temporary + move that `push_back(Point{...})` would do.
- Iterators (`begin()`/`end()`) are the general traversal primitive; range-for
  is sugar over them.

## Try
- `bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/b-advanced:b-advanced`
- Expected: cap after reserve = 4, the two points, size = 2 with cap >= 4.
```

- [ ] **Step 4: Build & run**

Run: `bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/b-advanced:b-advanced`
Expected: `cap after reserve = 4`, `(1,2) (3,4)`, `size = 2  cap = 4` (capacity ≥ 4).

- [ ] **Step 5: Commit**

```bash
git add cpp/snippets/02-data-structures/0001-iterator-invalidation/b-advanced/
git commit -m "feat(concept): add b-advanced for vector references concept

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

### Task 9: Reference concept — `c-smells`

**Files:** Create `cpp/snippets/02-data-structures/0001-iterator-invalidation/c-smells/{code.cpp,notes.md,BUILD.bazel}`.

This bucket shows an anti-pattern that *runs correctly* but is poor practice — distinct from the `d-bugs` correctness bug. Here: repeatedly `push_back` in a known-size fill **without `reserve`**, causing avoidable reallocations (a performance smell), and growing via `push_back` in a loop where the size is known up front.

- [ ] **Step 1: Write `c-smells/code.cpp`**:

```cpp
#include <iostream>
#include <vector>

// SMELL: building a known-size vector with repeated push_back and no reserve,
// so the buffer reallocates several times as it grows.
std::vector<int> build_squares(int n) {
    std::vector<int> v;            // no reserve, capacity starts tiny
    for (int i = 0; i < n; ++i)
        v.push_back(i * i);        // reallocates at 1,2,4,8,16,... as it grows
    return v;
}

int main() {
    auto v = build_squares(1000);
    std::cout << "size = " << v.size()
              << "  last = " << v.back() << '\n';
    return 0;
}
```

- [ ] **Step 2: Write `c-smells/BUILD.bazel`**

```python
load("//tools:snippet.bzl", "cc_snippet")

cc_snippet(name = "c-smells")
```

- [ ] **Step 3: Write `c-smells/notes.md`** (the smell + the fix):

```markdown
# c-smells: known-size fill without reserve
- concept: 02-data-structures / iterator-invalidation
- bucket: c-smells
- learning-objective: recognize the anti-pattern of growing a known-size vector via push_back without reserve, and the reallocation cost it incurs.

## The smell
`build_squares` knows it will produce `n` elements, but starts with an empty
vector and `push_back`s n times with no `reserve`. As the vector grows it
reallocates geometrically (capacity 1→2→4→8→…), each reallocation allocating a
new buffer and copying all existing elements. The result is correct, but the
work is O(n) extra copies and several allocations that were avoidable.

## Why it matters
- On a hot path, repeated reallocation + copy is wasted latency and memory
  traffic, and it churns the allocator.
- Each reallocation also invalidates any outstanding references/iterators — the
  same hazard the d-bugs snippet exploits.

## The better way
```cpp
std::vector<int> v;
v.reserve(n);                 // one allocation up front
for (int i = 0; i < n; ++i)
    v.push_back(i * i);       // no further reallocation
```
Reserve when the final size is known (or approximable). For trivially-sized,
known data, constructing with a size and assigning is also fine.

## Try
- `bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/c-smells:c-smells`
- Expected: size = 1000, last = 998001. (Correct output — the smell is the
  avoidable reallocation cost, not a wrong result.)
```

- [ ] **Step 4: Build & run**

Run: `bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/c-smells:c-smells`
Expected: `size = 1000  last = 998001`.

- [ ] **Step 5: Commit**

```bash
git add cpp/snippets/02-data-structures/0001-iterator-invalidation/c-smells/
git commit -m "feat(concept): add c-smells for vector references concept

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

### Task 10: Index the reference concept's buckets + final smoke test

**Files:** Modify `cpp/snippets/index.md`.

- [ ] **Step 1: Add three rows** to `cpp/snippets/index.md` for the reference concept's new buckets (a/b/c), immediately after the `02-data-structures … d-bugs` row:

```markdown
| 02-data-structures | 0001-iterator-invalidation | a-basics | 1 | clarity | vector-basics |
| 02-data-structures | 0001-iterator-invalidation | b-advanced | 2 | performance, clarity | vector-reserve-emplace |
| 02-data-structures | 0001-iterator-invalidation | c-smells | 2 | performance | known-size-no-reserve |
```

- [ ] **Step 2: Full build green**

Run: `bazel build //...`
Expected: `Build completed successfully`.

Verify the target shape rather than a brittle total (robust to future additions):
```bash
bazel query 'kind("cc_binary", //...)' > /tmp/targets.txt
grep -c '/d-bugs:' /tmp/targets.txt          # expect 17
grep -cE '/a-basics:|/b-advanced:|/c-smells:' /tmp/targets.txt   # expect 3 (reference concept)
```
Expected: 17 d-bugs targets, 3 a/b/c targets for the reference concept.

- [ ] **Step 3: Smoke-test the reference concept end-to-end**

Run each and confirm it runs:
```bash
bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/a-basics:a-basics
bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/b-advanced:b-advanced
bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/c-smells:c-smells
bazel run //cpp/snippets/02-data-structures/0001-iterator-invalidation/d-bugs:0001-iterator-invalidation
```
Expected: a/b/c print their expected lines; d-bugs compiles and runs (its output is the planted UB).

- [ ] **Step 4: Confirm the concept folder is complete**

Run: `ls cpp/snippets/02-data-structures/0001-iterator-invalidation/`
Expected: `a-basics  b-advanced  c-smells  concept.html  d-bugs`.

- [ ] **Step 5: Answer-hiding invariant across commands**

Run: `grep -n "answer.md" .claude/commands/*.md`
Expected: every mention is a guard or post-answer grading step.

- [ ] **Step 6: Commit**

```bash
git add cpp/snippets/index.md
git commit -m "docs(index): list reference concept a/b/c buckets

Co-Authored-By: Claude Opus 4.8 (1M context) <noreply@anthropic.com>"
```

---

## Self-Review (completed by plan author)

**Spec coverage:**
- Concept-first 4-bucket structure → Task 1 (migration) + Tasks 6–9 (reference concept buckets). ✓
- `concept.html` Axiom + Mermaid, self-contained/offline → Task 6 (uses `axiom-style` skill; vendored Mermaid; offline verification). ✓
- Companion-file rule (a/b/c notes visible, d answer hidden) → Tasks 7–9 author notes.md; answer.md untouched + answer-hiding checks (Tasks 2,3,10). ✓
- `/cpp-learn` guided walkthrough → Task 2. ✓
- Quiz/assess/progress revised to source d-bugs + show progression → Task 3. ✓
- Progression tracker in profile.md → Task 4 (+ written by /cpp-learn per Task 2). ✓
- Index gains concept+bucket columns → Task 1 (columns) + Task 10 (a/b/c rows). ✓
- Doc reframe → Task 5. ✓
- Migrate-all-first sequence, build stays green → Task 1 then content. ✓
- Deferred (out of scope, per spec): concept.html + a/b/c for the other 16 concepts (later plans).

**Placeholder scan:** No TBD/"handle edge cases". All code steps show full code; notes.md and command bodies are given verbatim. `concept.html` is specified by required sections + offline/Mermaid verification rather than full HTML, because it is authored via the `axiom-style` skill (the skill supplies the markup/styling; the content sections and the self-contained/offline checks are concrete).

**Type/name consistency:** Bucket dir names (`a-basics`, `b-advanced`, `c-smells`, `d-bugs`) and `cc_snippet` target names match across Tasks 1–10. Hyphenated target names (`name = "a-basics"`) are valid Bazel labels, so `//…/a-basics:a-basics` resolves. Target label pattern `//cpp/snippets/<topic>/<concept>/<bucket>:<name>` is consistent in every run command. Index columns (`topic | concept | bucket | difficulty | lenses-tested | title`) match between Task 1 and Task 10. The EMA rule (`0.4*score + 0.6*old`) in `/cpp-learn` (Task 2) matches the existing `/cpp-quiz` convention.
```
