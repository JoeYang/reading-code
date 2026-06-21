# reading-code

An interactive, Claude-in-the-loop path for learning to **read** low-latency
/ HFT C++ trading code — read an illustrated concept page, then read and run
progressively trickier code (basics → advanced → smells), with a bug-finding
quiz as the capstone.

## How it works

| Command | Purpose |
|---|---|
| `/cpp-learn <topic>` | Guided read-and-run walkthrough: concept page → basics → advanced → smells, then an optional quiz |
| `/cpp-assess` | One-time baseline across tiers (samples the d-bugs bank) |
| `/cpp-quiz` | Capstone quiz targeting weak areas (samples d-bugs) |
| `/cpp-progress` | Skill matrix, weaknesses, and learning progression |

## Build / run

| Action | Command |
|---|---|
| Build all snippets | `bazel build //...` |
| Run one snippet | `bazel run //cpp/snippets/<category>/<concept>/<bucket>:<name>` |
| Format (manual only) | `clang-format -i <file>` |

> Snippets deliberately contain flaws and are never auto-formatted or linted.

## Layout

```
cpp/snippets/<NN-topic>/<NNNN-slug>/
  concept.html         illustrated concept page (Axiom + Mermaid; open in browser)
  a-basics/            clean, correct basic usage
    code.cpp           the snippet you read and run
    notes.md           visible teaching notes (what to observe)
    BUILD.bazel
  b-advanced/          idiomatic, more complex usage
    code.cpp, notes.md, BUILD.bazel
  c-smells/            code that runs but has a smell or anti-pattern
    code.cpp, notes.md, BUILD.bazel
  d-bugs/              deliberately-flawed snippet — the quiz capstone
    code.cpp           read and analyze before grading
    answer.md          hidden model answer — NEVER shown before grading
    BUILD.bazel

cpp/snippets/index.md  hand-maintained catalog for adaptive snippet selection
progress/              skill matrix (profile.md) + per-session logs
java/                  placeholder — curriculum not built yet
python/                placeholder — curriculum not built yet
```

Full design: docs/superpowers/specs/2026-06-20-cpp-trading-code-trainer-design.md
