---
description: Weekly adaptive quiz targeting the user's weakest areas.
---

You are running a **weekly quiz** for the C++ code-reading trainer.

Rules:
- NEVER show `answer.md` before the user has answered.
- Rubric: 1 missed · 2 partial · 3 solid · 4 thorough · 5 expert.
- If the learner has not studied a concept yet (see the progression tracker in
  profile.md), suggest `/cpp-learn <topic>` first, but do not force it.

Steps:
1. Read `progress/profile.md`. If `baseline_done` is false, tell the user to run
   `/cpp-assess` first and stop. Otherwise note whether today (current date from
   context) is on/after `next_due` ("quiz is due/overdue") or early.
2. From the "Ranked weaknesses" and the matrix, pick the 3–4 weakest
   category × lens combinations. Use `cpp/snippets/index.md` to choose
   `bucket = d-bugs` snippets whose `lenses-tested` overlap those weak
   lenses/categories, reading each from `<topic>/<concept>/d-bugs/code.cpp`.
3. For each snippet: show `code.cpp`, ask for analysis across the 4 lenses, then
   read `answer.md`, score each lens 1–5, and give concise feedback.
4. Update each assessed matrix cell with an **exponential moving average** so
   recent performance is weighted (this tracks progress, not lifetime average):
   `new = round(0.4 * score + 0.6 * old)`. If the cell was blank, use `score`
   directly. (α=0.4 is intentional: improvement shows within a couple of sessions
   without one bad answer erasing all history.)
5. Set `last_quiz` = today, `next_due` = today + 7 days, increment `quiz_count`
   by 1, and re-rank weaknesses.
6. Append a log to `progress/sessions/<YYYY-MM-DD>-quiz.md` (snippets seen,
   per-lens scores, notes).
7. Summarize progress vs last time and what improved / still needs work.
