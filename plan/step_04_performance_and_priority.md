# Step 4 — Performance Records and Priority Calculation

**Attach with:** `00_MAIN_INSTRUCTIONS.md`, `structures.h`, `questions.cpp`
**Produces:** `performance.cpp`
**Depends on:** Steps 1–3

## Goal

Implement the central algorithm: the rolling two-quiz window, the priority of each difficulty level, and the overall priority of each subtopic.

## Formulas

- **Difficulty priority** = 100 − (total correct / total attempted × 100), using the valid history slots only.
- **Overall subtopic priority** = the average of the **assessed** difficulty priorities only.
- No attempts → the level is unassessed (`NOT_ASSESSED`). Never divide by zero, and never use 0 in place of missing data.
- No assessed level → the subtopic is unassessed. It goes to the diagnostic quiz, not into the heap.

## Functions

| Function | Behaviour |
|---|---|
| `initializePerformanceRecords()` | Clears both history slots for every level. Sets `historyCount = 0`, `priority = NOT_ASSESSED` and `isAssessed = false`, at both the level and the subtopic. |
| `recordResult(Difficulty&, correct, attempted)` | If `attempted == 0`, returns without changing anything. Otherwise: (1) copies slot [1] into slot [0], (2) writes the new result into slot [1], (3) increases `historyCount` (to at most 2), (4) recalculates the priority. |
| `updatePerformance(sid, level, correct, attempted)` | Checks the IDs, then calls `recordResult` on that subtopic's level. |
| `calculateDifficultyPriority(Difficulty&)` | Adds up the valid slots: just [1] if `historyCount` is 1, or [0] and [1] if it is 2. Casts to `double` before dividing. |
| `calculateSubtopicPriority(Subtopic&)` | Recalculates all three levels, then averages the assessed ones. |
| `recalculateTopicPriorities(topicID)` | Calls the function above for every subtopic of the topic. |
| `topicHasRecords(topicID)` | Returns true if any subtopic of the topic is assessed. |
| `displayPerformanceReport(topicID)` | Prints a table with columns Subtopic, Level, Prev C/A, Latest C/A, Window, History and Priority (2 decimals, or "N/A (unassessed)"), plus each subtopic's overall priority. |

`recordResult` and `calculateSubtopicPriority` take a **reference** to a structure, so that the self-tests in Step 9 can call them on local test data.

## Required Worked Check

Graphs: Easy 3/3, Medium 1/3, Hard 0/3. The expected priorities are 0, 66.67 and 100, and the overall priority is **55.56**.

## Acceptance Checklist

- [ ] The worked check above produces exactly these values.
- [ ] Quizzes of 1/3, then 3/3, then 0/2 leave slots [0] = 3/3 and [1] = 0/2, with priority 40.00.
- [ ] Recording a result with 0 attempts leaves the history unchanged.
- [ ] A subtopic with Easy 2/2, Medium 1/2 and no Hard data has an overall priority of 25.00, not 16.67.
- [ ] No integer division anywhere.

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md, structures.h and this step file, write performance.cpp.
Comment each step of the rolling window. Include the Graphs worked example (55.56) as a
comment. Show by hand why an unassessed Hard level gives 25.00 and not 16.67.
```
