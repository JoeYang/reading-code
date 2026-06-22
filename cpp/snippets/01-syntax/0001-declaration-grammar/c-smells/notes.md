# c-smells: multi-declarator pointer
- concept: 01-syntax / declaration-grammar
- bucket: c-smells
- learning-objective: recognize the multi-declarator pointer trap.

## The smell
`int* p = &a, q = b, val = c;` looks like it declares three pointers. It does
not. The `*` binds to the declarator, not to the type keyword: only `p` is an
`int*`. `q` and `val` are plain `int` variables initialized to the values of
`b` and `c`. A casual reader scanning left-to-right sees `int*` and assumes all
three names share that type — they do not.

## Why it matters
- The output confirms `q` and `val` print as integers, not pointer-sized values.
- In production code this pattern hides type mismatches. If `q` were later used
  as a pointer, the compiler would catch it — but the intent is already
  confused at the declaration.

## The better way
Declare one variable per line, and put `*` next to the name to signal it belongs
to the declarator, not the type:

```cpp
int *p  = &a;   // *p: p is a pointer
int  q  = b;    // q:  plain int
int  val = c;   // val: plain int
```

Or use `auto` to let the initializer determine the type unambiguously:

```cpp
auto p   = &a;   // deduced as int*
auto q   = b;    // deduced as int
auto val = c;    // deduced as int
```

## Try
- `bazel run //cpp/snippets/01-syntax/0001-declaration-grammar/c-smells:c-smells`
- Expected: *p = 1, q = 2, val = 3.
