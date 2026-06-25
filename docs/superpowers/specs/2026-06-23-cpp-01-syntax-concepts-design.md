# 01-syntax — First Four Concepts Build-Out

**Date:** 2026-06-23
**Status:** Draft for review
**Branch:** `feat/cpp-01-syntax-concepts`

## Goal

Build the first four concepts of the `01-syntax` topic to the full 4-bucket
standard established by the reference concept
`02-data-structures/0001-iterator-invalidation`, so a learner can run
`/cpp-learn 01-syntax` and get the complete read → run → smells → quiz path.

`01-syntax` scope was fixed during brainstorming as **broad C++ language
fundamentals at *reading-fluency* level** — "can I correctly parse and reason
about this line", not "how would I design this type". The seam with neighbours:

- **01-syntax** owns: declaration grammar, references/pointers, const family,
  value categories, init forms, lifetime basics, plain classes, overload
  resolution, scope/linkage/ODR, namespaces/ADL, enums + integer conversions.
- **04-advanced-cpp** owns the *designing types* layer: RAII, rule of 0/3/5,
  move semantics, smart pointers, exceptions, polymorphism internals, operator
  overloading.
- **05-templates**, **06-modern-idioms**, **17-undefined-behavior** keep their
  respective depth; 01 only touches those areas at reading level and defers the
  deep treatment (e.g. value-categories explains *which overload binds*, not how
  to author a move constructor; enums/integer conversions stay at "read the
  type", with deep UB left to 17).

## Scope (YAGNI)

Exactly **four concepts**, each a full build. No category-wide README rewrite
beyond a new `01-syntax/README.md`. No changes to other topics. No new Bazel
deps. No new slash-command behaviour.

| # | Concept folder | One-line learning objective |
|---|---|---|
| 0001 | `declaration-grammar` | Read any C++ declaration via the right-left rule; spot multi-declarator and function-pointer traps |
| 0002 | `references-vs-pointers` | Reason about binding, nullability, reseating, and reference lifetime |
| 0003 | `const-constexpr` | Read const-correctness (east/west, top/low-level) and the constexpr/consteval/constinit family |
| 0004 | `value-categories` | Classify lvalue/xvalue/prvalue and predict what binds to `&`, `&&`, `const&` |

### Migration note (0002)

The existing `cpp/snippets/01-syntax/0001-dangling-reference-return/` (currently
`d-bugs` only) is **renamed/renumbered into `0002-references-vs-pointers/`** and
its existing `code.cpp` + `answer.md` become that concept's `d-bugs` bucket
unchanged — a dangling reference return is exactly the bug this concept tests.
The concept then gains `concept.html` + `a-basics` + `b-advanced` + `c-smells`.

## Per-concept structure

Every concept directory mirrors the 02 reference exactly:

```
cpp/snippets/01-syntax/<NNNN-concept>/
  concept.html         Axiom-styled single page, offline Mermaid (../../vendor/mermaid.min.js)
  a-basics/            code.cpp + notes.md (visible) + BUILD.bazel  — clean, correct, simplest form
  b-advanced/          code.cpp + notes.md (visible) + BUILD.bazel  — idiomatic, trickier usage
  c-smells/            code.cpp + notes.md (visible) + BUILD.bazel  — runs but has a named smell + the better way
  d-bugs/              code.cpp + answer.md (HIDDEN) + BUILD.bazel  — deliberately flawed capstone
```

`a/b/c` carry visible `notes.md`; only `d-bugs` carries hidden `answer.md`.
`BUILD.bazel` is the one-line `cc_snippet(name = "<bucket-slug>")`.

### What each bucket teaches (premises for the implementer; exact code TBD in plan)

**0001 declaration-grammar**
- a: plain declarations — value, pointer, reference, array, simple function.
- b: function pointers, pointer-to-member, `typedef`/`using` to tame them,
  trailing return type — and how each reads right-to-left.
- c: `int* p, q;` multi-declarator trap (`q` is `int`, not pointer); raw
  function-pointer type vs an aliased `using` for readability.
- d: a declaration parsed differently than intended drives a logic bug
  (e.g. the multi-declarator trap leaving a variable uninitialised/misused).

**0002 references-vs-pointers**
- a: bind a reference, mutate through it, pointer deref, reseat a pointer,
  null pointer — reference as an alias.
- b: `const&` params avoiding copies, reference-to-const lifetime extension of a
  temporary, reference data members, returning a reference to a member (valid).
- c: a never-null pointer parameter that should have been a reference; out-param
  by pointer where a reference reads clearer.
- d: **existing** dangling-reference-return (returning a reference to a local /
  temporary) — migrated unchanged.

**0003 const-constexpr**
- a: `const` variable, `const&`, `const` member function, pointer-to-const vs
  const-pointer.
- b: `constexpr` function/variable evaluated at compile time; `constinit` for
  static init; `consteval` immediate function — compile-time vs runtime.
- c: top-level `const` on a by-value parameter (noise); a `#define` constant
  where `constexpr` belongs.
- d: `const_cast`-ing away const on a genuinely-const object then writing
  through it (UB / wrong result), or a top-vs-low-level const confusion that
  lets a mutation slip through a pointer.

**0004 value-categories**
- a: lvalue vs rvalue examples; what you can take the address of; binding a
  temporary to `const&`.
- b: rvalue references binding to temporaries; what `std::move` does to an
  object's *category*; overload resolution between `f(const T&)` and `f(T&&)`
  (reading-level — not how to author a move ctor, which is 04).
- c: `T&&` parameter on a non-template mistaken for a forwarding reference;
  `std::move` on a `const` object (silently copies).
- d: wrong overload binds and copies where a move was expected (perf), or
  reading a moved-from object expecting its old value (correctness) — kept at
  the value-category level; deep move-semantics stays in 04, pessimizing-move
  stays in 06.

## Build & commit mechanics

- **Branch:** `feat/cpp-01-syntax-concepts`, cut from up-to-date `main`
  (PR #3 already merged, so the 4-bucket structure is present).
- **Green gate:** `bazel build //...` must pass after every concept. All
  `code.cpp` compile and run; flaws are logic/perf/runtime/style, never build
  breaks (compile-error lessons would go under `_noncompiling/`, not needed here).
- **No auto-format / no lint** on snippet files — flaws are the lesson.
- **Commits:** one logical commit per concept (four total), each well under the
  400-line cap (`concept.html` is documentation and excluded from the cap; the
  `code.cpp`s are small). `cpp/snippets/index.md` and the new
  `01-syntax/README.md` are updated in the same commit as the concept they
  describe. Conventional Commits.
- **Index:** add the new a/b/c/d rows per concept to `index.md`
  (`topic | concept | bucket | difficulty | lenses-tested | title`).

## Process

1. This spec → `writing-plans` for a step-by-step implementation plan.
2. Per project rules: spawn a **researcher agent** to independently review the
   plan; triage feedback before building.
3. Build via subagent-driven-development, using
   `02-data-structures/0001-iterator-invalidation` as the structural template.
4. Verify `bazel build //...` green; spot-check each `concept.html` renders
   offline; confirm no flaw-spoiling comments leaked into a/b/c and no
   `answer.md` content leaked into visible files.

## Non-goals

- The other 8–10 `01-syntax` concepts (declaration grammar through enums) — a
  later batch.
- Any other topic's content.
- Changing curriculum tiers/categories or the slash-command engine.
- A scoring program or tests for snippets (they are reading material).
