# a-basics: lvalue vs prvalue
- concept: 01-syntax / value-categories
- bucket: a-basics
- learning-objective: tell an lvalue (named, addressable) from a prvalue (a pure temporary value).

## What the code does
Declares an `int x` and takes its address into `px`, demonstrating that named
variables are lvalues with a stable memory location. Then binds two prvalue
expressions — the return value of `make()` and the arithmetic result `x + 5` —
to `const` references, showing that a temporary can be extended in lifetime by
binding it to a `const&`.

## Key points to observe when you run it
- `int x = 10` — `x` is an lvalue: it has a name, persists beyond the current
  expression, and `&x` is legal.
- `int* px = &x` — taking the address of an lvalue is always legal; `px` holds
  the storage address of `x`.
- `&make()` (commented out) — `make()` is a prvalue (a temporary, pure value);
  prvalues have no storage address, so `&make()` would not compile.
- `const int& r = make()` — a prvalue (here, the return value `42`) can bind to
  a `const&`; the language extends the temporary's lifetime to match the
  reference's scope.
- `const int& r2 = x + 5` — an arithmetic expression like `x + 5` is also a
  prvalue; the same lifetime-extension rule applies.

## Try
- `bazel run //cpp/snippets/01-syntax/0004-value-categories/a-basics:a-basics`
- Expected: `*px = 10`, `r   = 42`, `r2  = 15`.
