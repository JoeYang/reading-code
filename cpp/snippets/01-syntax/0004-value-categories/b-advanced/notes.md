# b-advanced: overload binding and std::move
- concept: 01-syntax / value-categories
- bucket: b-advanced
- learning-objective: predict which overload an argument binds to, and what `std::move` does to a value category.

## What the code does
Defines two overloads of `sink`: one taking `const std::string&` (the "copy
path") and one taking `std::string&&` (the "move path"). Calls `sink` with three
different arguments to show how value category determines which overload is
selected. Also binds a prvalue temporary to a named `std::string&&` reference
to show that a named rvalue reference is still an lvalue once bound.

## Key points to observe when you run it
- `sink(s)` — `s` is a named lvalue, so the compiler selects the `const&`
  overload; the copy-path fires.
- `sink(std::string("tmp"))` — a constructor call is a prvalue; prvalues bind to
  `&&`, so the move-path fires.
- `sink(std::move(s))` — `std::move` is a cast that changes `s`'s category from
  lvalue to xvalue (an "expiring" value); xvalues also bind to `&&`, so the
  move-path fires again. Note: `std::move` itself moves nothing — it only
  changes the category so that the `&&` overload can be selected. What happens
  to `s`'s contents depends on which overload (or constructor) is chosen.
- `std::string&& rr = std::string("bound")` — `rr` is a named variable, so
  once bound it is an lvalue; you can read through it normally, even though its
  type is "rvalue reference to string".

## Try
- `bazel run //cpp/snippets/01-syntax/0004-value-categories/b-advanced:b-advanced`
- Expected output (exactly, in order):
  ```
  copy-path (const&)
  move-path (&&)
  move-path (&&)
  rr = bound
  ```
