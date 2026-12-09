# Step 7 — Adaptive Quiz Generation

**Attach with:** `00_MAIN_INSTRUCTIONS.md`, `structures.h`, all `.cpp` files so far
**Produces:** `quiz.cpp` (part 2)
**Depends on:** Steps 1–6

## Goal

Use the heap to choose the weakest subtopics. Then, inside each one, give most of its questions to its weakest difficulty level.

## Functions

### `sortDifficultiesByPriority(subtopic, order[3])`

- Fills `order` with the three levels, highest priority first.
- An unassessed level ranks above everything (use a key of 101).
- Uses insertion sort with a strict "greater than, by more than `EPSILON`" test. Because it never swaps equal items, ties stay in the order Easy, Medium, Hard.

### `computeAllocation(needed, available[3], final[3])`

Both arrays are in the **sorted** order from the function above.

- **Targets:** second = `needed × 20 / 100`, third = the same, first = what remains. For 5 questions this gives 3 / 1 / 1.
- **Pass 1:** go through the sorted levels in order. Each one takes as much of its target (plus anything carried from earlier levels) as it has available, and carries the shortfall forward.
- **Pass 2:** if anything is still left over, give it to any level that has spare questions, in sorted order.
- Return the total number of questions that could be allocated.

### Internal helper `addAdaptiveQuestions(subtopicID, needed, quiz)`

1. Sort the levels and count the available questions at each one.
2. Compute the allocation.
3. If the total is 0, print that the subtopic has no questions left and was skipped, and return 0.
4. Print the plan, for example: "Plan for Graphs: Hard(100.00) x3, Medium(33.33) x1, Easy(0.00) x1".
5. Print a note for every level that had fewer questions than its target.
6. Select the questions.

### `generateAdaptiveQuiz(topicID, quiz)`

1. If the heap is empty, print a message and return false.
2. **Copy** the heap and work only on the copy.
3. Keep extracting from the copy, and verifying it after each extraction, while fewer than `MAX_SUBTOPICS_PER_QUIZ` subtopics have been used, the copy is not empty, and the quiz has fewer than `MAX_ADAPTIVE_QUESTIONS` questions.
4. Print each selected subtopic and its priority. A skipped (exhausted) subtopic does **not** use up one of the slots, so the next-weakest subtopic is taken instead.
5. If no questions could be added at all, tell the student to reset the practice cycle.

## Acceptance Checklist

- [ ] An allocation of 5 with 5 questions available at every level gives 3 / 1 / 1.
- [ ] Available {2, 5, 5} gives 2 / 2 / 1.
- [ ] Available {3, 1, 0} gives a total of 4.
- [ ] Available {0, 0, 0} gives a total of 0.
- [ ] Priorities E = 50, M = 50, H = 100 are ordered Hard, Easy, Medium.
- [ ] The real heap's size is the same after generating a quiz as before.
- [ ] No question is repeated within the practice cycle.

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md, all files so far and this step file, add sortDifficultiesByPriority,
computeAllocation, addAdaptiveQuestions and generateAdaptiveQuiz to quiz.cpp. Comment the
60/20/20 split and both redistribution passes. Show the allocation for available = {2,5,5}.
```
