# a-basics: const and pointer-constness
- concept: 01-syntax / const-constexpr
- bucket: a-basics
- learning-objective: read where `const` binds: const objects, pointer-to-const vs const-pointer, and const member functions.

## What the code does
Declares a `const int` (immutable value), then contrasts `const int*` (pointer
to const: the pointee is read-only, the pointer itself is re-seatable) with
`int* const` (const pointer: the pointer address is fixed, but the pointee is
writable). A `Price::value() const` member function shows that the `const`
qualifier on a member function means the function cannot modify `*this`.

## Key points to observe when you run it
- `const int limit` — the variable itself cannot be reassigned; any attempt to
  write `limit = 42` is a compile error.
- `const int* pc` — the pointee is const (writing `*pc = 9` would not compile),
  but `pc` itself can be reseated with `pc = &b`. Reading right-to-left from the
  identifier: "pc is a pointer to const int".
- `int* const cp` — the pointer address is const (reseat would not compile), but
  `*cp = 7` is fine because the pointee is not const. Reading right-to-left:
  "cp is a const pointer to int".
- `value() const` — the trailing `const` is part of the function's type; within
  the body `this` is a `const Price*`, so member variables may not be modified.

## Try
- `bazel run //cpp/snippets/01-syntax/0003-const-constexpr/a-basics:a-basics`
- Expected: `limit = 100`, `*pc = 2`, `a = 7`, `value = 5`.
