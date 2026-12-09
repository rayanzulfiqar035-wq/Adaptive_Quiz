# Step 10 — Final Documentation

**Attach with:** `00_MAIN_INSTRUCTIONS.md`, all project files, the Step 9 results
**Produces:** `DOCUMENTATION.md`
**Depends on:** Steps 1–9

## Goal

Write one document that covers all 10 deliverables and lets a student explain the project in a viva.

## Required Sections

1. **Compile and run instructions**: the `g++` command; IDE setup (Code::Blocks, Dev-C++, Visual Studio); how to re-run the scripted tests.
2. **File layout**: what each file is responsible for.
3. **Design decisions**: every amendment from Section 4 of the main file, with its reason.
4. **Architecture and consistency check**: the relationship diagram and the consistency rules from Step 1.
5. **Explanation of every structure**: each field and why it exists.
6. **Pseudocode**:
   - 6.1 Diagnostic quiz generation (including `selectQuestions`)
   - 6.2 Priority calculation (rolling window, difficulty priority, subtopic priority)
   - 6.3 Max Heap operations (`higherPriority`, `heapifyUp`, `heapifyDown`, insert, extract, `buildHeap`, rebuild, validity check)
   - 6.4 Adaptive quiz generation (heap copy, ordering, 60/20/20 allocation, redistribution)
7. **Dry trace**: copied from Step 9, Part D.
8. **Test table**: copied from Step 9, Part C.
9. **Complexity analysis**, using Q, S and K. Explain each of the following rather than just stating it:
   - question access O(1)
   - performance update O(1)
   - difficulty priority O(1)
   - all subtopic priorities O(S)
   - bottom-up build O(S), including the sum of h/2ʰ argument
   - insert O(log S) and extract O(log S)
   - root access O(1)
   - comparing difficulty levels O(1)
   - question selection O(Q) in the worst case
   - overall space O(Q + S)
10. **Viva quick answers**:
    - Why a heap and not sorting?
    - Why rebuild bottom-up?
    - Why is an unassessed level not given priority 0?
    - Why pool the two quizzes instead of averaging the percentages?

## Acceptance Checklist

- [ ] All 10 final deliverables from the main file are present.
- [ ] The pseudocode matches the actual code. Function names are the same.
- [ ] Every complexity claim has a one-line justification.
- [ ] The figures in the test table and dry trace are copied from real output, not estimated.

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md, all project files, the Step 9 results and this step file, write
DOCUMENTATION.md with all ten sections. Keep the language simple enough for a viva. Pseudocode
must match the real function names and logic.
```
