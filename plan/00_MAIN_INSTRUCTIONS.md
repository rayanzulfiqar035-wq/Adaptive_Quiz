# Adaptive Quiz Generator Using a Custom Max Heap — Main Instructions

This is the master file. Read it once, and attach it (together with the step file) every time you work on a step. Each step has its own file with the full details. This file only gives the shared rules and the order of the steps.

---

## 1. Project Summary

You are building a console-based C++ application. It:

- organises multiple-choice questions as **Topic → Subtopic → Difficulty (Easy / Medium / Hard)**;
- measures a student's accuracy separately for every subtopic and difficulty level, over the **last two assessed quizzes**;
- turns that accuracy into a **priority** score (higher = weaker);
- uses a **hand-written, array-based Max Heap** to find the weakest subtopics;
- generates adaptive quizzes that focus on those weak subtopics and their weak difficulty levels.

---

## 2. Role and Tone for Whoever Implements a Step

You are an experienced C++ developer and DSA engineer. Your code must be simple enough for a 2nd- or 3rd-semester CS student to explain independently in a viva. Correctness and clarity matter more than cleverness.

---

## 3. Hard Constraints (apply to every step)

1. Use **C++17** or later.
2. Use **arrays and structures** for all main data organisation.
3. Implement the **Max Heap manually** with an array.
4. Do **not** use `priority_queue`, `multiset`, `map`, `vector`, or any other STL container for the core data or as a replacement for the heap. `std::string` is allowed.
5. **No database.** No file-based storage of student records is required, so records last for one run of the program.
6. **No GUI**: a console interface only.
7. Use **meaningful names** for variables and functions.
8. **Validate every user input**: menus, topic choice, and answers. Invalid input must be rejected and the user asked again.
9. **No out-of-bounds access.** Every write to a fixed-size array checks its limit first.
10. **Comment the important algorithmic operations**: heapify, the rolling window, the priority formulas and the allocation.
11. Do not add unnecessary advanced algorithms or libraries.
12. Keep `main()` short; put each responsibility in its own function.
13. Do not use the STL to sort anything that is graded (the difficulty ordering uses a hand-written insertion sort).

---

## 4. Fixed Design Decisions (amendments to the original idea)

Every step must follow these. They resolve gaps found while reviewing the idea.

| # | Decision |
|---|---|
| A1 | At most **2 subtopics** per adaptive quiz. The value is a configurable constant, so the heap actually chooses between the 3 subtopics. |
| A2 | **8 questions per difficulty per subtopic** (24 per subtopic). *Amended for the final build:* 4 topics x 3 subtopics = 12 subtopics, so **288 MCQs** in total (the original single-topic build had 72). |
| A3 | The heap holds **only the currently selected topic's** subtopics. |
| A4 | Cast to `double` before dividing in every accuracy calculation. |
| A5 | Two priorities are **equal** if they differ by less than `EPSILON = 1e-6`. When they are equal, the **smaller subtopic ID** wins. |
| A6 | Rolling window index convention: `[0]` = previous quiz, `[1]` = latest quiz. |
| A7 | An **unassessed** difficulty is ranked **first** when the three levels are ordered. It is never treated as priority 0. |
| A8 | Missing data is marked `NOT_ASSESSED = -1` and is never included in an average or inserted into the heap. |
| A9 | Adaptive selection extracts from a **copy** of the heap, so the real heap stays complete. |
| A10 | Every ID equals its array index (`question.id == index`), which makes lookups O(1). |
| A11 | `correctAnswer` is an `int` from 0 to 3. The user may type A–D (either case) or 1–4. |
| A12 | `isValidMaxHeap()` is checked after **every** insert, extraction and rebuild, and the result is printed. |
| A13 | A **test mode** answers automatically from a per-subtopic, per-difficulty pattern, so tests can be repeated. *Amended for the final build:* test mode and the self-test suite are **removed from the finished program**. They exist only in the archived development build (`archive_testing/`), which produced the test evidence in the documentation. |
| A14 | The first heap after the diagnostic is built by **repeated insertion**. Every later rebuild uses **bottom-up** `buildHeap`. |

---

## 5. Default Configuration Values

| Setting | Value |
|---|---|
| Diagnostic questions per level per subtopic | 3 |
| Subtopics per adaptive quiz | 2 |
| Questions per selected subtopic | 5 |
| Maximum questions per adaptive quiz | 15 |
| Distribution across the 3 levels, highest priority first | 60% / 20% / 20% (3 / 1 / 1 for 5 questions) |
| Tie order when ranking difficulty levels | Easy, then Medium, then Hard |
| History window | 2 quizzes |

---

## 6. Required Function Names

All of these must exist, each with one clear job:

- **Question management:** `addQuestion`, `displayQuestion`, `findQuestionByID`, `getQuestionsBySubtopic`
- **Quiz management:** `generateDiagnosticQuiz`, `generateAdaptiveQuiz`, `conductQuiz`, `evaluateQuiz`
- **Performance management:** `updatePerformance`, `calculateDifficultyPriority`, `calculateSubtopicPriority`, `displayPerformanceReport`
- **Heap management:** `insertHeap`, `extractMax`, `heapifyUp`, `heapifyDown`, `buildHeap`, `rebuildHeap`, `displayHeap`
- **Application management:** `initializeData`, `selectTopic`, `resetPracticeCycle`, `mainMenu`

---

## 7. Planned File Layout

```
structures.h        constants, structures, global declarations, prototypes
question_bank.cpp   4 topics, 12 subtopics and 288 MCQs (separate from logic)
questions.cpp       question management and selection
performance.cpp     rolling records, priorities, report
heap.cpp            custom Max Heap
quiz.cpp            diagnostic, adaptive, conduct, evaluate
main.cpp            global data, input validation, menus, main()
selftest.cpp        automated checks (development build only: archived, not in the final program)
DOCUMENTATION.md    final write-up
```

Compile command: `g++ -std=c++17 -Wall *.cpp -o adaptive_quiz`

---

## 8. General Working Instructions

1. Do the steps **in order**. Each step builds on the files from earlier steps.
2. For each step, give the implementer: **this main file + that step's file + all files produced so far**.
3. Before writing any code in a step, briefly restate what the step will produce and confirm that it is consistent with `structures.h`.
4. After each step that produces code, **compile it**. Fix every error and warning before moving on.
5. Do not change a decision in Section 4 without updating this file first.
6. Do not rename the required functions in Section 6.
7. Each step ends with its own acceptance checklist. Every item must be ticked before you start the next step.
8. Once you receive the university's assignment requirements document, check it against this plan before Step 1. If anything conflicts, the university document wins: update Sections 3–5 here accordingly.

---

## 9. Steps

| Step | File | Title |
|---|---|---|
| 1 | `step_01_architecture_and_structures.md` | Architecture and structures header |
| 2 | `step_02_question_bank.md` | Sample question bank |
| 3 | `step_03_question_management.md` | Data initialisation and question management |
| 4 | `step_04_performance_and_priority.md` | Performance records and priority calculation |
| 5 | `step_05_max_heap.md` | Custom Max Heap |
| 6 | `step_06_diagnostic_quiz.md` | Diagnostic quiz, conducting and evaluation |
| 7 | `step_07_adaptive_quiz.md` | Adaptive quiz generation |
| 8 | `step_08_menu_and_application.md` | Menu system and application flow |
| 9 | `step_09_testing.md` | Testing, self-tests and dry trace |
| 10 | `step_10_documentation.md` | Final documentation |

---

## 10. Final Deliverables (checked after Step 10)

1. Complete, working C++ source code
2. Explanation of every structure
3. Pseudocode: diagnostic quiz generation
4. Pseudocode: priority calculation
5. Pseudocode: Max Heap operations
6. Pseudocode: adaptive quiz generation
7. Dry trace of the heap over at least two quizzes
8. Test table with expected and actual results (all 10 scenarios)
9. Time and space complexity analysis
10. Compile and run instructions
