# C++ Trading-Code Reading Trainer — Design

**Date:** 2026-06-20
**Status:** Draft for review

## Goal

Build a structured, interactive system for learning to **read and reason about
C++ code**, with the end goal of being able to confidently read production
**low-latency / HFT trading systems**. Reasoning is judged along four lenses:

- **Correctness** — does the code do what it claims, including edge cases?
- **Clarity** — is intent readable; would a reviewer understand it?
- **Performance** — latency/throughput cost, especially on a hot path.
- **Error & side-effect handling** — failure modes, resource safety, hidden state.

The system runs as a Claude-in-the-loop quiz: Claude presents a snippet, the
user reasons in free text, Claude grades against a hidden model answer, logs the
result, and adapts future sessions to the user's weak areas.

## Non-goals (YAGNI)

- No standalone quiz app / auto-scoring program. Grading is qualitative and
  done by Claude.
- No build system or unit tests for the snippets — they are reading material,
  not a compiled deliverable.
- No Java / Python content yet. Their top-level folders exist as placeholders so
  they slot in later without restructuring.

## How it works

```
                 user runs a slash command
                          │
   ┌──────────────────────┼───────────────────────┐
   │                      │                        │
/cpp-assess           /cpp-quiz               /cpp-progress
(baseline, one-time)  (weekly session)        (show status)
   │                      │                        │
   ▼                      ▼                        ▼
 pick snippets across     pick snippets aimed      read profile.md,
 all tiers/categories     at weak categories×lens  summarize matrix,
   │                      │                        weaknesses, trend,
   ▼                      ▼                        next-due date
 user reads code & reasons across the 4 lenses
   │                      │
   ▼                      ▼
 Claude grades free-text answer vs hidden answer.md,
 scores each lens 1–5, writes a session log, updates profile.md
```

The "engine" is three project-level slash commands in `.claude/commands/`.
No application code is built.

## Repo structure

```
reading-code/
├── README.md                      # purpose + how to use the commands
├── .claude/commands/
│   ├── cpp-assess.md              # one-time baseline assessment
│   ├── cpp-quiz.md                # weekly adaptive quiz
│   └── cpp-progress.md            # report status / weaknesses / due-date
├── cpp/
│   ├── README.md                  # curriculum index (the 6 tiers)
│   └── snippets/
│       ├── 01-syntax/
│       ├── 02-data-structures/
│       ├── 03-design-patterns/
│       ├── 04-advanced-cpp/
│       ├── 05-templates-metaprogramming/
│       ├── 06-modern-cpp-idioms/
│       ├── 07-memory-management/
│       ├── 08-cache-and-data-layout/
│       ├── 09-cpu-and-codegen/
│       ├── 10-atomics-memory-model/
│       ├── 11-lock-free/
│       ├── 12-networking-kernel-bypass/
│       ├── 13-wire-protocols-parsing/
│       ├── 14-time-and-measurement/
│       ├── 15-trading-components/
│       ├── 16-error-and-side-effects/
│       └── 17-undefined-behavior/
├── java/      .gitkeep + README   # placeholder for later
├── python/    .gitkeep + README   # placeholder for later
├── progress/
│   ├── profile.md                 # skill matrix + weaknesses + next-due date
│   ├── assessment/baseline.md     # initial assessment result
│   └── sessions/                  # YYYY-MM-DD-<type>.md, one per session
└── docs/superpowers/specs/        # this design doc
```

## Curriculum (6 tiers, 17 categories)

| Tier | Theme | Categories |
|---|---|---|
| 1 | C++ foundations | 01-syntax, 02-data-structures, 03-design-patterns, 04-advanced-cpp |
| 2 | Zero-cost abstraction & type system | 05-templates-metaprogramming, 06-modern-cpp-idioms |
| 3 | Performance mechanics | 07-memory-management, 08-cache-and-data-layout, 09-cpu-and-codegen |
| 4 | Concurrency | 10-atomics-memory-model, 11-lock-free |
| 5 | Systems & I/O | 12-networking-kernel-bypass, 13-wire-protocols-parsing, 14-time-and-measurement |
| 6 | Trading domain & robustness | 15-trading-components, 16-error-and-side-effects, 17-undefined-behavior |

Each category folder gets a short `README.md` describing its scope and the
specific things to look for when reading code in that area.

## Snippet format

Each snippet is its own directory so the code stays clean and the answer stays
hidden until grading:

```
cpp/snippets/07-memory-management/0001-object-pool-recycle/
├── code.cpp     # the snippet the user reads (may contain deliberate flaws)
└── answer.md    # model analysis across the 4 lenses + intended flaws + fixes
```

`answer.md` structure:

```
# <title>
- category: 07-memory-management
- difficulty: 1–5
- lenses-tested: [performance, error-and-side-effects]
- learning-objective: <one line>

## Correctness
## Clarity
## Performance
## Error & side-effects
## Intended flaws
## Suggested improvements
```

A generated `cpp/snippets/index.md` lists every snippet as a row of
`id | category | difficulty | lenses-tested | title` so the commands can select
snippets adaptively without scanning every file.

## Progress tracking

`progress/profile.md` holds:

- A **category × lens** matrix, each cell scored 1–5 (running average).
- A **ranked weakness list** (lowest cells first) that `/cpp-quiz` targets.
- `last_quiz` and `next_due` dates (weekly cadence).

Each session appends `progress/sessions/YYYY-MM-DD-<assess|quiz>.md` recording
snippets seen, per-lens scores, and notes, so the trend is auditable over time.

`progress/assessment/baseline.md` stores the one-time initial assessment that
seeds the matrix and places the user per tier.

## Grading rubric

Per lens, per snippet:

| Score | Meaning |
|---|---|
| 1 | Missed it |
| 2 | Partial — spotted some, missed key points |
| 3 | Solid — correct main analysis |
| 4 | Thorough — caught subtle issues |
| 5 | Expert — complete, including non-obvious trade-offs |

Scores feed the running average in the matrix.

## Cadence

Manual trigger, Claude tracks the due date. The user runs `/cpp-quiz` when
ready; at the start of a session Claude checks `next_due` in `profile.md` and
notes whether a weekly quiz is due or overdue. No background jobs.

## Seeding strategy (decision for review)

To run the baseline assessment, some snippets must exist. Proposed: scaffold all
folders + commands + progress templates, and seed a **starter set of ~2 snippets
per Tier 1–3 category** (~18 snippets) covering a difficulty spread. Tiers 4–6
get folders and category READMEs now; their snippets are authored progressively
as the user advances (and the library grows over time either way).

Open question for the user: is ~18 seed snippets the right starting amount, or
start even smaller (e.g. 1 per category for Tiers 1–3)?

## Build / test note

Per global preferences, C++ work normally uses Bazel. This repo is an exception:
the snippets are reading material, not a compiled project, so no Bazel build or
test target is introduced. If snippets later need to be guaranteed-compilable,
a lightweight compile-check can be added then.
```
