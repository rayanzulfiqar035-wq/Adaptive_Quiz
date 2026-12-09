# Step 9 — Testing, Self-Tests and Dry Trace

**Attach with:** `00_MAIN_INSTRUCTIONS.md`, all project files
**Produces:** `selftest.cpp`, the `test_runs/` folder (input and output files), test results
**Depends on:** Steps 1–8

## Goal

Prove that every required behaviour works, with repeatable evidence for each of the 10 required tests.

## Part A — `selftest.cpp` (menu option 7)

Work only on **local** structures, so the student's real data is never changed. Print PASS or FAIL with the expected and actual values. Include checks for:

1. The Stage 4 example: level priorities 0 / 66.67 / 100, and overall 55.56.
2. The rolling window: 1/3 then 3/3 gives 33.33; adding 0/2 drops the oldest quiz and gives 40.00; a result with 0 attempts changes nothing.
3. An unassessed difficulty is excluded from the average (25.00); a subtopic with no data stays unassessed.
4. A tie at 33.33 puts the smaller ID at the root.
5. The heap stays valid after every insert and extraction, and extraction comes out in descending order.
6. Bottom-up `buildHeap` produces a valid heap.
7. Difficulty ordering, including ties and unassessed levels.
8. All four allocation cases from Step 7.

## Part B — Scripted runs (input piped from a file)

| Run | Input sequence (summary) | Covers tests |
|---|---|---|
| `scenario` | Turn on test mode → "weak in Graphs" preset → select topic (diagnostic) → "everything correct" preset → 4 adaptive quizzes → invalid menu inputs → reset → one more quiz | 1, 2, 3, 4, 7, 8, 10 |
| `invalid_answer` | Test mode off → diagnostic → answers `E`, empty, `5`, `xyz`, then valid answers | 9 |
| `tie` | Turn on test mode → "Trees and Hashing equal" preset → diagnostic | 6 |

Test 5 is covered by the self-test (case 3).

Also run once with `-fsanitize=address,undefined` and confirm that no errors are reported.

## Part C — Test Table

Fill in this table using the actual output:

| # | Test | Input / Setup | Expected | Actual | Pass/Fail |
|---|---|---|---|---|---|
| 1 | A new student starts a diagnostic quiz | | | | |
| 2 | Weak in Graphs → Graphs is the root | | | | |
| 3 | Graphs improves → its priority decreases | | | | |
| 4 | The oldest record is replaced after a third quiz | | | | |
| 5 | A difficulty with no history | | | | |
| 6 | Two subtopics with equal priority | | | | |
| 7 | A category's questions run out | | | | |
| 8 | Invalid menu option | | | | |
| 9 | Invalid answer | | | | |
| 10 | Reset the practice cycle | | | | |

## Part D — Dry Trace

From the `scenario` run, show for the diagnostic and at least two adaptive quizzes:

- the correct/attempted counts and the priority of each level;
- the arithmetic for each overall priority;
- the heap array and tree after each quiz;
- for the first build, each insert and any `heapifyUp` swap;
- for later rebuilds, the result of the bottom-up build.

## Acceptance Checklist

- [ ] All self-tests pass.
- [ ] All 10 rows of the test table are filled in from **real** output.
- [ ] The sanitiser run is clean.
- [ ] The dry trace matches the program's output exactly.

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md, all project files and this step file, write selftest.cpp
(Part A), create the three input files (Part B), run them, then fill the test table (Part C)
and the dry trace (Part D) using ONLY the actual program output.
```
