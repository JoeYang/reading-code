# b-advanced: constexpr, consteval, constinit
- concept: 01-syntax / const-constexpr
- bucket: b-advanced
- learning-objective: tell apart `constexpr` (may run at compile time), `consteval` (must), and `constinit` (compile-time static init).

## What the code does
Defines three functions/objects that demonstrate the three compile-time specifiers
introduced in C++11–C++20. `square` is `constexpr`: it may be evaluated at
compile time when the context demands it, or at run time otherwise. `cube` is
`consteval`: it is an *immediate function* and must always be evaluated at compile
time — passing a runtime variable would be a compile error. `g_start` is
`constinit`: the initializer is guaranteed to run at static-initialization time
(not lazily), eliminating the static-initialization-order hazard.

## Key points to observe when you run it
- `std::array<int, square(3)>` — the array size must be a compile-time constant.
  `square(3)` is accepted here only because `square` is `constexpr`. This is the
  clearest proof that the call was resolved at compile time.
- `constexpr int s = square(5)` — the `constexpr` on `s` forces compile-time
  evaluation of `square(5)`; the result `25` is embedded as a literal.
- `consteval int cube` — calling `cube` with a runtime argument would fail to
  compile. The `consteval` specifier turns *every* call site into a compile-time
  constant requirement.
- `constinit int g_start` — `constinit` does NOT make the variable const; it
  can be modified at runtime. It only guarantees the initializer is resolved
  before any dynamic initialization begins, eliminating init-order surprises
  across translation units.

## Try
- `bazel run //cpp/snippets/01-syntax/0003-const-constexpr/b-advanced:b-advanced`
- Expected: `s = 25`, `arr.size = 9`, `c = 8`, `g_start = 16`.
