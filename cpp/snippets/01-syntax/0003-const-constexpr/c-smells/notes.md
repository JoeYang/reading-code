# c-smells: top-level const on by-value parameter and macro constants
- concept: 01-syntax / const-constexpr
- bucket: c-smells
- learning-objective: recognize that top-level `const` on a by-value parameter is invisible to callers, and that `#define` constants are untyped and unscoped.

## The smells

### Smell 1 — Top-level `const` on a by-value parameter
`int doubler(const int n)` qualifies the parameter `n`, which is a copy made
at the call site. The `const` only prevents the function body from reassigning
`n`; it has no effect on the caller. From the caller's perspective, the signature
is indistinguishable from `int doubler(int n)`. Many style guides therefore
prohibit `const` on by-value parameters in declarations (it is noise that adds
no contract guarantee). It is occasionally acceptable in the definition, where it
reminds the author not to accidentally rebind `n`, but it should never appear in
header file declarations.

### Smell 2 — `#define` constants
`#define MAX_QTY 1000` is a textual substitution performed by the preprocessor
before compilation. It has no type, no scope, and no namespace. It cannot be
inspected in a debugger by name. Name collisions are silently resolved by
whichever `#define` appeared last. The typed, scoped `constexpr int kMaxQty =
1000` is strictly preferable: it participates in overload resolution, respects
namespaces, appears in debug symbols, and can be used wherever a compile-time
constant expression is required.

## The better way
- Drop `const` from by-value parameter declarations (or at least never put it in
  a header); if you want to prevent rebinding inside the body, restrict it to the
  definition only.
- Replace all `#define` integer/float constants with `constexpr` variables in the
  appropriate namespace or class scope.

## Try
- `bazel run //cpp/snippets/01-syntax/0003-const-constexpr/c-smells:c-smells`
- Expected: `doubler(21) = 42`, `MAX_QTY = 1000`, `kMaxQty = 1000`.
