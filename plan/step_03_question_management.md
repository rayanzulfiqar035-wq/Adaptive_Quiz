# Step 3 — Data Initialisation and Question Management

**Attach with:** `00_MAIN_INSTRUCTIONS.md`, `structures.h`, `question_bank.cpp`
**Produces:** `questions.cpp`
**Depends on:** Steps 1–2

## Goal

Store questions, put each one into its subtopic and difficulty level, and give the rest of the program safe ways to look questions up and select them without repeats.

## Functions

| Function | Behaviour |
|---|---|
| `levelName(level)` | Returns "Easy", "Medium" or "Hard". |
| `addQuestion(topicID, subtopicID, difficulty, text, a, b, c, d, correct)` | Rejects the question if the bank is full, an ID is invalid, the subtopic does not belong to the topic, the difficulty is not 0–2, or the correct index is not 0–3. Otherwise stores it at index `questionCount`, sets `id` to that index and `attempted = false`, and returns true or false. |
| `categorizeQuestions()` | Resets every level's `questionCount`, then copies each question's ID into `subtopics[sid].levels[d].questionIDs[]`, checking `MAX_Q_PER_LEVEL` before each write. This is Stage 1, step 4. |
| `findQuestionByID(id)` | O(1). Returns a pointer to the question, or `nullptr` if the ID is out of range. |
| `displayQuestion(id, number, total)` | Prints "Question n of N [Subtopic - Level]", the question text, and the options labelled A) to D). |
| `getQuestionsBySubtopic(sid, outIDs[], maxOut)` | Scans the whole bank (O(Q)) and copies out the matching IDs, never more than `maxOut`. |
| `countUnattempted(sid, level)` | Counts the questions at that level that have not been attempted. |
| `selectQuestions(sid, level, needed, quiz)` | Appends up to `needed` **unattempted** questions from that level to the quiz, never going past `MAX_QUIZ_SIZE`. Sets each answer slot to -1. Returns how many it picked. It does **not** mark the questions as attempted; that happens when each question is shown, in Step 6. |

## Rules

- A question already attempted in the current practice cycle must never be selected.
- Never write past the end of any array.

## Acceptance Checklist

- [ ] Invalid question data is rejected with a message.
- [ ] After categorising, every level holds 8 question IDs.
- [ ] `findQuestionByID(-1)` and `findQuestionByID(999)` both return `nullptr`.
- [ ] `selectQuestions` skips attempted questions and respects the quiz's size limit.
- [ ] The file compiles together with Steps 1–2 (use temporary stubs if needed).

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md, structures.h, question_bank.cpp and this step file, write
questions.cpp implementing every function in the table. Comment the attempt-tracking logic.
Explain why findQuestionByID is O(1).
```
