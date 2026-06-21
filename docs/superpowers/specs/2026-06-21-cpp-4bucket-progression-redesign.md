# C++ Trainer — 4-Bucket Progression Redesign

**Date:** 2026-06-21
**Status:** Draft for review
**Supersedes (structure only):** parts of `2026-06-20-cpp-trading-code-trainer-design.md`

## Why

The first build is **quiz/bug-finding heavy**. Dogfooding the baseline showed the
gap: a learner needs to **understand the basics and read working code first**,
then progress to spotting problems. The repo should be an **interactive
read-run-then-quiz learning path**, not a quiz bank. The quiz is the *capstone*
of each concept, not the point.

## Goal

For every topic, organize learning into a **progression of four buckets per
concept**, plus a per-concept theory page:

- **a-basics** — basic syntax / what the code does
- **b-advanced** — advanced usage, idioms, tricks, best practices
- **c-smells** — code smells, anti-patterns, what *not* to do (and the better way)
- **d-bugs** — find bugs and reason about problems (the capstone quiz)

The learner **reads and runs** a/b/c interactively (guided by Claude), then
optionally takes the **d** quiz. Each concept also has a **single-page HTML
explainer** as reading material.

## Non-goals (YAGNI)

- Not authoring all a/b/c content now. This redesign establishes the **structure
  across all 17 topics** and a **single fully-fleshed reference concept**; the
  rest of the a/b/c + concept pages are authored progressively in later plans.
- No standalone web app. `concept.html` pages are self-contained static files.
- No change to the four reasoning lenses (correctness, clarity, performance,
  error & side-effects) or the grading rubric.

## Structure (concept-first, 4 buckets)

Each **concept** is a folder under its topic; the four buckets are progressive
views of the *same* concept, plus a concept-level theory page:

```
cpp/snippets/<NN-topic>/<NNNN-concept-slug>/
├── concept.html      # single-page Axiom explainer + Mermaid diagrams (reading material)
├── a-basics/
│   └── code.cpp, notes.md, BUILD.bazel
├── b-advanced/
│   └── code.cpp, notes.md, BUILD.bazel
├── c-smells/
│   └── code.cpp, notes.md, BUILD.bazel
└── d-bugs/
    └── code.cpp, answer.md, BUILD.bazel
```

- A topic may hold many concepts (`0001-...`, `0002-...`).
- All four buckets are the intended end state per concept, but a concept may
  ship incrementally (e.g. `d-bugs` first from migration, `a/b/c` added later).
- **Companion-file rule:** `a/b/c` carry `notes.md` (a **visible** teaching
  script — what the code does, key concepts, what to observe when run; for `c`,
  the smell + the fix). `d-bugs` keeps `answer.md` (**hidden** until grading).
  *Study material is open; quiz material is hidden.*

### concept.html (reading material)

One per concept slug. The detailed conceptual explainer the learner reads first.

- **Axiom design language** — authored via the `axiom-style` skill: warm paper,
  indigo accent, serif display + sans body, hairline borders, no gradients,
  no emoji; minimalist academic aesthetic.
- **Mermaid.js** for diagrams (memory layout, sequence, state, flow) when a chart
  aids understanding. **Vendored/inlined** so the page is **self-contained and
  works offline** — no live CDN dependency (this is a local study repo).
- A single self-contained `.html`, opened directly in a browser.

## Learning loop

`/cpp-learn <topic>` (the new primary entry point) drives this per concept:

```
1. Open concept.html in the browser   →  read the theory (Axiom + Mermaid)
2. Walk a-basics → b-advanced → c-smells
      for each: present code, explain, run together (bazel run), observe, Q&A
3. Offer the d-bugs quiz               →  capstone check (optional)
```

Theory page → hands-on read/run → quiz.

## Commands

| Command | Change | Behavior |
|---|---|---|
| `/cpp-learn <topic>` | **new** | Guided walkthrough. Pick a concept; point the learner to `concept.html`; walk `a→b→c` (present, explain, `bazel run`, observe, Q&A); offer the `d-bugs` quiz. Records progression. |
| `/cpp-quiz` | revised | Capstone. Samples `d-bugs` (optionally `c-smells`) targeting weak lenses. Same grading; sources from `d-bugs/`. |
| `/cpp-assess` | revised | Baseline samples `d-bugs` across tiers (unchanged in spirit). |
| `/cpp-progress` | revised | Shows the lens matrix **and** progression (which concepts/buckets studied). |

README and CLAUDE.md are reframed from "quiz trainer" to "interactive
read-run-then-quiz learning path."

## Progress model

- Keep the **category × lens matrix** in `progress/profile.md` (scores `d`/quiz
  reasoning across the four lenses).
- Add a lightweight **progression tracker** in the same `profile.md`: per topic,
  which concepts and which `a/b/c` buckets have been studied (a simple checklist).
  No new file.

## Index / metadata

`cpp/snippets/index.md` gains **concept** and **bucket** columns so `/cpp-learn`
and `/cpp-quiz` can select by topic, concept, and bucket. Remains hand-maintained.

## Migration (the 17 existing snippets)

Each existing snippet `cpp/snippets/<NN-topic>/0001-<slug>/` becomes the
`d-bugs` view of a concept:

```
cpp/snippets/<NN-topic>/0001-<slug>/{code.cpp,answer.md,BUILD.bazel}
   →  cpp/snippets/<NN-topic>/0001-<slug>/d-bugs/{code.cpp,answer.md,BUILD.bazel}
```

- Concept slug initially reuses the existing slug (may be broadened later when
  `a/b/c` of that concept are authored).
- Update each `BUILD.bazel` location and the Bazel target label
  (`//cpp/snippets/<topic>/<concept>/d-bugs:<name>`).
- Update `index.md` paths + add concept/bucket columns.
- `bazel build //...` stays green throughout; `git mv` preserves history.

## Build sequence

1. **Migrate** all 17 snippets into `<concept>/d-bugs/`; update Bazel labels +
   `index.md`; keep the build green. (Mechanical, isolatable.)
2. **`/cpp-learn`** command + doc reframe (README/CLAUDE.md framing, `/cpp-quiz`
   / `/cpp-progress` revisions, progression tracker in `profile.md`).
3. **One reference concept fully fleshed** — `concept.html` (Axiom+Mermaid) +
   `a/b/c` (code+notes) + existing `d` — to validate the full loop end-to-end.
4. *(Later, separate plans)* author `concept.html` + `a/b/c` across topics
   progressively, reusing the reference concept as the template.

## Open considerations (decided)

- **Bucket symmetry:** all four buckets are the intended end state per concept,
  but partial concepts are allowed during enrichment.
- **Mermaid delivery:** vendored/inlined for offline use (not CDN).
- **Reference concept:** chosen during planning (a Tier-1 concept where "basics
  first" is most natural, e.g. in `01-syntax` or `02-data-structures`).
