# reading-code

An interactive, Claude-in-the-loop trainer for learning to **read** low-latency
/ HFT C++ trading code. You read deliberately-flawed snippets and reason across
four lenses — **correctness, clarity, performance, error & side-effects** —
then Claude grades your analysis against a hidden answer key and tracks your
progress over time.

## How it works

| Command | Purpose |
|---|---|
| `/cpp-assess` | One-time baseline assessment; seeds the skill matrix |
| `/cpp-quiz` | Weekly adaptive session targeting weak areas |
| `/cpp-progress` | Report skill matrix, weaknesses, and next-due date |

## Build / run

| Action | Command |
|---|---|
| Build all snippets | `bazel build //...` |
| Run one snippet | `bazel run //cpp/snippets/<category>/<id>:<id>` |
| Format (manual only) | `clang-format -i <file>` |

> Snippets deliberately contain flaws and are never auto-formatted or linted.

## Layout

```
cpp/snippets/01..17/   curriculum — one directory per category (17 total)
  <id-slug>/
    code.cpp           the snippet you read (may contain deliberate flaws)
    answer.md          hidden model answer — not shown before grading
    BUILD.bazel        cc_snippet() macro wrapping cc_binary

cpp/snippets/index.md  hand-maintained catalog for adaptive snippet selection
progress/              skill matrix (profile.md) + per-session logs
java/                  placeholder — curriculum not built yet
python/                placeholder — curriculum not built yet
```

Full design: docs/superpowers/specs/2026-06-20-cpp-trading-code-trainer-design.md
