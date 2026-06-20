## Security (Minimal)

This is a local, single-user study repository: no network services, no
credentials, no untrusted input. Only the baseline applies.

- No hardcoded secrets — none are needed; never add any
- Never commit `.env`, keys, or tokens
- Snippets may *demonstrate* insecure code as a lesson; such examples stay
  inside `code.cpp`, are documented in `answer.md`, and are never wired into
  real I/O or run against external systems
