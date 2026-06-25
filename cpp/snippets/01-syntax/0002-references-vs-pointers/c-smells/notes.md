# c-smells: pointer-where-reference-fits
- concept: 01-syntax / references-vs-pointers
- bucket: c-smells
- learning-objective: recognize a pointer parameter that is mandatory and always dereferenced, where a reference would make the contract explicit in the type.

## The smell
`deposit(int* account, int amount)` takes a pointer to the balance. The pointer
is immediately dereferenced and is never allowed to be null — but the type
`int*` does not say that. Nothing in the signature prevents the caller from
passing `nullptr`. The safety contract lives only in a comment, which can go
stale or be missed.

## Why it matters
- Every call site must pass `&balance` — the `&` is noise that signals "I know
  this is required, but the type doesn't say so."
- If a caller ever passes a null pointer, the deref is undefined behavior. The
  compiler and type system give no warning.
- A reader cannot tell from the signature alone whether `nullptr` is a
  meaningful sentinel or an outright error.

## The better way
Take `int&` instead. The type now states "must refer to a real object":
- The caller cannot pass null — it is a compile error to form a null reference.
- Call sites drop the `&` operator, reducing visual noise.
- The contract is in the type, not the comment.

`deposit_ref` below shows the cleaner form side-by-side.

## Try
- `bazel run //cpp/snippets/01-syntax/0002-references-vs-pointers/c-smells:c-smells`
- Expected: balance = 150, balance = 175.
