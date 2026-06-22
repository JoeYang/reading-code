# const_cast write to a truly-const object
- category: 01-syntax
- difficulty: 3
- lenses-tested: [correctness]
- learning-objective: recognize that `const_cast`-ing away const and writing to a truly-const object is undefined behavior.

## Correctness
`base_limit` is declared `const int`, making it a truly-const object. Taking its
address, casting away `const` with `const_cast<int*>`, and then writing through
the resulting pointer (`*hack = 250`) is undefined behavior per the C++ standard
([dcl.type.cv]). The compiler is permitted to constant-fold `base_limit` to `100`
at every use site, so `std::cout << base_limit` may print `100` even after the
write, while `*hack` prints `250` — the two names can observe different values for
what is nominally the same object. On some targets the object may be placed in
read-only memory (`.rodata`), causing a hard fault at the write.

## Clarity
The cast hides an illegal mutation behind syntax that looks deliberate and
informed. A reader who does not recognise that the original object is truly const
(not just accessed through a const reference) may assume `const_cast` is
acceptable here — it is not.

## Performance
Not applicable to this snippet. The performance risk from constant-folding is
secondary to the correctness issue.

## Error & side-effects
The divergence between `base_limit` and `*hack` is silent in a typical release
build: no assertion fires, no exception is thrown, no diagnostic is emitted. The
output is implementation-defined and may appear correct on one platform/compiler
flag combination and crash or silently corrupt on another. Enabling UBSan
(`-fsanitize=undefined`) or running on a read-only-data segment would surface the
fault. There is no clean state to recover to once the write has occurred.

## Intended flaws
- [correctness] `const_cast` removes `const` from a pointer to a truly-const
  object (`base_limit`), and the code then writes through that pointer — this is
  undefined behavior. `const_cast` is only defined when the object being pointed
  at was not originally declared `const` (e.g., a `const` reference or pointer
  parameter that points to a mutable object).

## Suggested improvements
- If the value must change, do not declare it `const`: use a plain mutable
  variable (`int base_limit = 100;`) and modify it directly.
- `const_cast` is valid only to strip `const` from a pointer or reference whose
  underlying object was not originally const — for example, a `void func(const
  int& x)` where the caller passed a non-const `int`. Never use `const_cast` to
  mutate a variable declared `const`.
