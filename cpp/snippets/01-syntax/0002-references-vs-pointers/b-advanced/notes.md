# b-advanced: const& params, lifetime extension, and member references
- concept: 01-syntax / references-vs-pointers
- bucket: b-advanced
- learning-objective: read the safe, idiomatic reference patterns: `const&` params, lifetime extension of a temporary, and returning a reference to a member.

## What the code does
Demonstrates three idiomatic reference patterns: (1) `Account::name()` returns a
`const std::string&` into the live object — no copy, safe as long as the Account
exists. (2) Binding a temporary to a `const std::string&` extends the
temporary's lifetime to the scope of the reference. (3) `length_of` accepts a
`const std::string&` so a string literal can be passed without an explicit copy.

## Key points to observe when you run it
- `a.name()` returns a reference into `a.owner`. The caller gets a direct alias
  into the struct — no string copy occurs.
- `const std::string& tmp = std::string("Bob") + "!"` — the temporary produced
  by the concatenation is kept alive until `tmp` goes out of scope. This is a
  language guarantee for `const&` bindings.
- `length_of("Charlie")` works because a string literal is implicitly converted
  to `std::string` and that temporary is bound to the `const std::string&`
  parameter; it lives for the duration of the call.

## Try
- `bazel run //cpp/snippets/01-syntax/0002-references-vs-pointers/b-advanced:b-advanced`
- Expected: name = Alice, tmp = Bob!, len = 7.
