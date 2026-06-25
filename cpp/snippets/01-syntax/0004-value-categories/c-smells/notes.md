# c-smells: std::move on const and rvalue-only parameters
- concept: 01-syntax / value-categories
- bucket: c-smells
- learning-objective: recognize when `std::move` on a const object silently copies instead of moving, and spot a `&&` parameter that only accepts rvalues.

## The smells

### Smell 1 — `std::move` on a `const` object
`std::move(name)` where `name` is `const std::string` looks like an
optimization — it suggests the value will be moved rather than copied. But
`std::move` is only a cast to xvalue; if the object is `const`, the result is a
`const` xvalue. Applying `std::move` to a const object yields a const xvalue,
which cannot bind to the `&&` (move) overload — so the `const&` (copy) overload
is selected instead, and a full copy is made.

The tell: the object being passed to `std::move` is declared `const`. When you
see that, the `std::move` does nothing useful — `copy = name` and
`copy = std::move(name)` produce identical runtime behaviour, but the latter
reads as if it were an optimization.

### Smell 2 — `std::string&&` on a non-template function
`void take(std::string&& s)` is not a forwarding reference. Forwarding
references (`T&&` where `T` is a deduced template parameter) can bind to
anything. A concrete `std::string&&` parameter only accepts rvalues — `take(name)`
would not compile. This parameter type is occasionally intentional (the function
truly only makes sense for rvalues), but it is often written by someone who
confused it with a forwarding reference and does not realize it rejects lvalues.

## The better way
- Do not apply `std::move` to `const` values; the cast is harmless but
  misleading. If you want to avoid a copy, the object must not be `const`.
- Use a forwarding reference (`template<class T> void take(T&& s)`) only
  inside templates where `T` is deduced, and only when the function genuinely
  wants to accept both lvalues and rvalues. A plain `const std::string&`
  parameter accepts everything and signals read-only intent clearly.

## Try
- `bazel run //cpp/snippets/01-syntax/0004-value-categories/c-smells:c-smells`
- Expected: `copy = Dana`, `name = Dana`, `took: temp`.
