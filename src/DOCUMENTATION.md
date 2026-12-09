# Adaptive Quiz Generator Using a Custom Max Heap — Documentation

A console-based C++17 program. It organises multiple-choice questions as **Topic → Subtopic → Difficulty (Easy / Medium / Hard)**, measures a student's accuracy per subtopic and difficulty over the **last two assessed quizzes**, turns it into a **priority** (higher = weaker), and uses a **hand-written array-based Max Heap** to find the weakest subtopics for the next adaptive quiz.

**Contents:** 1 Compile and run · 2 File layout · 3 Design decisions · 4 Architecture · 5 Structures · 6 Pseudocode · 7 Dry trace · 8 Test table · 9 Complexity · 10 Viva answers

---

## 1. Compile and Run Instructions

### Command line (g++)

From the folder that holds the source files:

```
g++ -std=c++17 -Wall -Wextra *.cpp -o adaptive_quiz
```

On Windows PowerShell run it with `.\adaptive_quiz.exe`; on Linux/macOS with `./adaptive_quiz`. The build gives zero warnings.

### IDE setup

Add **all** `.cpp` files and `structures.h` to one console project, and make sure the language standard is **C++17 or later**.

| IDE | Steps |
|---|---|
| Code::Blocks | File → New → Project → Console application → C++. Remove the generated `main.cpp`, add the project files (Project → Add files). Settings → Compiler → tick "Have g++ follow the C++17 ISO C++ language standard". Build and run (F9). |
| Dev-C++ | File → New → Project → Console Application → C++. Add the files (Project → Add to Project). Tools → Compiler Options → Settings → Code Generation → Language standard (-std) → "ISO C++17". The very old compiler bundled with some Dev-C++ versions does not support C++17: use a newer TDM-GCC/MinGW if the option is missing. Compile and run (F11). |
| Visual Studio | Create → Console App (C++). Add the existing files (Project → Add Existing Item). Project → Properties → C/C++ → Language → C++ Language Standard → "ISO C++17 Standard (/std:c++17)". Build and run (Ctrl+F5). |

### Using the program

1. At start-up the data loads: **4 topics, 12 subtopics, 288 questions** (Data Structures, Algorithms, Operating Systems, Databases).
2. Choose **Select another topic** (or **Continue practising**). The first quiz of a topic is always a **diagnostic**; later quizzes are **adaptive**.
3. Answer with A-D (either case) or 1-4. Invalid input is rejected and asked again.
4. **Performance report** shows the last two quizzes per difficulty; **View Max Heap** shows the heap array and tree; **Reset practice cycle** makes every question available again (the performance history is kept).
5. When input ends (Ctrl+D / Ctrl+Z, or the end of a piped file) the program exits cleanly.

### Testing

The finished program contains no test code. The development build, with its test mode, 33 self-tests and scripted runs, is kept in `../archive_testing/` (see its `README.md`). Sections 7 and 8 below are the evidence produced with that build; the logic files (`heap.cpp`, `performance.cpp`, `quiz.cpp`, `questions.cpp`) are unchanged apart from removing the test-mode branch in `conductQuiz` and widening two table columns.

---

## 2. File Layout

| File | Responsibility |
|---|---|
| `structures.h` | Constants, all structures, `extern` global declarations, every function prototype. Included by every `.cpp`. |
| `question_bank.cpp` | `addTopic`, `addSubtopic`, `loadSampleData`, and one `load...()` function per topic: 4 topics, 12 subtopics and 288 MCQs. Holds data only, no quiz or heap logic, so new topics and questions are added here without touching other files. |
| `questions.cpp` | Question management: `levelName`, `addQuestion` (with validation), `categorizeQuestions`, `findQuestionByID`, `displayQuestion`, `getQuestionsBySubtopic`, `countUnattempted`, `selectQuestions`. |
| `performance.cpp` | The rolling two-quiz window and priorities: `initializePerformanceRecords`, `recordResult`, `updatePerformance`, `calculateDifficultyPriority`, `calculateSubtopicPriority`, `recalculateTopicPriorities`, `topicHasRecords`, `displayPerformanceReport`. |
| `heap.cpp` | The custom Max Heap: `higherPriority`, `heapifyUp`, `heapifyDown`, `insertHeap`, `extractMax`, `buildHeap`, `createHeapByInsertion`, `rebuildHeap`, `isValidMaxHeap`, `verifyHeap`, `displayHeap`. |
| `quiz.cpp` | Quizzes: `generateDiagnosticQuiz`, `conductQuiz`, `evaluateQuiz`, `sortDifficultiesByPriority`, `computeAllocation`, `generateAdaptiveQuiz` (plus the private helper `addAdaptiveQuestions`). |
| `ui.cpp` | Screen layout helpers (`printTitle`, `printSection`, `printMenuItem`, `printError`, `printNote`, `printWrapped`, `makeBar`). Printing only, no logic. Every screen is 70 characters wide and uses plain ASCII. |
| `main.cpp` | Global data definitions, input validation (`readIntInRange`, `readAnswer`), `initializeData`, `selectTopic`, `startPractice`, `resetPracticeCycle`, `mainMenu`, and a short `main()`. |
| `../archive_testing/` | Not part of the program: the tested development build (test mode, `selftest.cpp`) and the scripted runs with `TEST_RESULTS.md`. |
| `DOCUMENTATION.md` | This document. |

---

## 3. Design Decisions

These amendments (A1–A14) were fixed before coding, because they close gaps in the original idea.

| # | Decision | Reason |
|---|---|---|
| A1 | At most **2 subtopics** per adaptive quiz (a configurable constant, `MAX_SUBTOPICS_PER_QUIZ`). | With only 3 subtopics, taking all of them would make the heap pointless. Taking 2 means the heap really chooses. |
| A2 | **8 questions per difficulty per subtopic** (24 per subtopic): 288 MCQs over 4 topics x 3 subtopics. | A diagnostic uses 3 per level, leaving 5 per level for adaptive quizzes, so several adaptive rounds are possible. |
| A3 | The heap holds **only the selected topic's** subtopics. | Weakness is compared within one topic. Mixing topics would compare unrelated material. |
| A4 | Cast to `double` before dividing in every accuracy calculation. | Integer division turns 1/3 into 0 and would silently give wrong priorities. |
| A5 | Two priorities are **equal** if they differ by less than `EPSILON = 1e-6`; then the **smaller subtopic ID** wins. | Floating-point numbers should not be compared with `==`. A fixed tie rule makes the heap deterministic and the tests repeatable. |
| A6 | Rolling window: `[0]` = previous quiz, `[1]` = latest quiz. | One fixed convention so every function reads and shifts the slots the same way. |
| A7 | An **unassessed** difficulty ranks **first** when levels are ordered, and is never treated as priority 0. | Priority 0 means "perfect". No data means "unknown", and unknown material should be tested first. |
| A8 | Missing data is `NOT_ASSESSED = -1`, never averaged and never put in the heap. | Keeps missing data from distorting averages (see the 25.00 versus 16.67 example in section 10). |
| A9 | Adaptive selection extracts from a **copy** of the heap. | Extraction destroys the heap. Working on a copy keeps the real heap complete for the next quiz. |
| A10 | Every ID equals its array index (`question.id == index`). | Makes lookup O(1): the ID is the position. |
| A11 | `correctAnswer` is an `int` 0–3. The user may type A–D (either case) or 1–4. | A small integer is easy to compare and bounds-check. Accepting both styles is friendlier. |
| A12 | `isValidMaxHeap()` is checked after **every** insert, extraction and rebuild, and the result is printed. | Gives visible proof that the heap property is never broken. |
| A13 | *Removed in the final build.* A test mode and a self-test suite were used during development so that tests were repeatable. They live only in `archive_testing/`. | The finished program should contain no test code. The evidence they produced is kept in sections 7 and 8. |
| A14 | The first heap after the diagnostic is built by **repeated insertion**; every later rebuild is **bottom-up** `buildHeap`. | Shows both construction methods. Later quizzes change many priorities at once, so rebuilding is simpler than editing nodes. |

Small additions made while implementing (none changes an A-decision):
- `selectQuestions` also skips a question already in the quiz being built. Questions are only marked attempted when shown, so without this a question could be picked twice in one quiz.
- `recordResult` ignores an impossible result (negative, or correct greater than attempted).
- In the performance report, **Window** is the number of quizzes in use out of 2, and **History** is the total correct/attempted inside that window.

---

## 4. Architecture and Consistency Check

### Relationship diagram

```
Topic ── subtopicIDs[] ──▶ Subtopic ── levels[3] ──▶ Difficulty ── questionIDs[] ──▶ Question

Subtopic.overallPriority ──▶ HeapNode ──▶ MaxHeap.nodes[]
```

A **Topic** lists the IDs of its subtopics. Each **Subtopic** has three **Difficulty** records (Easy, Medium, Hard). Each Difficulty lists the IDs of its questions and holds its two-quiz history. When the heap is built, each assessed subtopic's overall priority is copied into a **HeapNode**.

### Consistency rules

1. **Every ID equals its array index** (questions, topics, subtopics). A lookup is a direct array access.
2. **Questions are sorted into their levels' lists once**, at start-up (`categorizeQuestions`).
3. **A priority is only ever calculated from the history slots.** It is never set by hand.
4. **The heap is rebuilt from fresh priorities**, so a priority is never edited while inside the heap.
5. **`NOT_ASSESSED` never reaches an average or the heap.** `calculateSubtopicPriority` skips unassessed levels, and `createHeapByInsertion` / `rebuildHeap` skip unassessed subtopics.

---

## 5. Explanation of Every Structure

Constants (in `structures.h`): `MAX_QUESTIONS` 400, `MAX_TOPICS` 10, `MAX_SUBTOPICS` 30, `MAX_SUBTOPICS_PER_TOPIC` 10, `MAX_Q_PER_LEVEL` 30, `NUM_LEVELS` 3, `NUM_OPTIONS` 4, `HISTORY_SIZE` 2, `DIAGNOSTIC_PER_LEVEL` 3, `MAX_SUBTOPICS_PER_QUIZ` 2, `QUESTIONS_PER_SUBTOPIC` 5, `MAX_ADAPTIVE_QUESTIONS` 15, `SECOND_SHARE_PERCENT` 20, `THIRD_SHARE_PERCENT` 20, `MAX_QUIZ_SIZE` = 10 × 3 × 3 = 90, `EPSILON` 1e-6, `NOT_ASSESSED` -1.0, `EASY`/`MEDIUM`/`HARD` = 0/1/2.

### `Question`: one multiple-choice question

| Field | Why it exists |
|---|---|
| `id` | Its own index in `questionBank[]`; makes lookup O(1). |
| `topicID`, `subtopicID` | Say where the question belongs. |
| `difficulty` | EASY, MEDIUM or HARD; decides which level list it goes into. |
| `questionText` | The question shown to the student. |
| `options[4]` | The four answer choices A–D. |
| `correctAnswer` | Index 0–3 of the right option; compared with the student's answer. |
| `attempted` | True once the question has been shown in the current practice cycle; stops repeats. |

### `Difficulty`: the record for one subtopic at one level

| Field | Why it exists |
|---|---|
| `questionIDs[]`, `questionCount` | The IDs of this level's questions, and how many are stored. |
| `correct[2]` | Correct answers in each of the last two quizzes: `[0]` previous, `[1]` latest. |
| `attempted[2]` | Questions attempted in each of those quizzes (same slots). |
| `historyCount` | How many of the two slots hold real data (0, 1 or 2). |
| `priority` | 0–100, higher = weaker; `NOT_ASSESSED` if no data. |
| `isAssessed` | True once at least one quiz has been recorded for this level. |

### `Subtopic`: one subtopic, such as Graphs

| Field | Why it exists |
|---|---|
| `id`, `topicID` | Its index, and the topic that owns it. |
| `name` | Shown in menus, reports and the heap display. |
| `levels[3]` | The Easy, Medium and Hard `Difficulty` records. |
| `overallPriority` | The average of the **assessed** level priorities; this is what the heap uses. |
| `isAssessed` | True if at least one level is assessed; unassessed subtopics go to the diagnostic. |

### `Topic`: a group of subtopics

| Field | Why it exists |
|---|---|
| `id`, `name` | Its index and display name. |
| `subtopicIDs[]`, `subtopicCount` | The IDs of its subtopics, and how many there are. |

### `HeapNode`: one entry in the heap

| Field | Why it exists |
|---|---|
| `subtopicID` | Which subtopic the node stands for; also the tie-breaker. |
| `priority` | A copy of the subtopic's overall priority when the heap was built. |

### `MaxHeap`: the array-based heap

| Field | Why it exists |
|---|---|
| `nodes[MAX_SUBTOPICS]` | The heap array; the root (weakest subtopic) is at index 0. |
| `size` | How many nodes are in use. Everything past `size` is ignored. |

### `Quiz`: one generated quiz

| Field | Why it exists |
|---|---|
| `questionIDs[MAX_QUIZ_SIZE]` | The questions in the order they are shown. |
| `answers[MAX_QUIZ_SIZE]` | The student's chosen option 0–3, or -1 if not answered yet. |
| `count` | Number of questions in the quiz. |

---

## 6. Pseudocode

The names below are the real function names, and the logic follows the real code.

### 6.1 Diagnostic quiz generation

```
generateDiagnosticQuiz(topicID, quiz):
    quiz.count = 0
    if topicID is invalid: return false
    for each subtopic sub of the topic:
        if sub.isAssessed: continue              // already has data
        for level = Easy, Medium, Hard:
            picked = selectQuestions(sub.id, level, DIAGNOSTIC_PER_LEVEL, quiz)
            if picked < DIAGNOSTIC_PER_LEVEL: print a note
    print quiz.count
    return quiz.count > 0

selectQuestions(subtopicID, level, needed, quiz):
    if subtopicID or level is invalid: return 0
    picked = 0
    for each question id in subtopics[subtopicID].levels[level].questionIDs
            while picked < needed:
        if quiz.count >= MAX_QUIZ_SIZE: stop           // never write past the arrays
        if questionBank[id].attempted: continue        // never repeat in this cycle
        if id is already in quiz: continue
        quiz.questionIDs[quiz.count] = id
        quiz.answers[quiz.count] = -1
        quiz.count = quiz.count + 1
        picked = picked + 1
    return picked                                      // does NOT mark attempted
```

A question is marked attempted later, in `conductQuiz`, at the moment it is shown.

### 6.2 Priority calculation

```
recordResult(level, correct, attempted):                // rolling window
    if attempted == 0: return                           // level not in this quiz
    if attempted < 0 or correct < 0 or correct > attempted: return
    level.correct[0]   = level.correct[1]               // (1) latest becomes previous
    level.attempted[0] = level.attempted[1]
    level.correct[1]   = correct                        // (2) store the new result
    level.attempted[1] = attempted
    if level.historyCount < 2: level.historyCount++     // (3) at most 2 slots
    calculateDifficultyPriority(level)                  // (4) always recalculate

calculateDifficultyPriority(level):
    firstSlot = 2 - level.historyCount                  // 1 slot -> only [1]; 2 slots -> [0],[1]
    totalCorrect = sum of level.correct[firstSlot..1]
    totalAttempted = sum of level.attempted[firstSlot..1]
    if level.historyCount == 0 or totalAttempted == 0:
        level.priority = NOT_ASSESSED;  level.isAssessed = false;  return
    accuracy = (double)totalCorrect / (double)totalAttempted * 100     // cast BEFORE dividing
    level.priority = 100 - accuracy
    level.isAssessed = true

calculateSubtopicPriority(subtopic):
    sum = 0;  assessedLevels = 0
    for each of the 3 levels:
        p = calculateDifficultyPriority(level)
        if level.isAssessed: sum = sum + p;  assessedLevels++
    if assessedLevels == 0:
        subtopic.overallPriority = NOT_ASSESSED;  subtopic.isAssessed = false
    else:
        subtopic.overallPriority = sum / assessedLevels;  subtopic.isAssessed = true

recalculateTopicPriorities(topicID):
    for each subtopic of the topic: calculateSubtopicPriority(subtopic)
```

`evaluateQuiz` calls `updatePerformance` only for levels that appeared in the quiz (attempted > 0), then `recalculateTopicPriorities`.

### 6.3 Max Heap operations

Index rules: parent = (i − 1) / 2, left child = 2i + 1, right child = 2i + 2.

```
higherPriority(a, b):                                   // used by EVERY heap comparison
    if |a.priority - b.priority| < EPSILON: return a.subtopicID < b.subtopicID
    return a.priority > b.priority

heapifyUp(heap, i):
    while i > 0:
        parent = (i - 1) / 2
        if higherPriority(nodes[i], nodes[parent]):  swap them;  i = parent
        else: stop

heapifyDown(heap, i):
    loop:
        strongest = i
        if left  < size and higherPriority(nodes[left],  nodes[strongest]): strongest = left
        if right < size and higherPriority(nodes[right], nodes[strongest]): strongest = right
        if strongest == i: stop
        swap nodes[i] and nodes[strongest];  i = strongest

insertHeap(heap, node):
    if size >= MAX_SUBTOPICS: return false              // full
    nodes[size] = node;  size = size + 1
    heapifyUp(heap, size - 1)
    return true

extractMax(heap, out):
    if size == 0: return false                          // empty
    out = nodes[0]
    nodes[0] = nodes[size - 1];  size = size - 1
    if size > 0: heapifyDown(heap, 0)
    return true

buildHeap(heap):                                        // bottom-up
    for i = size / 2 - 1 down to 0: heapifyDown(heap, i)

createHeapByInsertion(heap, topicID):                   // first build (A14)
    size = 0
    for each subtopic of the topic:
        if not assessed: print "skipping";  continue
        insertHeap(heap, {subtopic.id, subtopic.overallPriority})
        verifyHeap(heap, "inserting <name>")

rebuildHeap(heap, topicID):                             // every later build
    size = 0
    for each assessed subtopic of the topic:
        copy {id, overallPriority} into nodes[size];  size = size + 1   // bounds-checked
    buildHeap(heap)
    verifyHeap(heap, "rebuild")

isValidMaxHeap(heap):
    for i = 1 to size - 1:
        if higherPriority(nodes[i], nodes[(i - 1) / 2]): return false   // child beats parent
    return true
```

### 6.4 Adaptive quiz generation

```
generateAdaptiveQuiz(topicID, quiz):
    quiz.count = 0
    if topic invalid or priorityHeap.size == 0: print message;  return false
    heapCopy = copy of priorityHeap                     // A9: the real heap is never changed
    subtopicsUsed = 0
    while subtopicsUsed < MAX_SUBTOPICS_PER_QUIZ and heapCopy.size > 0
          and quiz.count < MAX_ADAPTIVE_QUESTIONS:
        extractMax(heapCopy, weakest);  verifyHeap(heapCopy, "extraction")
        needed = min(QUESTIONS_PER_SUBTOPIC, MAX_ADAPTIVE_QUESTIONS - quiz.count)
        added = addAdaptiveQuestions(weakest.subtopicID, needed, quiz)
        if added > 0: subtopicsUsed++                   // a skipped subtopic does not use a slot
    if quiz.count == 0: tell the student to reset the practice cycle;  return false
    return true

addAdaptiveQuestions(subtopicID, needed, quiz):
    sortDifficultiesByPriority(subtopic, order)         // weakest level first
    available[i] = countUnattempted(subtopicID, order[i])
    total = computeAllocation(needed, available, allocated)
    if total == 0: print "skipped";  return 0
    print the plan, and a note for every level with available < target
    for i = 0..2: selectQuestions(subtopicID, order[i], allocated[i], quiz)
    return number of questions added

sortDifficultiesByPriority(subtopic, order):
    key[level] = 101 if level is unassessed, else level.priority      // A7
    order = {Easy, Medium, Hard}
    insertion sort, descending: move an item ahead only if
        key[current] > key[order[j]] + EPSILON          // equal items never swap: ties stay E, M, H

computeAllocation(needed, available, allocated):        // arrays are in SORTED order
    second = needed * 20 / 100;  third = needed * 20 / 100;  first = needed - second - third
    // Pass 1: each level takes what it can of (its target + carried shortfall)
    carried = 0
    for i = 0..2:
        wanted = target[i] + carried
        taken = min(wanted, available[i])
        allocated[i] = taken;  carried = wanted - taken
    // Pass 2: leftover goes to any level that still has spare questions, in sorted order
    leftover = carried
    for i = 0..2 while leftover > 0:
        extra = min(leftover, available[i] - allocated[i])
        allocated[i] = allocated[i] + extra;  leftover = leftover - extra
    return allocated[0] + allocated[1] + allocated[2]
```

Worked example, `needed = 5`, `available = {2, 5, 5}`: targets are 3 / 1 / 1. Level 1 wants 3 but has 2, so it takes 2 and carries 1. Level 2 wants 1 + 1 = 2 and takes 2. Level 3 takes its 1. Result 2 / 2 / 1, total 5.

---

## 7. Dry Trace

*Produced with the Data Structures topic in the development build (archived).*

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


---

## 8. Test Table

All figures are copied from real output of the **development build** (with test mode, now archived). The full runs are in `../archive_testing/test_runs/` (see `TEST_RESULTS.md` there). The development build used an earlier, plainer screen layout, so the quoted output lines differ in wording and spacing from the final program; the numbers are identical. The Data Structures topic, the heap, the priorities and the quiz logic they exercise are the same in the final build.

**Self-tests (development build, menu option 7).**
The output ends with **33 of 33 checks passed: ALL PASSED**. The checks cover the Stage 4 example (0 / 66.67 / 100, overall 55.56), the rolling window (66.67 → 33.33 → 40.00, and a 0-attempt result changes nothing), the unassessed-level average (25.00, not 16.67), the tie rule, heap validity after every insert and extraction, descending extraction order, `buildHeap`, difficulty ordering (including ties and unassessed levels) and all four allocation cases. They work on local structures only.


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


**Extra checks.**
- **Strict compile:** `g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion` gave 0 warnings.
- **Random-input stress:** 300 sessions of random menu choices, answers, junk text and empty lines. 0 crashes and 0 hangs.
- **Sanitiser run: NOT DONE.** The only compiler on this machine is MinGW GCC 6.3 (`C:\MinGW`). It crashes with an internal compiler error when given `-fsanitize=address,undefined`. WSL is not installed and there is no MSVC or clang compiler. This item is still open. To close it, build and run on a machine with a current GCC or clang (Linux, WSL or MSYS2):

---

## 9. Complexity Analysis

Notation: **Q** = number of questions in the bank, **S** = number of subtopics in the selected topic (the heap size), **K** = number of questions in one quiz, **L** = questions in one difficulty level of one subtopic (L ≤ Q). The code uses fixed-size arrays, so the real limits are constants; the formulas show how the cost would grow.

| Operation | Time | Why |
|---|---|---|
| Question access (`findQuestionByID`) | **O(1)** | The ID equals the array index, so it is one bounds check and `&questionBank[id]`. No search. |
| Performance update (`recordResult`) | **O(1)** | It copies two array slots, writes two values and recalculates from at most two slots. The window size is a constant 2, whatever the history. |
| Difficulty priority (`calculateDifficultyPriority`) | **O(1)** | It adds at most 2 history slots and does one division. |
| All subtopic priorities (`recalculateTopicPriorities`) | **O(S)** | Each subtopic needs 3 level calculations, each O(1), so 3 × S work. |
| Bottom-up build (`buildHeap`) | **O(S)** | See the argument below. |
| Insert (`insertHeap`) | **O(log S)** | The new node can climb at most the height of the heap, about log₂ S levels, with one comparison and swap per level. |
| Extract (`extractMax`) | **O(log S)** | The moved node can sink at most the height of the heap, again about log₂ S levels. |
| Root access (the weakest subtopic) | **O(1)** | It is always `nodes[0]`. |
| Comparing difficulty levels (`sortDifficultiesByPriority`) | **O(1)** | An insertion sort over exactly 3 items is a handful of comparisons, whatever the data. |
| Question selection (`selectQuestions`) | **O(Q)** worst case | It scans one level's list (L ≤ Q IDs). For each candidate it also checks whether the ID is already in the quiz, which costs up to K more, so strictly O(L·K). With the program's fixed caps both are constants. Finding a subtopic's questions with `getQuestionsBySubtopic` scans the whole bank: O(Q). |
| Overall space | **O(Q + S)** | The question bank holds Q entries; the subtopics, their level lists and the heap hold O(S) entries; a quiz holds K ≤ Q. Every array is fixed-size, so the real memory is a constant. |

Generating an adaptive quiz costs O(S) to copy the heap, then at most `MAX_SUBTOPICS_PER_QUIZ` extractions of O(log S) each, plus the selection cost above.

### Why bottom-up `buildHeap` is O(S)

Inserting S items one by one costs O(S log S), since each insert can climb about log S levels. `buildHeap` works the other way: it sifts nodes **down**, from the last parent upwards.

- Half of the nodes are leaves and need no work.
- A node at **height h** (h levels above the leaves) can move down at most h steps.
- There are at most S / 2^(h+1) nodes at height h.

So the total work is at most

   Σ over h of (S / 2^(h+1)) × h = (S / 2) × Σ h / 2^h = (S / 2) × 2 = S,

because the sum Σ h / 2^h (h = 1, 2, 3, …) = 1/2 + 2/4 + 3/8 + … equals 2. The total is therefore O(S), and not O(S log S).

---

## 10. Viva Quick Answers

**Why a heap and not sorting?**
We only need the *weakest few* subtopics, and the students' priorities change after every quiz. A heap keeps the maximum at the root (O(1)), builds in O(S), and gives the next weakest in O(log S). Sorting everything costs O(S log S) each time and orders items we never use. With only 3 sample subtopics the difference is tiny, but the heap is the structure that stays efficient as topics grow, and it is what the assignment requires us to build by hand.

**Why rebuild bottom-up?**
After a quiz many subtopics get new priorities. Changing a priority *inside* a heap means finding the node and fixing the heap around it. It is simpler and safer to rebuild from the fresh values, and `buildHeap` does that in O(S), cheaper than S separate inserts at O(S log S). The very first heap uses repeated insertion (A14) so the report can show the inserts and `heapifyUp` swaps.

**Why is an unassessed level not given priority 0?**
Priority 0 means "perfect". An unassessed level means "we know nothing yet", which is not the same thing. If we counted it as 0, a student with Easy 2/2, Medium 1/2 and no Hard data would get (0 + 50 + 0) / 3 = **16.67** instead of (0 + 50) / 2 = **25.00**, so the program would think they were stronger than the evidence shows. We leave missing data out of the average, and when ordering levels we rank an unassessed one *first* (key 101), because untested material should be tested first.

**Why pool the two quizzes instead of averaging the percentages?**
Pooling adds up the correct answers and the attempts of both quizzes and divides once, so every question counts equally. Averaging percentages gives a 1-question quiz the same weight as a 9-question quiz. Example: quiz one 1/1 (100%) and quiz two 0/9 (0%). Pooling gives 1/10 = 10% accuracy, which is right: they got 1 of 10 questions. Averaging the percentages gives 50%, which hides the poor result.

---

## Known Limitations

- **Sanitiser run not done.** A run with `-fsanitize=address,undefined` could not be performed because the only compiler available during development (MinGW GCC 6.3) crashes on those flags. As substitute evidence, a strict-warning build (`-Wall -Wextra -Wpedantic -Wshadow -Wconversion`) gave 0 warnings and 300 random-input sessions gave 0 crashes. The command to close this item is at the end of `archive_testing/test_runs/TEST_RESULTS.md`.
- **Final build re-checked, not re-run through every scenario.** After test mode was removed and the 3 new topics were added, the final build was rebuilt with 0 warnings (`-Wall -Wextra -Wpedantic -Wshadow`), a full diagnostic + adaptive quiz + topic-switch session was run on the new topics, and 300 random-input sessions (at -O0 and -O2) gave 0 crashes. The 10-scenario table and the 33 self-tests were run on the development build only.
- **New questions were written by hand.** The 216 questions of the three new topics were checked for structure (8 per level, 4 distinct options, answers spread A 72 / B 72 / C 71 / D 73) and every calculation-type answer (sort traces, page-fault counts, scheduling times, SQL results, closures) was recomputed with an independent script, but the wording was not reviewed by a subject teacher.
- **Records last for one run.** There is no file storage by design (hard constraint 5).
