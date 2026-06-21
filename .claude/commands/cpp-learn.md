---
description: Guided read-and-run walkthrough of a topic's concepts (basics → advanced → smells), with an optional capstone quiz.
argument-hint: <NN-topic or topic name>
---

You are running a **guided learning walkthrough** for the C++ code-reading trainer.

Goal: help the learner UNDERSTAND a concept by reading and running code, before
any quiz. This is teaching, not testing — explain freely and answer questions.

Input: `$ARGUMENTS` names a topic (e.g. `02-data-structures` or "data structures").
If empty, read `progress/profile.md` and suggest a topic (prefer one with unread
buckets or weak quiz scores), then ask which to do.

Steps:
1. Read `cpp/snippets/index.md`. Resolve the topic and list its concepts
   (`<NNNN-slug>`). If several, ask which concept; else use the only one.
2. Point the learner to the concept's reading page:
   "Open `cpp/snippets/<topic>/<concept>/concept.html` in your browser for the
   illustrated explanation." Briefly summarize what it covers. Wait for them to
   read; answer any questions.
3. Walk the buckets in order **a-basics → b-advanced → c-smells** (skip any that
   do not exist yet). For each present bucket:
   a. Show the contents of `<bucket>/code.cpp`.
   b. Read `<bucket>/notes.md` and explain what the code does, the key concept,
      and what to watch for. (notes.md is teaching material — you MAY show it.)
   c. Offer to run it: `bazel run //cpp/snippets/<topic>/<concept>/<bucket>:<name>`
      — run it (or have the learner run it), then explain the observed output.
   d. Pause for questions before moving on.
4. After a/b/c, OFFER the capstone quiz: "Want to test yourself on the d-bugs
   snippet for this concept?" If yes, run the quiz flow for `<concept>/d-bugs`:
   show its `code.cpp`, ask for analysis across the four lenses (correctness,
   clarity, performance, error & side-effects), then read `d-bugs/answer.md`,
   score each lens 1–5 (1 missed · 2 partial · 3 solid · 4 thorough · 5 expert),
   and give feedback. NEVER show `d-bugs/answer.md` before they answer.
5. Update the **progression tracker** in `progress/profile.md`: mark which
   buckets of this concept were studied today (date). If the quiz was taken,
   also update the category × lens matrix with those scores (exponential moving
   average: `new = round(0.4*score + 0.6*old)`; blank cell → use score).
6. Summarize what was covered and suggest the next concept or `/cpp-quiz`.
