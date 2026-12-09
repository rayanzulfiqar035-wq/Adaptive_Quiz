# Step 1 — Architecture and Structures Header

**Attach with:** `00_MAIN_INSTRUCTIONS.md`
**Produces:** `structures.h`
**Depends on:** nothing

## Goal

Explain the architecture first, and confirm that all the structures fit together. Then write the single header that every other file includes.

## Part A — Architecture explanation (write before the code)

- Draw the relationship chain:
  `Topic → subtopicIDs[] → Subtopic → levels[3] → Difficulty → questionIDs[] → Question`
  and
  `Subtopic.overallPriority → HeapNode → MaxHeap.nodes[]`.
- State the consistency rules:
  - Every ID equals its array index.
  - Questions are sorted into their levels' lists once, at start-up.
  - A priority is only ever calculated from the history slots.
  - The heap is rebuilt from fresh priorities, so a priority is never edited inside the heap.
  - The value `NOT_ASSESSED` never reaches an average or the heap.

## Part B — `structures.h` contents

### Constants

- **Capacities:** `MAX_QUESTIONS` (300), `MAX_TOPICS` (10), `MAX_SUBTOPICS` (30), `MAX_SUBTOPICS_PER_TOPIC` (10), `MAX_Q_PER_LEVEL` (30), `NUM_LEVELS` (3), `NUM_OPTIONS` (4), `HISTORY_SIZE` (2).
- **Quiz settings:** `DIAGNOSTIC_PER_LEVEL` (3), `MAX_SUBTOPICS_PER_QUIZ` (2), `QUESTIONS_PER_SUBTOPIC` (5), `MAX_ADAPTIVE_QUESTIONS` (15), `SECOND_SHARE_PERCENT` (20), `THIRD_SHARE_PERCENT` (20).
- `MAX_QUIZ_SIZE` = `MAX_SUBTOPICS_PER_TOPIC × NUM_LEVELS × DIAGNOSTIC_PER_LEVEL`. This is the largest possible quiz: a diagnostic over a full topic.
- `EPSILON = 1e-6`, `NOT_ASSESSED = -1.0`.
- `EASY = 0`, `MEDIUM = 1`, `HARD = 2`.

### Structures (comment every field)

- **Question:** `id`, `topicID`, `subtopicID`, `difficulty`, `questionText`, `options[4]`, `correctAnswer` (int 0–3), `attempted`.
- **Difficulty:** `questionIDs[MAX_Q_PER_LEVEL]`, `questionCount`, `correct[2]`, `attempted[2]`, `historyCount`, `priority`, `isAssessed`.
- **Subtopic:** `id`, `topicID`, `name`, `levels[3]`, `overallPriority`, `isAssessed`.
- **Topic:** `id`, `name`, `subtopicIDs[]`, `subtopicCount`.
- **HeapNode:** `subtopicID`, `priority`.
- **MaxHeap:** `nodes[MAX_SUBTOPICS]`, `size`.
- **Quiz:** `questionIDs[MAX_QUIZ_SIZE]`, `answers[MAX_QUIZ_SIZE]`, `count`.

### Global declarations

Declare these as `extern` here; they are defined in `main.cpp`:

- `questionBank[]`, `questionCount`
- `topics[]`, `topicCount`
- `subtopics[]`, `subtopicCount`
- `priorityHeap`, `currentTopicID`
- `testMode`, `testPattern[MAX_SUBTOPICS][3]`

### Prototypes

Add prototypes for every function in Section 6 of the main file. Also add the helpers that later steps will need:

- `addTopic`, `addSubtopic`, `loadSampleData`
- `categorizeQuestions`, `countUnattempted`, `selectQuestions`, `levelName`
- `initializePerformanceRecords`, `recordResult`, `recalculateTopicPriorities`, `topicHasRecords`
- `higherPriority`, `createHeapByInsertion`, `isValidMaxHeap`, `verifyHeap`
- `sortDifficultiesByPriority`, `computeAllocation`
- `startPractice`, `testModeMenu`, `readIntInRange`, `readAnswer`
- `runSelfTests`

Use an include guard.

## Acceptance Checklist

- [ ] The architecture explanation was written before the code.
- [ ] No STL containers are used; only `<string>` is included.
- [ ] Every constant from Section 5 of the main file is present.
- [ ] Every required function from Section 6 of the main file has a prototype.
- [ ] Every structure field has a comment.
- [ ] The header compiles on its own: `g++ -std=c++17 -fsyntax-only structures.h`.

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md and this step file, first explain the architecture and verify that
all structures are consistent with one another. Then write structures.h exactly as specified in
Part B. Comment every field. Do not write any function bodies yet.
```
