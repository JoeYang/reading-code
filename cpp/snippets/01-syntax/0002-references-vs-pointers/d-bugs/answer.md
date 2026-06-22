# Dangling reference returned from a function
- category: 01-syntax
- difficulty: 2
- lenses-tested: [correctness, clarity, error-and-side-effects]
- learning-objective: Recognize that returning a reference to a local object is undefined behavior.

## Correctness
`make_greeting` returns `const std::string&` bound to `greeting`, a function-local
object destroyed when the function returns. Reading `g` in `main` is use of a
dangling reference — undefined behavior. It may "work" by luck on a given build.

## Clarity
Signature *looks* like a cheap no-copy accessor, which misleads the reader into
trusting the returned reference. The intent (return a freshly built string)
contradicts the return type.

## Performance
The (broken) attempt to avoid a copy is moot. Returning by value `std::string`
is correct and, with RVO / move, costs nothing extra here.

## Error & side-effects
No crash is guaranteed, so the bug is silent — the worst kind. No diagnostic
unless built with sanitizers (`-fsanitize=address`).

## Intended flaws
- [correctness] Returns reference to a local (`greeting`) → dangling reference / UB.
- [clarity] Return type implies a stable borrow that does not exist.

## Suggested improvements
- Return by value: `std::string make_greeting(const std::string& name)`.
- Or, if a borrow is truly intended, pass an output buffer or return a value the
  caller owns. Build with `-fsanitize=address,undefined` while developing.
