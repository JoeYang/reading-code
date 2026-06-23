# b-advanced: function pointers, member pointers, type aliases
- concept: 01-syntax / declaration-grammar
- bucket: b-advanced
- learning-objective: read the hard declarators: function pointers, member pointers, and how `using` aliases and trailing return types make them legible.

## What the code does
Declares a raw function pointer `fp` to `add`, then aliases the same type as
`BinOp` for `op`. Demonstrates a trailing return type on `mul`. Declares a
pointer-to-data-member `pm` and applies it to an `Order` object with `.*`.

## Key points to observe when you run it
- `int (*fp)(int, int)` reads inside-out: `fp` is a pointer (`*fp`), to a
  function taking `(int, int)`, returning `int`. The parentheses around `*fp`
  are mandatory — without them `int *fp(int,int)` declares a function, not a
  pointer.
- `using BinOp = int (*)(int, int)` names the function-pointer type, making
  `BinOp op = &mul;` readable without the syntax noise.
- `auto mul(...) -> int` is a trailing return type — equivalent to `int mul(...)`;
  it exists so the return type can refer to parameter names.
- `int Order::* pm = &Order::qty` is a pointer to a data member of `Order`.
  It does not hold an address until bound to an object: `o.*pm` applies it.

## Try
- `bazel run //cpp/snippets/01-syntax/0001-declaration-grammar/b-advanced:b-advanced`
- Expected: fp(2,3) = 5, op(2,3) = 6, o.*pm = 100.
