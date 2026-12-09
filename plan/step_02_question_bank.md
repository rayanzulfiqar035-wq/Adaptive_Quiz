# Step 2 — Sample Question Bank

**Attach with:** `00_MAIN_INSTRUCTIONS.md`, `structures.h`
**Produces:** `question_bank.cpp`
**Depends on:** Step 1

## Goal

Create the sample data in its own file, separate from the quiz logic, so that new topics and questions can be added later without touching any other file.

## Requirements

### Helper functions in this file

- `int addTopic(const string &name)`
  - Stores the topic at index `topicCount`.
  - Sets `id` = that index and `subtopicCount = 0`.
  - Returns the ID, or -1 if the array is full.
- `int addSubtopic(int topicID, const string &name)`
  - Checks that the topic ID is valid and that there is room, both in `subtopics[]` and in the topic's own list.
  - Sets `id` and `topicID`, and sets every level's `questionCount` to 0.
  - Appends the new ID to the topic's `subtopicIDs[]`.
  - Returns the ID, or -1 on any error.
- `void loadSampleData()`: creates all of the data below. It calls `addQuestion(...)`, which is implemented in Step 3.

### Data

- **Topic:** Data Structures
- **Subtopics:** Trees (ID 0), Graphs (ID 1), Hashing (ID 2)
- **8 Easy + 8 Medium + 8 Hard** questions per subtopic, which is **72** in total.

### Question quality rules

- Every question is technically correct, at introductory Data Structures level.
- Exactly four options, all different from each other.
- Exactly one correct option, recorded as an index from 0 to 3.
- Spread the correct answers across A, B, C and D. Do not always use the same letter.
- Hard questions should involve a short calculation or trace, such as a probing sequence, an AVL rotation, or rebuilding a tree from its traversals.
- Double-check every calculation question by working it out by hand.

## Acceptance Checklist

- [ ] There are 72 questions: 24 per subtopic and 8 per level.
- [ ] Every correct-answer index is between 0 and 3.
- [ ] The correct letters are reasonably spread across A, B, C and D.
- [ ] Every calculation question has been verified by hand.
- [ ] This file contains no quiz or heap logic.

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md, structures.h and this step file, write question_bank.cpp with
addTopic(), addSubtopic() and loadSampleData(). Create 72 MCQs (8 per difficulty for Trees,
Graphs and Hashing) following the quality rules. After writing, list every calculation-based
question with its worked answer so I can verify it.
```
