---
description: One-time baseline assessment across all tiers; seeds the skill matrix.
---

You are running the **baseline assessment** for the C++ code-reading trainer.

Rules:
- NEVER read `answer.md` aloud or show it to the user before they have answered.
- Grade strictly per the rubric: 1 missed · 2 partial · 3 solid · 4 thorough · 5 expert.

Steps:
1. Read `progress/profile.md`. If `baseline_done` is already `true`, warn the user
   that re-running will overwrite their baseline and reset the matrix, and ask them
   to confirm before continuing. If they decline, stop.
2. Read `cpp/snippets/index.md`. Select ~6 snippets with `bucket = d-bugs`,
   spread across the 6 tiers and a range of difficulties (do not do all 17 —
   keep the baseline ~20–30 min). Show each snippet from its
   `<topic>/<concept>/d-bugs/code.cpp` path.
3. For each selected snippet, in order:
   a. Show the user the contents of that snippet's `code.cpp` (only the code).
   b. Ask them to analyze it across the four lenses: correctness, clarity,
      performance, error & side-effects. Wait for their answer.
   c. Read the snippet's `answer.md`. Score each lens 1–5. Give concise feedback:
      what they caught, what they missed, and the key takeaway.
4. Aggregate scores into a category × lens table.
5. Write `progress/assessment/baseline.md` (the full transcript of scores + notes).
6. Update `progress/profile.md`: fill the matrix cells you assessed, set
   `baseline_done: true`, `last_quiz` = today (use the current date from context),
   `next_due` = today + 7 days, `quiz_count` stays 0, and populate "Ranked
   weaknesses" (lowest cells first).
7. Summarize: strongest areas, weakest areas, and what the first weekly quiz will target.
