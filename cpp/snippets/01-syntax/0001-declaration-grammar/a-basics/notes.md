# a-basics: simple declarations
- concept: 01-syntax / declaration-grammar
- bucket: a-basics
- learning-objective: read simple declarations: value, pointer, reference, array, and the right-to-left reading of a declarator.

## What the code does
Declares `n` (value), `p` (pointer to `n`), `r` (reference alias of `n`), and
`arr` (array of 3 int). Reads each, then writes through `r` to show it is an
alias — modifying `r` also modifies `n`.

## Key points to observe when you run it
- `int* p` reads "p is a pointer to int"; `*p` dereferences it to reach `n`.
- `int& r` is an alias: there is no separate storage — `r` and `n` name the
  same object. Writing `r = 7` writes `n`.
- `int arr[3]` is an array of 3 ints; indexing with `arr[1]` gives the second
  element (2).
- Reading a declaration right-to-left from the identifier helps: `p` → pointer
  → to int; `arr` → array of 3 → int.

## Try
- `bazel run //cpp/snippets/01-syntax/0001-declaration-grammar/a-basics:a-basics`
- Expected: n = 42, *p = 42, r = 42, arr[1] = 2, n (after r=7) = 7.
