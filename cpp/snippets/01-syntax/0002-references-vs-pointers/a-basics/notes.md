# a-basics: reference alias vs pointer
- concept: 01-syntax / references-vs-pointers
- bucket: a-basics
- learning-objective: contrast a reference (fixed alias, never null) with a pointer (reseatable, nullable).

## What the code does
Declares `r` as a reference alias of `x` and shows that writing through `r`
updates `x`. Declares `p` as a pointer to `x`, then reseats it to `y` to
demonstrate pointer reseating. Finally, declares `np` as a null pointer to show
that a pointer can be null while a reference cannot.

## Key points to observe when you run it
- `int& r = x` binds `r` permanently to `x`; writing `r = 20` writes `x`. The
  reference cannot be rebound to another variable later.
- `int* p = &x` stores the address of `x`. Unlike a reference, `p` can be
  reseated: `p = &y` makes it point to `y` instead.
- `*p = 99` writes through the pointer to `y`; `y` becomes 99.
- `int* np = nullptr` is valid — a pointer may hold no address. A reference
  must be bound to a real object at construction and can never be null.

## Try
- `bazel run //cpp/snippets/01-syntax/0002-references-vs-pointers/a-basics:a-basics`
- Expected: x = 20, *p = 20, *p = 5, y = 99, np is null: 1.
