# Step 9 — Test Results

All figures below are copied from the real program output in this folder. Nothing is invented.

| File | What it is |
|---|---|
| `scenario_input.txt` / `scenario_output.txt` | Test mode, weak-in-Graphs preset, diagnostic, 4 adaptive quizzes, invalid menu input, reset, one more quiz |
| `invalid_answer_input.txt` / `invalid_answer_output.txt` | Test mode OFF, diagnostic, invalid answers then valid ones |
| `tie_input.txt` / `tie_output.txt` | "Trees and Hashing equal" preset, diagnostic |
| `selftest_input.txt` / `selftest_output.txt` | Menu option 7 (33 automated checks) |

To repeat a run (from the `src` folder):

```powershell
g++ -std=c++17 -Wall -Wextra *.cpp -o adaptive_quiz
Get-Content ..\test_runs\scenario_input.txt | .\adaptive_quiz.exe > ..\test_runs\scenario_output.txt
```

## Part A — Self-tests

`selftest_output.txt` ends with **33 of 33 checks passed: ALL PASSED**. The checks cover the Stage 4 example (0 / 66.67 / 100, overall 55.56), the rolling window (66.67 → 33.33 → 40.00, and a 0-attempt result changes nothing), the unassessed-level average (25.00, not 16.67), the tie rule, heap validity after every insert and extraction, descending extraction order, `buildHeap`, difficulty ordering (including ties and unassessed levels) and all four allocation cases. They work on local structures only.

## Part C — Test Table

| # | Test | Input / setup | Expected | Actual | Pass/Fail |
|---|---|---|---|---|---|
| 1 | A new student starts a diagnostic quiz | `scenario`: select topic 1 on a fresh start | 27 questions (3 per level per subtopic); heap built by insertion, every check VALID | `Diagnostic quiz generated: 27 question(s).` Then `[Heap check after inserting Trees: VALID, size 1]`, `...Graphs: VALID, size 2]`, `...Hashing: VALID, size 3]` | Pass |
| 2 | Weak in Graphs, so Graphs is the root | `scenario`: "weak in Graphs" preset (Trees 1,1,1 / Graphs 1,2,0 / Hashing 1,1,2) | Graphs has the highest priority and sits at the root | Graphs 44.44, Hashing 11.11, Trees 0.00. `Root (weakest subtopic): Graphs` | Pass |
| 3 | Graphs improves, so its priority decreases | `scenario`: "everything correct" preset, then adaptive quizzes | Graphs priority falls quiz by quiz | Graphs overall: 44.44 (diagnostic), then 25.00 (adaptive 1), then 0.00 (adaptive 2) | Pass |
| 4 | The oldest record is replaced after a third quiz | `scenario`: Graphs Hard across the diagnostic and two adaptive quizzes | After the 3rd quiz the original 0/3 is dropped | Hard: latest 0/3, window 1/2, priority 100.00. Then 0/3 and 3/3, priority 50.00. Then 3/3 and 2/2, priority 0.00. The 0/3 has left the window | Pass |
| 5 | A difficulty with no history | Self-test [3]: Easy 2/2, Medium 1/2, Hard no data | Overall 25.00 (not 16.67); Hard stays unassessed with priority -1, not 0; a subtopic with no data stays unassessed | `expected: 25.00 actual: 25.00`; Hard unassessed `false`; Hard priority `-1.00`; empty subtopic unassessed `false` | Pass |
| 6 | Two subtopics with equal priority | `tie`: "Trees and Hashing equal" preset | Trees (ID 0) and Hashing (ID 2) both 33.33; the smaller ID, Trees, is the root | Trees 33.33, Graphs 0.00, Hashing 33.33. `Root (weakest subtopic): Trees` | Pass |
| 7 | A category's questions run out | `scenario`: adaptive quiz 4 | The plan reports short levels, an exhausted subtopic is skipped, and the quiz still fills | `Plan for Trees: Easy(0.00) x2, Medium(0.00) x2, Hard(0.00) x1`, `Note: Easy has only 2 unattempted question(s) (target 3).`, `Graphs has no unattempted questions left and was skipped.`, then Hashing is taken instead. `Adaptive quiz generated: 10 question(s) from 2 subtopic(s).` | Pass |
| 8 | Invalid menu option | `scenario`: `9`, `abc`, empty line at the main menu | Each is rejected and the menu asks again | `Invalid input: choose a number from 0 to 7.`, `Invalid input: use digits only.`, `Invalid input: please type a number.` | Pass |
| 9 | Invalid answer | `invalid_answer`: answers `E`, empty, `5`, `xyz`, then valid | Each invalid answer is rejected; valid answers are then accepted and the quiz is graded | 4 x `Invalid answer: type A, B, C, D (or 1, 2, 3, 4).`, then the quiz completed: `Correct: 9   Incorrect: 18   Score: 33.33%` | Pass |
| 10 | Reset the practice cycle | `scenario`: menu option 5, then one more quiz | Questions become available again; performance history is kept | `Practice cycle reset: 67 question(s) can be asked again. Your performance history was kept.` The next quiz offered full plans (`Plan for Trees: Easy(0.00) x3, Medium(0.00) x1, Hard(0.00) x1`). The report after it shows the old latest results as Prev (for example Graphs Hard 2/2 then 1/1) | Pass |

## Part D — Dry Trace (from the `scenario` run)

Priority of a level = 100 − (total correct / total attempted × 100), over the valid history slots. Overall = average of the assessed levels.

### Quiz 1: Diagnostic (27 questions)

| Subtopic | Level | Correct/Attempted | Priority |
|---|---|---|---|
| Trees | Easy / Medium / Hard | 3/3, 3/3, 3/3 | 0.00, 0.00, 0.00 |
| Graphs | Easy / Medium / Hard | 3/3, 2/3, 0/3 | 0.00, 33.33, 100.00 |
| Hashing | Easy / Medium / Hard | 3/3, 3/3, 2/3 | 0.00, 0.00, 33.33 |

Overall priorities:
- Trees = (0 + 0 + 0) / 3 = **0.00**
- Graphs = (0 + 33.33 + 100) / 3 = 133.33 / 3 = **44.44**
- Hashing = (0 + 0 + 33.33) / 3 = **11.11**

**First build, by insertion** (A14). Subtopics are inserted in topic order: Trees, Graphs, Hashing.

| Step | Action | Array after the step |
|---|---|---|
| 1 | insert Trees 0.00 at index 0 | [Trees 0.00] |
| 2 | insert Graphs 44.44 at index 1; its parent is index 0 (Trees 0.00); 44.44 beats 0.00, so `heapifyUp` swaps them | [Graphs 44.44, Trees 0.00] |
| 3 | insert Hashing 11.11 at index 2; its parent is index 0 (Graphs 44.44); 11.11 does not beat it, so no swap | [Graphs 44.44, Trees 0.00, Hashing 11.11] |

The program prints a validity check after each insert (all VALID) but does not print the swap itself. The swap in step 2 follows from the algorithm, and the final array matches the program's heap table exactly:

```
Index  ID   Subtopic    Priority  Parent  Left  Right
0      1    Graphs      44.44     -       1     2
1      0    Trees       0.00      0       -     -
2      2    Hashing     11.11     0       -     -

Level 0: [Graphs 44.44]
Level 1: [Trees 0.00] [Hashing 11.11]
```

### Quiz 2: Adaptive quiz 1 (10 questions, all correct)

The heap gave Graphs (44.44) then Hashing (11.11). Plans printed:
- Graphs: Hard(100.00) x3, Medium(33.33) x1, Easy(0.00) x1
- Hashing: Hard(33.33) x3, Easy(0.00) x1, Medium(0.00) x1

New window and priorities (Trees was not in this quiz, so its history is unchanged):

| Subtopic | Level | Prev | Latest | Window total | Priority |
|---|---|---|---|---|---|
| Graphs | Easy | 3/3 | 1/1 | 4/4 | 0.00 |
| Graphs | Medium | 2/3 | 1/1 | 3/4 | 25.00 |
| Graphs | Hard | 0/3 | 3/3 | 3/6 | 50.00 |
| Hashing | Easy | 3/3 | 1/1 | 4/4 | 0.00 |
| Hashing | Medium | 3/3 | 1/1 | 4/4 | 0.00 |
| Hashing | Hard | 2/3 | 3/3 | 5/6 | 16.67 |

Overall priorities:
- Trees = **0.00** (unchanged)
- Graphs = (0 + 25.00 + 50.00) / 3 = **25.00**
- Hashing = (0 + 0 + 16.67) / 3 = 16.67 / 3 = **5.56**

**Rebuild, bottom-up.** The array is filled in topic order [Trees 0.00, Graphs 25.00, Hashing 5.56]. With size 3, `buildHeap` starts at index 3/2 − 1 = 0. `heapifyDown(0)` compares the children Graphs 25.00 (index 1) and Hashing 5.56 (index 2). Graphs is the stronger child and beats Trees 0.00, so they swap. The result matches the program's output:

```
0      1    Graphs      25.00     -       1     2
1      0    Trees       0.00      0       -     -
2      2    Hashing     5.56      0       -     -

Level 0: [Graphs 25.00]
Level 1: [Trees 0.00] [Hashing 5.56]
```

### Quiz 3: Adaptive quiz 2 (10 questions, all correct)

The heap gave Graphs (25.00) then Hashing (5.56). Plans printed:
- Graphs: Hard(50.00) x2, Medium(25.00) x2, Easy(0.00) x1 (Hard had only 2 questions left)
- Hashing: Hard(16.67) x2, Easy(0.00) x2, Medium(0.00) x1

| Subtopic | Level | Prev | Latest | Window total | Priority |
|---|---|---|---|---|---|
| Graphs | Easy | 1/1 | 1/1 | 2/2 | 0.00 |
| Graphs | Medium | 1/1 | 2/2 | 3/3 | 0.00 |
| Graphs | Hard | 3/3 | 2/2 | 5/5 | 0.00 |
| Hashing | Easy | 1/1 | 2/2 | 3/3 | 0.00 |
| Hashing | Medium | 1/1 | 1/1 | 2/2 | 0.00 |
| Hashing | Hard | 3/3 | 2/2 | 5/5 | 0.00 |

Graphs Hard shows the rolling window at work: its original 0/3 has left the window (compare Quiz 2, where Prev was 0/3).

Overall priorities: Trees = Graphs = Hashing = **0.00**.

**Rebuild, bottom-up.** The array is [Trees 0.00, Graphs 0.00, Hashing 0.00]. `heapifyDown(0)` finds that neither child beats the root. Equal priorities are decided by the smaller subtopic ID, and Trees has ID 0, so nothing moves. The result matches the program's output:

```
0      0    Trees       0.00      -       1     2
1      1    Graphs      0.00      0       -     -
2      2    Hashing     0.00      0       -     -
```

## Part E — Extra checks

- **Strict compile:** `g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion` gave 0 warnings.
- **Random-input stress:** 300 sessions of random menu choices, answers, junk text and empty lines. 0 crashes and 0 hangs.
- **Sanitiser run: NOT DONE.** The only compiler on this machine is MinGW GCC 6.3 (`C:\MinGW`). It crashes with an internal compiler error when given `-fsanitize=address,undefined`. WSL is not installed and there is no MSVC or clang compiler. This item is still open. To close it, build and run on a machine with a current GCC or clang (Linux, WSL or MSYS2):

```
g++ -std=c++17 -g -fsanitize=address,undefined *.cpp -o adaptive_quiz_san
./adaptive_quiz_san < ../test_runs/scenario_input.txt > /dev/null
```
