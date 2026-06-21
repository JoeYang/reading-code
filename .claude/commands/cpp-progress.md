---
description: Report the skill matrix, weaknesses, trend, and next-due date. No quiz.
---

You are reporting **progress** for the C++ code-reading trainer. Do not quiz.

Steps:
1. Read `progress/profile.md`. If it does not exist or `baseline_done` is false,
   tell the user to run `/cpp-assess` first and stop.
2. Print the category × lens matrix.
3. Print the ranked weaknesses (lowest cells first).
4. Print the **progression tracker**: for each topic, which concepts and which
   a/b/c buckets have been studied (from the progression section of profile.md),
   and how many concepts remain unread.
5. Show the trend: report `quiz_count` from `profile.md`, and (if any) the dates
   of the first and most recent files in `progress/sessions/`.
6. State `last_quiz` and `next_due`, and whether a quiz is currently due/overdue
   relative to today's date (from context).
7. Recommend what to focus on next.
