---
paths: ["cpp/snippets/**/*.cpp", "cpp/snippets/**/answer.md"]
---

# Snippet Authoring

Snippets are **teaching material for code reading**, not production code. The
normal "write idiomatic C++" rules are deliberately suspended here.

## Layout
Each snippet is its own directory:

    cpp/snippets/<NN-category>/<id-slug>/
      code.cpp     # what the learner reads — may contain DELIBERATE flaws
      answer.md    # hidden model answer — never shown before grading
      BUILD.bazel  # cc_snippet(name = "<id-slug>")

## code.cpp
- Small and focused — one or two concepts, readable in a few minutes.
- May (and often should) contain deliberate flaws: correctness bugs, unclear
  intent, performance traps, or unsafe error / side-effect handling.
- Must still **compile and run** under `bazel build //...`. Flaws are logic /
  performance / runtime / style — not build breaks.
- Exception: lessons whose point is a compile error live under
  `cpp/snippets/<cat>/_noncompiling/` and are excluded from the default build.
- Never auto-format or lint snippet files — formatting / style can itself be the
  flaw under review.

## answer.md
Rigorous key the grader uses; structure:
- front matter: `category, difficulty (1–5), lenses-tested, learning-objective`
- one section per reasoning lens: **Correctness, Clarity, Performance,
  Error & side-effects**
- **Intended flaws** — the planted issues, each tied to a lens
- **Suggested improvements** — how a strong reader would fix them

Keep `answer.md` complete and honest: every planted flaw must be listed, and no
section may claim an issue the code doesn't actually have.

## Index
After adding / removing snippets, update `cpp/snippets/index.md`
(`id | category | difficulty | lenses-tested | title`) so `/cpp-quiz` can select
adaptively.

## notes.md (a/b/c buckets)
`a-basics`, `b-advanced`, and `c-smells` snippets carry a `notes.md` instead of
an `answer.md`. Unlike `answer.md`, `notes.md` is **teaching material and is
shown to the learner** during `/cpp-learn`. It states: what the code does, the
key concept(s), what to observe when run, and (for `c-smells`) the smell + the
better way. Only `d-bugs` keeps a hidden `answer.md`.
