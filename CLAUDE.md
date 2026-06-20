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
| Run one snippet | `bazel run //cpp/snippets/<category>/<id>:<id>` |
| Format (manual only) | `clang-format -i <file>` |

> No auto-format / auto-lint: snippets carry deliberate flaws. Never run a
> formatter or linter across snippet files in bulk.

## Interaction model (slash commands)

| Command | Purpose |
|---|---|
| `/cpp-assess` | One-time baseline assessment; seeds the skill matrix |
| `/cpp-quiz` | Weekly adaptive session targeting weak areas |
| `/cpp-progress` | Report skill matrix, weaknesses, and next-due date |

(Commands live in `.claude/commands/`; created during implementation.)

## Architecture

- `cpp/snippets/01..17/` — curriculum, one dir per category (6 tiers)
- each snippet: `code.cpp` (read) + `answer.md` (hidden model answer)
- `cpp/snippets/index.md` — generated catalog for adaptive selection
- `progress/` — `profile.md` (skill matrix), `assessment/`, `sessions/`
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
