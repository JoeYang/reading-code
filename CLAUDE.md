# reading-code

An interactive C++ code-reading trainer for mastering low-latency / HFT trading
code: a 17-category curriculum of study snippets, snippet + hidden-answer
quizzes graded across four reasoning lenses, and per-session progress tracking.

This repo is **reading material, not a product** — most C++ files are teaching
snippets that deliberately contain flaws to be found.
See @.claude/rules/snippet-authoring.md.

## Commands

| Action | Command |
|---|---|
| Build all snippets | `bazel build //...` |
| Run one snippet | `bazel run //cpp/snippets/<category>/<concept>/<bucket>:<name>` |
| Format (manual only) | `clang-format -i <file>` |

> No auto-format / auto-lint: snippets carry deliberate flaws. Never run a
> formatter or linter across snippet files in bulk.

## Interaction model (slash commands)

| Command | Purpose |
|---|---|
| `/cpp-learn <topic>` | Guided read-and-run walkthrough: concept page → basics → advanced → smells, then optional quiz |
| `/cpp-assess` | One-time baseline across tiers (samples the d-bugs bank) |
| `/cpp-quiz` | Capstone quiz targeting weak areas (samples d-bugs); suggests `/cpp-learn` for unstudied concepts |
| `/cpp-progress` | Skill matrix, weaknesses, and learning progression |

(Commands live in `.claude/commands/`; created during implementation.)

## Architecture

- `cpp/snippets/<topic>/<concept>/{a-basics,b-advanced,c-smells,d-bugs}/` — each concept has a `concept.html` (Axiom+Mermaid) plus four buckets; `a/b/c` carry visible `notes.md`, `d-bugs` carries hidden `answer.md`
- `cpp/snippets/index.md` — hand-maintained catalog for adaptive selection
- `progress/` — `profile.md` (skill matrix + progression tracker), `assessment/`, `sessions/`
- `java/`, `python/` — placeholders for later
- `docs/superpowers/specs/` — design docs

Full design: @docs/superpowers/specs/2026-06-20-cpp-trading-code-trainer-design.md

## Boundaries

### Always do
- Create a feature branch — never commit to main
- Keep snippets compilable: `bazel build //...` stays green (compile-error
  lessons go in an excluded `_noncompiling/` folder)
- Update `progress/` logs after every assessment / quiz session
- Use Conventional Commits

### Ask first
- Changing the curriculum structure (tiers / categories)
- Bulk-generating snippets (more than a few at once)
- Adding Bazel dependencies to MODULE.bazel

### Never do
- Push to main or master
- Auto-format, lint, or "fix" teaching snippets — the flaws are the lesson
- Reveal or let the learner read `answer.md` before grading
- Modify .env files or committed secrets

## Rules

See @.claude/rules/security.md, @.claude/rules/snippet-authoring.md
