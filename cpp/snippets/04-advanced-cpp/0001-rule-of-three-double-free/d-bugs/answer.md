# Rule-of-three violation causing double free
- category: 04-advanced-cpp
- difficulty: 3
- lenses-tested: [correctness, error-and-side-effects]
- learning-objective: Recognize that a class managing a raw resource must define (or delete) the copy constructor and copy-assignment operator, or risk multiple owners of the same pointer leading to a double free.

## Correctness
`Buffer` owns a heap allocation (`new int[n]`) and frees it in the destructor
(`delete[] data_`). Because no copy constructor is declared, the compiler
generates a memberwise copy that duplicates the pointer value. `print_buffer`
takes `Buffer` by value, so a copy is made: both the original `buf` and the
parameter `b` hold the same raw pointer.

When `print_buffer` returns, `b`'s destructor calls `delete[] data_`. When
`main` returns, `buf`'s destructor calls `delete[] data_` again on the same
address. This is undefined behavior — in practice it typically causes a
`SIGABRT` from `free()` detecting a corrupted heap, or silent memory corruption
that surfaces later.

## Clarity
The class looks self-contained and safe at first glance: it has a constructor
and a destructor with matching `new[]`/`delete[]`. The absence of copy
operations (and any `= delete` to make that explicit) is the trap. A reader
must notice what is *missing*, not what is present.

## Performance
Not the primary concern here. A correct deep-copy constructor would add an
allocation per copy, making pass-by-value expensive; the right fix for a
large buffer is to pass by `const Buffer&` and also define proper copy/move
semantics.

## Error & side-effects
The double-free is undefined behavior. The runtime effect depends on the
allocator:
- glibc: aborts with "double free or corruption".
- Some allocators silently corrupt their internal freelist, causing later
  allocations to return dangerously aliased memory.
No exception is thrown; the failure mode is a hard crash or silent corruption.
AddressSanitizer will flag the second `delete[]` as "heap-use-after-free".

## Intended flaws
- [correctness] Missing copy constructor and copy-assignment operator: the compiler-generated memberwise copy duplicates the raw pointer, creating two owners.
- [error-and-side-effects] Double free on the same pointer when both the copy (parameter `b`) and the original (`buf`) are destroyed; causes abort or silent heap corruption.

## Suggested improvements
- Follow the Rule of Three: define a copy constructor performing a deep copy
  (`new int[size_]` + `std::copy`), and a copy-assignment operator (copy-and-swap).
- Or follow the Rule of Five and also define move constructor / move-assignment.
- Or use the Rule of Zero: replace raw `int*` with `std::unique_ptr<int[]>`,
  which automatically prevents copying and supports efficient moves.
- If copying should be disallowed, declare `Buffer(const Buffer&) = delete;`
  and `Buffer& operator=(const Buffer&) = delete;` to get a clear compile error
  instead of a runtime crash.
