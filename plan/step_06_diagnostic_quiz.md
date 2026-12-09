# Step 6 — Diagnostic Quiz, Conducting and Evaluation

**Attach with:** `00_MAIN_INSTRUCTIONS.md`, `structures.h`, all `.cpp` files so far
**Produces:** `quiz.cpp` (part 1)
**Depends on:** Steps 1–5

## Goal

Build the first quiz a student takes, present questions safely, and turn the answers into updated records and a heap.

## Functions

### `generateDiagnosticQuiz(topicID, quiz)`

- Includes only the topic's **unassessed** subtopics. On the first run, that is all of them.
- For each such subtopic and each level, select up to `DIAGNOSTIC_PER_LEVEL` (3) unattempted questions.
- If fewer are available, use what exists and print a note.
- Print the total number of questions, and return whether the quiz has any.

### `conductQuiz(quiz)`

For each question in the quiz:

1. Display it.
2. **Mark it as attempted now**, at the moment it is presented.
3. Get the answer:
   - **Test mode:** use the pattern for that subtopic and level (1 = always correct, 0 = always wrong, 2 = alternate: correct, wrong, correct, ...). A wrong answer is `(correct + 1) % 4`. Print the chosen letter with the tag "[test mode]".
   - **Normal mode:** call `readAnswer()`, which is implemented in Step 8.

### `evaluateQuiz(topicID, quiz)`

1. Compare each answer with the correct one, and print "Qn: Correct" or "Qn: Incorrect (correct answer: X)".
2. Print the number correct, the number incorrect, and the score as a percentage.
3. Group the results by subtopic and difficulty, using local `[MAX_SUBTOPICS][3]` arrays initialised to zero.
4. Call `updatePerformance` **only** for the levels that appeared in this quiz.
5. Call `recalculateTopicPriorities`.
6. If the heap is empty, call `createHeapByInsertion` (the first build); otherwise call `rebuildHeap`.
7. Print the performance report and the heap.

## Acceptance Checklist

- [ ] The first diagnostic for Data Structures has exactly 27 questions.
- [ ] Every presented question is marked as attempted.
- [ ] A level that is not in the quiz keeps its old history.
- [ ] After the first diagnostic, the heap is built by insertion and every insert check prints VALID.

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md, all files so far and this step file, write the first part of
quiz.cpp: generateDiagnosticQuiz, conductQuiz (with test mode) and evaluateQuiz.
Comment where questions are marked attempted and why only assessed levels are updated.
```
