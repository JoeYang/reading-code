# Multi-declarator pointer — lost update
- category: 01-syntax
- difficulty: 2
- lenses-tested: [correctness, clarity]
- learning-objective: spot that a leading `int*` does not make every name on the line a pointer.

## Correctness
`int* pbid = &bid, pask = ask;` declares `pbid` as `int*` (a pointer to `bid`)
and `pask` as a plain `int` initialized to the value of `ask` (102). The `*`
binds to the declarator, not to the type specifier, so `pask` is not a pointer.

`pask -= 1` decrements the local copy (now 101) and leaves `ask` unchanged at
102. The intent was to lower the ask price through a pointer, but no pointer
was ever created for `ask`. The program prints `ask = 102` instead of the
expected 101 — a silent wrong result with no crash.

## Clarity
The multi-declarator form on a single line with a leading `int*` strongly
implies to a reader that both `pbid` and `pask` are pointers. The comment
("alias one price") reinforces that mistaken reading. Nothing in the syntax
signals the type mismatch at a glance.

## Performance
Not applicable — the bug produces a wrong result before performance matters.

## Error & side-effects
The failure is silent: the compiler accepts the code without warning (the
initialization of `pask` from `ask` is well-formed), and the program runs
to completion without any diagnostic. Under typical optimisation levels `ask`
is never modified, so `ask = 102` will print consistently — giving false
confidence that the output is correct.

## Intended flaws
- [correctness] `int* pbid = &bid, pask = ask;` — only `pbid` is a pointer;
  `pask` is a plain `int` copy of `ask`. Decrementing `pask` never writes back
  to `ask`, so the ask price is never lowered.
- [clarity] The multi-declarator pointer declaration hides the type of `pask`
  and makes both names look like pointers to a reader.

## Suggested improvements
Declare one variable per line so each type is unambiguous:

```cpp
int *pbid = &bid;
int *pask = &ask;

*pbid -= 1;   // bid: 100 -> 99
*pask -= 1;   // ask: 102 -> 101
```
