# 01-syntax First Four Concepts — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build four full 4-bucket `01-syntax` concepts (declaration-grammar, references-vs-pointers, const-constexpr, value-categories) to the standard set by `02-data-structures/0001-iterator-invalidation`.

**Architecture:** Each concept is a directory with `concept.html` (offline Axiom + Mermaid) plus four bucket dirs (`a-basics`, `b-advanced`, `c-smells` carry visible `notes.md`; `d-bugs` carries hidden `answer.md`). Every bucket is a runnable `cc_snippet`. No app code, no test framework — "verification" is `bazel build //...` green plus `bazel run` producing the stdout each `notes.md` claims.

**Tech Stack:** C++20, Bazel (bzlmod, `rules_cc`), `//tools:snippet.bzl` `cc_snippet` macro, vendored `cpp/snippets/vendor/mermaid.min.js`.

---

## Conventions (apply to every bucket)

**BUILD.bazel** — for `a-basics`/`b-advanced`/`c-smells`:
```python
load("//tools:snippet.bzl", "cc_snippet")

cc_snippet(name = "a-basics")
```
(use the bucket dir name). For `d-bugs` the name is the **concept slug**, e.g. `cc_snippet(name = "0001-declaration-grammar")`.

**notes.md** (a/b/c) — follow the 02 reference headings exactly:
```
# <bucket>: <short title>
- concept: 01-syntax / <concept-slug>
- bucket: <bucket>
- learning-objective: <one line>

## What the code does
## Key points to observe when you run it
## Try            (bazel run line + the exact expected stdout)
## The smell / The better way   (c-smells ONLY)
```

**answer.md** (d-bugs only, HIDDEN) — follow 02 headings exactly:
```
# <title>
- category: 01-syntax
- difficulty: <1-5>
- lenses-tested: [...]
- learning-objective: <one line>

## Correctness
## Clarity
## Performance
## Error & side-effects
## Intended flaws
## Suggested improvements
```

**concept.html** — clone the shell of
`cpp/snippets/02-data-structures/0001-iterator-invalidation/concept.html`
verbatim (the inlined `:root` Axiom tokens, `body.axiom` CSS, and the offline
`<script src="../../vendor/mermaid.min.js">` include + `mermaid.initialize`),
then replace only: `<title>`, the page heading, the Axiom prose sections, the
table, and the Mermaid graph source given per concept below. Do NOT switch to a
CDN Mermaid URL — the relative vendor path keeps it offline. The vendor path is
`../../vendor/mermaid.min.js` because each concept dir is two levels under
`cpp/snippets/` (`cpp/snippets/01-syntax/<concept>/concept.html`).

**Never** auto-format or lint any snippet file. **Never** put flaw-revealing
comments in `a/b/c`. **Never** put `answer.md` content in a visible file.

**d-bugs comment discipline (IMPORTANT):** `d-bugs/code.cpp` is a quiz the
learner reasons about *before* seeing `answer.md`. Its comments must describe
**intent only** — never name the flaw, its mechanism, or the "expected" correct
output. A neutral nudge on the risky line (e.g. `// read this carefully`) is
fine; `// actually edits a local copy` or `// 102 (expected 101)` is a reveal
and is banned. Inline `// value`-style output comments that would expose the
wrong result must be dropped from d-bugs (they are fine in a/b/c).

**Mermaid dialect:** every `concept.html` uses the modern `flowchart` keyword
(e.g. `flowchart LR`, `flowchart TD`), matching the 02 reference — not the
legacy `graph` keyword.

---

## File Structure

```
cpp/snippets/01-syntax/
  README.md                                   (NEW — topic scope + concept list)
  0001-declaration-grammar/                   (NEW)
    concept.html  a-basics/{code.cpp,notes.md,BUILD.bazel}
                  b-advanced/{...} c-smells/{...} d-bugs/{code.cpp,answer.md,BUILD.bazel}
  0002-references-vs-pointers/                 (RENAMED from 0001-dangling-reference-return)
    concept.html  a-basics/  b-advanced/  c-smells/   (NEW)
    d-bugs/{code.cpp,answer.md,BUILD.bazel}    (MIGRATED unchanged, BUILD name updated)
  0003-const-constexpr/                        (NEW, all five)
  0004-value-categories/                       (NEW, all five)
cpp/snippets/index.md                          (MODIFY — replace 01 row, add 15 rows)
```

One commit per concept (Tasks 1–4). Task 5 is final verification only.

---

## Task 1: Concept 0001 — declaration-grammar

**Files (all Create):**
- `cpp/snippets/01-syntax/0001-declaration-grammar/concept.html`
- `.../a-basics/{code.cpp,notes.md,BUILD.bazel}`
- `.../b-advanced/{code.cpp,notes.md,BUILD.bazel}`
- `.../c-smells/{code.cpp,notes.md,BUILD.bazel}`
- `.../d-bugs/{code.cpp,answer.md,BUILD.bazel}`
- Modify: `cpp/snippets/index.md`, Create: `cpp/snippets/01-syntax/README.md`

- [ ] **Step 1: a-basics/code.cpp**
```cpp
#include <iostream>

// Basics: reading simple declarations — value, pointer, reference, array.
int main() {
    int n = 42;             // n is an int
    int* p = &n;            // p is a pointer to int
    int& r = n;             // r is a reference to int (an alias of n)
    int arr[3] = {1, 2, 3}; // arr is an array of 3 int

    std::cout << "n      = " << n << '\n';        // 42
    std::cout << "*p     = " << *p << '\n';       // 42
    std::cout << "r      = " << r << '\n';        // 42
    std::cout << "arr[1] = " << arr[1] << '\n';   // 2

    r = 7;                  // write through the alias updates n
    std::cout << "n (after r=7) = " << n << '\n'; // 7
    return 0;
}
```

- [ ] **Step 2: a-basics/notes.md** — objective "read simple declarations: value, pointer, reference, array, and the right-to-left reading of a declarator." Key points: `int* p` reads "p is a pointer to int"; `int& r` is an alias bound to `n`; writing `r` writes `n`; `arr[3]` is an array of 3. Try line: `bazel run //cpp/snippets/01-syntax/0001-declaration-grammar/a-basics:a-basics`; expected stdout `n = 42`, `*p = 42`, `r = 42`, `arr[1] = 2`, `n (after r=7) = 7`.

- [ ] **Step 3: a-basics/BUILD.bazel** — `cc_snippet(name = "a-basics")` (with the load line).

- [ ] **Step 4: b-advanced/code.cpp**
```cpp
#include <iostream>

struct Order { int qty; };

int add(int a, int b) { return a + b; }

// Trailing return type: the return type is written after the parameters.
auto mul(int a, int b) -> int { return a * b; }

int main() {
    // fp: a pointer to a function taking (int, int) and returning int.
    int (*fp)(int, int) = &add;

    // The same type, tamed behind an alias so the declaration reads cleanly.
    using BinOp = int (*)(int, int);
    BinOp op = &mul;

    std::cout << "fp(2,3) = " << fp(2, 3) << '\n';  // 5
    std::cout << "op(2,3) = " << op(2, 3) << '\n';  // 6

    // A pointer to a data member, applied with .* on an object.
    int Order::* pm = &Order::qty;
    Order o{100};
    std::cout << "o.*pm   = " << o.*pm << '\n';      // 100
    return 0;
}
```

- [ ] **Step 5: b-advanced/notes.md** — objective "read the hard declarators: function pointers, member pointers, and how `using` aliases and trailing return types make them legible." Key points: `int (*fp)(int,int)` reads inside-out; `using BinOp = ...` names the type; `Order::* pm` is a pointer-to-member used with `o.*pm`. Try: expected `fp(2,3) = 5`, `op(2,3) = 6`, `o.*pm = 100`.

- [ ] **Step 6: b-advanced/BUILD.bazel** — `cc_snippet(name = "b-advanced")`.

- [ ] **Step 7: c-smells/code.cpp**
```cpp
#include <iostream>

// Several "pointers" on one line — read this declaration carefully.
int main() {
    int a = 1, b = 2, c = 3;

    // The '*' binds to the declarator, not to the type. Only p is int*.
    // q and val are plain int, despite sitting on the same line as int*.
    int* p = &a, q = b, val = c;

    std::cout << "*p  = " << *p << '\n';    // 1
    std::cout << "q   = " << q << '\n';     // 2  (an int, not a pointer)
    std::cout << "val = " << val << '\n';   // 3  (an int, not a pointer)
    return 0;
}
```

- [ ] **Step 8: c-smells/notes.md** — objective "recognize the multi-declarator pointer trap." The smell: declaring several names on one line with a leading `int*` reads as "three pointers" but only `p` is a pointer; `*` binds per-declarator. The better way: one declaration per line, or put `*` next to the name (`int *p`), or use `auto`. Try: expected `*p = 1`, `q = 2`, `val = 3`.

- [ ] **Step 9: c-smells/BUILD.bazel** — `cc_snippet(name = "c-smells")`.

- [ ] **Step 10: d-bugs/code.cpp**
```cpp
#include <iostream>

// Adjust both sides of a quote by writing through pointers to each price.
int main() {
    int bid = 100;
    int ask = 102;

    // Intent: pbid and pask each alias one price so we can tighten the quote.
    int* pbid = &bid, pask = ask;   // read this declaration carefully

    *pbid -= 1;   // bid: 100 -> 99
    pask  -= 1;   // intended to lower ask; actually edits a local int copy

    std::cout << "bid = " << bid << '\n';   // 99
    std::cout << "ask = " << ask << '\n';   // 102  (expected 101)
    return 0;
}
```

- [ ] **Step 11: d-bugs/answer.md** — difficulty 2, lenses `[correctness, clarity]`, objective "spot that a leading `int*` does not make every name on the line a pointer." Correctness: `int* pbid = &bid, pask = ask;` makes `pask` a plain `int` initialized to `ask`'s value (102), not a pointer; `pask -= 1` edits that local copy, so `ask` is never updated and prints 102 instead of 101. Clarity: the multi-declarator hides that only `pbid` is a pointer. Performance: n/a. Error & side-effects: silent wrong result, no crash, no warning by default. Intended flaws: multi-declarator pointer trap → lost update (correctness/clarity). Suggested improvements: declare one per line / `int *pbid = &bid; int *pask = &ask; *pask -= 1;`.

- [ ] **Step 12: d-bugs/BUILD.bazel** — `cc_snippet(name = "0001-declaration-grammar")`.

- [ ] **Step 13: concept.html** — clone the 02 shell; title "Reading C++ declarations: the right-left rule". Sections: (1) Axiom statement — "A declaration mirrors how the name is used; read it from the identifier outward." (2) the right-left/spiral rule walkthrough on `int* const p` and `int (*fp)(int,int)`. (3) the multi-declarator trap (`int* p, q;`). (4) a table mapping declaration → reading. Mermaid source (flowchart of reading `int (*fp)(int,int)`):
```
graph LR
  A["fp"] --> B["(*fp): fp is a pointer"]
  B --> C["(*fp)(int,int): ...to a function taking (int,int)"]
  C --> D["int (*fp)(int,int): ...returning int"]
```

- [ ] **Step 14: Create cpp/snippets/01-syntax/README.md** — short topic scope per the spec (broad C++ fundamentals at reading-fluency level; seam vs 04-advanced-cpp), then a concept list table with the four concepts (mark 0002–0004 as authored in this batch; the rest as planned).

- [ ] **Step 15: Update cpp/snippets/index.md** — add four rows (keep existing column order `topic | concept | bucket | difficulty | lenses-tested | title`):
```
| 01-syntax | 0001-declaration-grammar | a-basics | 1 | clarity | simple-declarations |
| 01-syntax | 0001-declaration-grammar | b-advanced | 2 | clarity | function-and-member-pointers |
| 01-syntax | 0001-declaration-grammar | c-smells | 2 | clarity | multi-declarator-pointer-trap |
| 01-syntax | 0001-declaration-grammar | d-bugs | 2 | correctness, clarity | multi-declarator-lost-update |
```

- [ ] **Step 16: Verify build + run**
Run: `bazel build //cpp/snippets/01-syntax/0001-declaration-grammar/...`
Expected: all 4 targets build.
Run each bucket and confirm stdout matches the notes/answer:
`bazel run //cpp/snippets/01-syntax/0001-declaration-grammar/a-basics:a-basics` → `n = 42 ... n (after r=7) = 7`
`.../b-advanced:b-advanced` → `fp(2,3) = 5 / op(2,3) = 6 / o.*pm = 100`
`.../c-smells:c-smells` → `*p = 1 / q = 2 / val = 3`
`.../d-bugs:0001-declaration-grammar` → `bid = 99 / ask = 102`

- [ ] **Step 17: No-leak check**
Run: `grep -rniE "bug|flaw|wrong|broken|trap|smell" cpp/snippets/01-syntax/0001-declaration-grammar/{a-basics,b-advanced}/` 
Expected: no output (no flaw-spoiling words in a/b). (c-smells legitimately discusses the smell in notes.md.)

- [ ] **Step 18: Commit**
```bash
git add cpp/snippets/01-syntax/0001-declaration-grammar cpp/snippets/01-syntax/README.md cpp/snippets/index.md
git commit -m "feat(concept): add 01-syntax/0001-declaration-grammar (4 buckets + concept.html)"
```

---

## Task 2: Concept 0002 — references-vs-pointers (migrate existing d-bugs)

**Files:**
- Rename: `cpp/snippets/01-syntax/0001-dangling-reference-return/` → `cpp/snippets/01-syntax/0002-references-vs-pointers/` (keep its `d-bugs/` contents)
- Modify: `0002-references-vs-pointers/d-bugs/BUILD.bazel` (rename target)
- Create: `concept.html`, `a-basics/*`, `b-advanced/*`, `c-smells/*`
- Modify: `cpp/snippets/index.md` (update the existing 01 d-bugs row + add 3 rows)

- [ ] **Step 1: Migrate the folder with git**
```bash
git mv cpp/snippets/01-syntax/0001-dangling-reference-return cpp/snippets/01-syntax/0002-references-vs-pointers
```
The `d-bugs/code.cpp` and `d-bugs/answer.md` stay byte-for-byte unchanged.

- [ ] **Step 2: Update d-bugs/BUILD.bazel** — change the target name only:
```python
load("//tools:snippet.bzl", "cc_snippet")

cc_snippet(name = "0002-references-vs-pointers")
```

- [ ] **Step 3: a-basics/code.cpp**
```cpp
#include <iostream>

int main() {
    int x = 10;
    int& r = x;       // r is an alias for x: bound once, can never re-bind
    r = 20;           // writes through the alias -> x becomes 20
    std::cout << "x = " << x << '\n';     // 20

    int y = 5;
    int* p = &x;      // p points at x
    std::cout << "*p = " << *p << '\n';   // 20
    p = &y;           // a pointer CAN be reseated to point elsewhere
    std::cout << "*p = " << *p << '\n';   // 5
    *p = 99;          // write through the pointer -> y becomes 99
    std::cout << "y = " << y << '\n';     // 99

    int* np = nullptr;            // a pointer can be null; a reference cannot
    std::cout << "np is null: " << (np == nullptr) << '\n';  // 1
    return 0;
}
```

- [ ] **Step 4: a-basics/notes.md** — objective "contrast a reference (fixed alias, never null) with a pointer (reseatable, nullable)." Key points: `r` permanently aliases `x`; assigning `r` assigns `x`; `p` can be reseated (`p = &y`) and can be `nullptr`. Try: expected `x = 20`, `*p = 20`, `*p = 5`, `y = 99`, `np is null: 1`.

- [ ] **Step 5: a-basics/BUILD.bazel** — `cc_snippet(name = "a-basics")`.

- [ ] **Step 6: b-advanced/code.cpp**
```cpp
#include <iostream>
#include <string>

struct Account {
    std::string owner;
    // Returning a reference to a member is fine: it lives as long as the Account.
    const std::string& name() const { return owner; }
};

// A const& parameter binds the argument without copying it.
std::size_t length_of(const std::string& s) { return s.size(); }

int main() {
    Account a{"Alice"};
    const std::string& n = a.name();         // no copy: n aliases a.owner
    std::cout << "name = " << n << '\n';      // Alice

    // Binding a temporary to a const& extends its lifetime to the reference's scope.
    const std::string& tmp = std::string("Bob") + "!";
    std::cout << "tmp  = " << tmp << '\n';    // Bob!

    std::cout << "len  = " << length_of("Charlie") << '\n';  // 7
    return 0;
}
```

- [ ] **Step 7: b-advanced/notes.md** — objective "read the safe, idiomatic reference patterns: `const&` params, lifetime extension of a temporary, and returning a reference to a member." Key points: `length_of` takes `const std::string&` so no copy; `const std::string& tmp = <temporary>` is valid — lifetime is extended; `Account::name()` returns a reference into the live object (contrast with the d-bugs case, which returns a reference to a *local*). Try: expected `name = Alice`, `tmp = Bob!`, `len = 7`.

- [ ] **Step 8: b-advanced/BUILD.bazel** — `cc_snippet(name = "b-advanced")`.

- [ ] **Step 9: c-smells/code.cpp**
```cpp
#include <iostream>

// Smell: a pointer parameter that must never be null and is always dereferenced.
void deposit(int* account, int amount) {
    *account += amount;   // nothing stops a null argument; UB if it is null
}

// Better: a reference says "required, present" in the type itself.
void deposit_ref(int& account, int amount) {
    account += amount;
}

int main() {
    int balance = 100;
    deposit(&balance, 50);          // caller must remember & and that null is illegal
    std::cout << "balance = " << balance << '\n';   // 150
    deposit_ref(balance, 25);       // no &, cannot pass null
    std::cout << "balance = " << balance << '\n';   // 175
    return 0;
}
```

- [ ] **Step 10: c-smells/notes.md** — the smell: a pointer parameter that is mandatory and always dereferenced; the type permits null even though null is illegal, pushing the contract onto a comment. The better way: take `int&` — the type now states "must refer to a real object", and callers drop the `&`. Try: expected `balance = 150`, `balance = 175`.

- [ ] **Step 11: c-smells/BUILD.bazel** — `cc_snippet(name = "c-smells")`.

- [ ] **Step 12: concept.html** — clone 02 shell; title "References vs pointers". Sections: (1) Axiom — "A reference is a name for an existing object; a pointer is an object that holds an address." (2) the three differences: binding-once vs reseatable, never-null vs nullable, no-arithmetic vs arithmetic. (3) lifetime: const& extends a temporary; returning a reference to a local does not (forward-link to the d-bugs lesson). (4) a comparison table. Mermaid source:
```
graph TD
  V["int x = 10"]
  R["int& r = x  (alias, fixed)"] --> V
  P["int* p = &x (reseatable)"] -->|points at| V
  P -->|"p = &y"| Y["int y"]
  N["int* np = nullptr (may be null)"]
```

- [ ] **Step 13: Update cpp/snippets/index.md** — replace the existing row
`| 01-syntax | 0001-dangling-reference-return | d-bugs | 2 | correctness, error-and-side-effects | dangling-reference-return |`
with the concept renamed, and add three buckets:
```
| 01-syntax | 0002-references-vs-pointers | a-basics | 1 | clarity | reference-alias-vs-pointer |
| 01-syntax | 0002-references-vs-pointers | b-advanced | 2 | performance, clarity | const-ref-and-lifetime |
| 01-syntax | 0002-references-vs-pointers | c-smells | 2 | clarity | pointer-where-reference-fits |
| 01-syntax | 0002-references-vs-pointers | d-bugs | 2 | correctness, error-and-side-effects | dangling-reference-return |
```

- [ ] **Step 14: Verify build + run**
Run: `bazel build //cpp/snippets/01-syntax/0002-references-vs-pointers/...`  → 4 targets build.
`a-basics` → `x = 20 ... np is null: 1`; `b-advanced` → `name = Alice / tmp = Bob! / len = 7`; `c-smells` → `balance = 150 / balance = 175`. For `d-bugs:0002-references-vs-pointers` (the migrated dangling-ref snippet), only confirm it **builds and runs** — its output is undefined behavior, so do not pin an expected string; the hidden `answer.md` already documents this. Record whatever it actually prints in the commit/PR notes if useful.

- [ ] **Step 15: No-leak check**
Run: `grep -rniE "dangling|bug|flaw|wrong|broken" cpp/snippets/01-syntax/0002-references-vs-pointers/{a-basics,b-advanced}/`
Expected: no output.

- [ ] **Step 16: Commit**
```bash
git add cpp/snippets/01-syntax/0002-references-vs-pointers cpp/snippets/index.md
git commit -m "feat(concept): expand 01-syntax/0002-references-vs-pointers to 4 buckets + concept.html"
```

---

## Task 3: Concept 0003 — const-constexpr

**Files (all Create under `cpp/snippets/01-syntax/0003-const-constexpr/`):** `concept.html`, `a-basics/*`, `b-advanced/*`, `c-smells/*`, `d-bugs/*`; Modify `index.md`.

- [ ] **Step 1: a-basics/code.cpp**
```cpp
#include <iostream>

struct Price {
    int ticks;
    int value() const { return ticks; }   // const member fn: cannot modify *this
};

int main() {
    const int limit = 100;     // a const object: cannot be reassigned
    std::cout << "limit = " << limit << '\n';   // 100

    int a = 1, b = 2;
    const int* pc = &a;        // pointer TO const: *pc is read-only; pc may move
    pc = &b;                   // ok: reseat the pointer
    std::cout << "*pc = " << *pc << '\n';        // 2

    int* const cp = &a;        // const pointer: cp is fixed; *cp is writable
    *cp = 7;                   // ok: write through it
    std::cout << "a = " << a << '\n';            // 7

    Price p{5};
    std::cout << "value = " << p.value() << '\n';// 5
    return 0;
}
```

- [ ] **Step 2: a-basics/notes.md** — objective "read where `const` binds: const objects, pointer-to-const vs const-pointer, and const member functions." Key points: `const int* pc` = the pointee is const (reseat ok, write not); `int* const cp` = the pointer is const (write ok, reseat not); `value() const` promises not to modify the object. Try: expected `limit = 100`, `*pc = 2`, `a = 7`, `value = 5`.

- [ ] **Step 3: a-basics/BUILD.bazel** — `cc_snippet(name = "a-basics")`.

- [ ] **Step 4: b-advanced/code.cpp**
```cpp
#include <iostream>
#include <array>

// constexpr: may be evaluated at compile time (or run time).
constexpr int square(int n) { return n * n; }

// consteval: MUST be evaluated at compile time (an immediate function).
consteval int cube(int n) { return n * n * n; }

// constinit: guarantees this static is initialized at compile time
// (rules out the static-initialization-order problem).
constinit int g_start = square(4);   // 16, at compile time

int main() {
    constexpr int s = square(5);          // 25, at compile time
    std::array<int, square(3)> arr{};     // size 9 — needs a compile-time value
    constexpr int c = cube(2);            // 8, forced at compile time

    std::cout << "s        = " << s << '\n';            // 25
    std::cout << "arr.size = " << arr.size() << '\n';   // 9
    std::cout << "c        = " << c << '\n';            // 8
    std::cout << "g_start  = " << g_start << '\n';      // 16
    return 0;
}
```

- [ ] **Step 5: b-advanced/notes.md** — objective "tell apart `constexpr` (may run at compile time), `consteval` (must), and `constinit` (compile-time static init)." Key points: `square(3)` as an array size proves compile-time eval; `cube` is `consteval` so a runtime argument would fail to compile; `constinit` fixes init-order, it does not make the variable const. Try: expected `s = 25`, `arr.size = 9`, `c = 8`, `g_start = 16`.

- [ ] **Step 6: b-advanced/BUILD.bazel** — `cc_snippet(name = "b-advanced")`.

- [ ] **Step 7: c-smells/code.cpp**
```cpp
#include <iostream>

// Smell 1: top-level const on a by-value parameter. It only affects the body;
// to every caller the signature reads identically, so it is noise in the API.
int doubler(const int n) { return n * 2; }

// Smell 2: a macro constant has no type and ignores scope (pure text substitution).
#define MAX_QTY 1000
constexpr int kMaxQty = 1000;   // typed and scoped — prefer this

int main() {
    std::cout << "doubler(21) = " << doubler(21) << '\n';  // 42
    std::cout << "MAX_QTY     = " << MAX_QTY << '\n';       // 1000
    std::cout << "kMaxQty     = " << kMaxQty << '\n';       // 1000
    return 0;
}
```

- [ ] **Step 8: c-smells/notes.md** — smells: (1) top-level `const` on a by-value parameter adds nothing to the interface (callers can't see it; the copy is already theirs to ignore); (2) a `#define` constant has no type and no scope. Better way: drop the parameter `const` (or keep it only in the definition if you must, never the declaration), and replace macros with `constexpr`. Try: expected `doubler(21) = 42`, `MAX_QTY = 1000`, `kMaxQty = 1000`.

- [ ] **Step 9: c-smells/BUILD.bazel** — `cc_snippet(name = "c-smells")`.

- [ ] **Step 10: d-bugs/code.cpp**
```cpp
#include <iostream>

// Bump a "constant" limit at run time by casting away const.
int main() {
    const int base_limit = 100;          // a genuinely const object

    int* hack = const_cast<int*>(&base_limit);
    *hack = 250;                          // modifying a const object: undefined behavior

    // The compiler is free to have folded base_limit as 100 wherever it is read.
    std::cout << "base_limit = " << base_limit << '\n';  // may print 100
    std::cout << "*hack      = " << *hack << '\n';        // may print 250
    return 0;
}
```

- [ ] **Step 11: d-bugs/answer.md** — difficulty 3, lenses `[correctness]`, objective "recognize that `const_cast`-ing away const and writing to a truly-const object is undefined behavior." Correctness: writing through `hack` modifies a `const` object → UB; `base_limit` and `*hack` may disagree because the compiler can constant-fold `base_limit` to 100 while memory holds 250. Clarity: the cast hides an illegal mutation behind innocuous syntax. Performance: n/a. Error & side-effects: silent, build-/optimization-dependent divergence; no diagnostic without UBSan. Intended flaws: `const_cast` + write to a const object (correctness/UB). Suggested improvements: do not declare it `const` if it must change (use a mutable variable), or model the adjustable value explicitly; `const_cast` is only valid to remove const from an object that was not originally const.

- [ ] **Step 12: d-bugs/BUILD.bazel** — `cc_snippet(name = "0003-const-constexpr")`.

- [ ] **Step 13: concept.html** — clone 02 shell; title "const, constexpr, consteval, constinit". Sections: (1) Axiom — "`const` is about *immutability*; `constexpr`/`consteval` are about *when a value is computed*." (2) reading const position: ptr-to-const vs const-ptr (east/west `const`). (3) the compile-time family with a when-evaluated table (constexpr=maybe, consteval=must, constinit=compile-time init but mutable). (4) the `const_cast` UB warning. Mermaid source:
```
graph TD
  C["const int x"] -->|immutable| RO["read-only object"]
  PC["const int* p"] -->|pointee const| RO
  CP["int* const p"] -->|pointer const| FIX["fixed address, writable pointee"]
  CE["constexpr"] --> MAYBE["compile time if it can"]
  CV["consteval"] --> MUST["compile time, always"]
  CI["constinit"] --> INIT["static init at compile time (still mutable)"]
```

- [ ] **Step 14: Update index.md** — add:
```
| 01-syntax | 0003-const-constexpr | a-basics | 1 | clarity | const-and-pointer-constness |
| 01-syntax | 0003-const-constexpr | b-advanced | 2 | performance, clarity | constexpr-consteval-constinit |
| 01-syntax | 0003-const-constexpr | c-smells | 2 | clarity | top-level-const-and-macro |
| 01-syntax | 0003-const-constexpr | d-bugs | 3 | correctness | const-cast-write-ub |
```

- [ ] **Step 15: Verify build + run**
`bazel build //cpp/snippets/01-syntax/0003-const-constexpr/...` → 4 targets build.
`a-basics` → `limit = 100 / *pc = 2 / a = 7 / value = 5`; `b-advanced` → `s = 25 / arr.size = 9 / c = 8 / g_start = 16`; `c-smells` → `doubler(21) = 42 / MAX_QTY = 1000 / kMaxQty = 1000`; `d-bugs:0003-const-constexpr` → runs (output may vary; UB).

- [ ] **Step 16: No-leak check**
Run: `grep -rniE "bug|flaw|wrong|broken|undefined|ub\b" cpp/snippets/01-syntax/0003-const-constexpr/{a-basics,b-advanced}/`
Expected: no output.

- [ ] **Step 17: Commit**
```bash
git add cpp/snippets/01-syntax/0003-const-constexpr cpp/snippets/index.md
git commit -m "feat(concept): add 01-syntax/0003-const-constexpr (4 buckets + concept.html)"
```

---

## Task 4: Concept 0004 — value-categories

**Files (all Create under `cpp/snippets/01-syntax/0004-value-categories/`):** `concept.html`, `a-basics/*`, `b-advanced/*`, `c-smells/*`, `d-bugs/*`; Modify `index.md`.

- [ ] **Step 1: a-basics/code.cpp**
```cpp
#include <iostream>

int make() { return 42; }   // the call expression is a prvalue (a pure value)

int main() {
    int x = 10;             // x is an lvalue: it has a name and an address
    int* px = &x;           // you can take the address of an lvalue
    std::cout << "*px = " << *px << '\n';   // 10

    // &make();             // would NOT compile: a prvalue has no address
    const int& r = make();  // a temporary binds to const& (lifetime extended)
    std::cout << "r   = " << r << '\n';     // 42

    const int& r2 = x + 5;  // x + 5 is also a prvalue
    std::cout << "r2  = " << r2 << '\n';    // 15
    return 0;
}
```

- [ ] **Step 2: a-basics/notes.md** — objective "tell an lvalue (named, addressable) from a prvalue (a pure temporary value)." Key points: `x` is an lvalue, `&x` is legal; `make()` and `x + 5` are prvalues, `&make()` is not legal; a prvalue binds to `const&` with lifetime extension. Try: expected `*px = 10`, `r = 42`, `r2 = 15`.

- [ ] **Step 3: a-basics/BUILD.bazel** — `cc_snippet(name = "a-basics")`.

- [ ] **Step 4: b-advanced/code.cpp**
```cpp
#include <iostream>
#include <string>

void sink(const std::string&) { std::cout << "copy-path (const&)\n"; }
void sink(std::string&&)      { std::cout << "move-path (&&)\n"; }

int main() {
    std::string s = "hello";

    sink(s);                    // s is an lvalue   -> const& overload (copy-path)
    sink(std::string("tmp"));   // a prvalue temp   -> && overload   (move-path)
    sink(std::move(s));         // std::move makes s an xvalue -> && overload

    std::string&& rr = std::string("bound");  // rvalue ref binds a temporary
    std::cout << "rr = " << rr << '\n';        // bound
    return 0;
}
```

- [ ] **Step 5: b-advanced/notes.md** — objective "predict which overload an argument binds to, and what `std::move` does to a value category." Key points: an lvalue picks `const&`; a temporary (prvalue) and an `std::move`'d lvalue (xvalue) pick `&&`; `std::move` only *casts* the category — it moves nothing by itself. This is reading-level; writing a move constructor is 04-advanced-cpp. Try: expected stdout exactly:
```
copy-path (const&)
move-path (&&)
move-path (&&)
rr = bound
```

- [ ] **Step 6: b-advanced/BUILD.bazel** — `cc_snippet(name = "b-advanced")`.

- [ ] **Step 7: c-smells/code.cpp**
```cpp
#include <iostream>
#include <string>

// A plain rvalue-reference parameter on a NON-template function.
// It is not a forwarding reference; it only accepts rvalues.
void take(std::string&& s) { std::cout << "took: " << s << '\n'; }

int main() {
    const std::string name = "Dana";

    // Smell: std::move on a const object. It yields a const xvalue, which binds
    // to the const& copy overload of the constructor — so this COPIES, not moves.
    std::string copy = std::move(name);
    std::cout << "copy = " << copy << '\n';   // Dana
    std::cout << "name = " << name << '\n';   // Dana (unchanged: it was copied)

    take(std::string("temp"));   // must be an rvalue; take(name) would not compile
    return 0;
}
```

- [ ] **Step 8: c-smells/notes.md** — smells: (1) `std::move` on a `const` object does not move — the result still copies, so the `move` reads as an optimization that silently isn't one; (2) a `std::string&&` parameter on a non-template looks like a forwarding reference but only takes rvalues. Keep this at **reading level**: state *that* it copies and *how to spot it* (the object is `const`), but do NOT explain the move-constructor / overload-resolution mechanism — that "why" belongs to 04-advanced-cpp. Better way: don't `std::move` const values; use a forwarding reference (`template<class T> void f(T&&)`) only inside templates. Try: expected `copy = Dana`, `name = Dana`, `took: temp`.

- [ ] **Step 9: c-smells/BUILD.bazel** — `cc_snippet(name = "c-smells")`.

- [ ] **Step 10: d-bugs/code.cpp**
```cpp
#include <iostream>
#include <string>
#include <vector>

// Queue a message, then log how many bytes were queued.
int main() {
    std::string payload = "ORDER:AAPL:100";   // 14 bytes
    std::vector<std::string> outbox;

    outbox.push_back(std::move(payload));      // payload is moved-from here

    // Reading payload after moving from it: the object is valid but its value
    // is unspecified (commonly empty). The byte count logged is not reliable.
    std::cout << "queued " << payload.size() << " bytes\n";  // often 0, not 14
    std::cout << "stored: " << outbox.back() << '\n';        // ORDER:AAPL:100
    return 0;
}
```

- [ ] **Step 11: d-bugs/answer.md** — difficulty 3, lenses `[correctness]`, objective "recognize use of a moved-from object." Correctness: after `std::move(payload)` into the vector, `payload` is in a valid-but-unspecified state; `payload.size()` is not guaranteed to be 14 (libstdc++ typically leaves it empty → logs 0), so the byte count is wrong. Clarity: the move and the later read sit two lines apart, easy to miss. Performance: the move itself is correct and cheap; the bug is reading afterward. Error & side-effects: silent — no crash, value just wrong. Intended flaws: read of a moved-from object (correctness). Suggested improvements: capture `payload.size()` *before* the move, or don't move if the value is still needed.

- [ ] **Step 12: d-bugs/BUILD.bazel** — `cc_snippet(name = "0004-value-categories")`.

- [ ] **Step 13: concept.html** — clone 02 shell; title "Value categories: lvalue, xvalue, prvalue". Sections: (1) Axiom — "Every expression has a type and a value category; the category decides what can bind to it." (2) the taxonomy (glvalue = lvalue ∪ xvalue; rvalue = xvalue ∪ prvalue). (3) binding rules: lvalue→`&`/`const&`; prvalue & xvalue→`&&`/`const&`; what `std::move` does (lvalue→xvalue cast). (4) a table: expression → category → what it binds. Mermaid source:
```
graph TD
  E["expression"] --> G["glvalue"]
  E --> R["rvalue"]
  G --> L["lvalue (named, addressable)"]
  G --> X["xvalue (expiring: std::move(x))"]
  R --> X
  R --> P["prvalue (pure temporary: f(), a+b)"]
  L -->|binds| LR["T& / const T&"]
  X -->|binds| RR["T&& / const T&"]
  P -->|binds| RR
```

- [ ] **Step 14: Update index.md** — add:
```
| 01-syntax | 0004-value-categories | a-basics | 2 | clarity | lvalue-vs-prvalue-binding |
| 01-syntax | 0004-value-categories | b-advanced | 3 | clarity, performance | overload-const-ref-vs-rvalue |
| 01-syntax | 0004-value-categories | c-smells | 2 | performance | move-on-const-copies |
| 01-syntax | 0004-value-categories | d-bugs | 3 | correctness | use-after-move |
```

- [ ] **Step 15: Verify build + run**
`bazel build //cpp/snippets/01-syntax/0004-value-categories/...` → 4 targets build.
`a-basics` → `*px = 10 / r = 42 / r2 = 15`; `b-advanced` → the 4-line copy/move/move/rr output above; `c-smells` → `copy = Dana / name = Dana / took: temp`; `d-bugs:0004-value-categories` → `queued 0 bytes` then `stored: ORDER:AAPL:100` (size may vary by stdlib; note in answer).

- [ ] **Step 16: No-leak check**
Run: `grep -rniE "bug|flaw|wrong|broken|moved-from|use-after" cpp/snippets/01-syntax/0004-value-categories/{a-basics,b-advanced}/`
Expected: no output.

- [ ] **Step 17: Commit**
```bash
git add cpp/snippets/01-syntax/0004-value-categories cpp/snippets/index.md
git commit -m "feat(concept): add 01-syntax/0004-value-categories (4 buckets + concept.html)"
```

---

## Task 5: Final verification

- [ ] **Step 1: Whole build green**
Run: `bazel build //...`
Expected: success; the new 01-syntax targets are included (16 new bucket targets: 4 concepts × 4 buckets, minus the pre-existing migrated d-bugs = 15 net new).

- [ ] **Step 2: Confirm count**
Run: `bazel query 'kind(cc_binary, //cpp/snippets/01-syntax/...)' | sort`
Expected: 16 targets (a/b/c/d for each of the 4 concepts).

- [ ] **Step 3: Offline-Mermaid check on all four concept.html**
Run: `grep -L "../../vendor/mermaid.min.js" cpp/snippets/01-syntax/*/concept.html`
Expected: no output (every concept.html references the vendored offline Mermaid; none use a CDN URL).
Also: `grep -rn "https://cdn" cpp/snippets/01-syntax/*/concept.html` → no output.

- [ ] **Step 4: No-leak sweep across the topic**
Run: `grep -rniE "answer|intended flaw|d-bugs" cpp/snippets/01-syntax/*/{a-basics,b-advanced,c-smells}/`
Expected: no output (no answer/flaw content leaked into visible buckets).

- [ ] **Step 5: Confirm index rows**
Run: `grep -c "01-syntax" cpp/snippets/index.md`
Expected: 16 (4 buckets × 4 concepts).

- [ ] **Step 6: Smoke the learning path** — manually open one concept.html in a browser and confirm the Mermaid diagram renders and the Axiom styling matches 02 (paper background, indigo accent, serif headings, no emoji).

---

## Self-Review (completed by plan author)

- **Spec coverage:** all four concepts (declaration-grammar, references-vs-pointers, const-constexpr, value-categories) each get concept.html + a/b/c/d; the 0002 migration is Task 2 Steps 1–2; per-concept commits and index/README updates are present; offline-Mermaid and no-leak checks are in Tasks 1–5. ✓
- **Placeholder scan:** every code step has complete `code.cpp`; notes/answer steps state the actual objective, key points, smell/flaws, and expected stdout; no TBD/TODO. ✓
- **Naming consistency:** a/b/c BUILD targets are `a-basics`/`b-advanced`/`c-smells`; each d-bugs target is its concept slug (`0001-declaration-grammar`, `0002-references-vs-pointers`, `0003-const-constexpr`, `0004-value-categories`); index rows use those exact slugs. ✓
- **Build-green guarantee:** all `code.cpp` compile and run; the two UB snippets (const-cast write, dangling-ref) and the unspecified-value snippet (use-after-move) still compile and run — their outputs are documented as may-vary, never build breaks. ✓
