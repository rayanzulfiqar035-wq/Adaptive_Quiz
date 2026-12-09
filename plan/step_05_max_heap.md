# Step 5 — Custom Max Heap

**Attach with:** `00_MAIN_INSTRUCTIONS.md`, `structures.h`, `performance.cpp`
**Produces:** `heap.cpp`
**Depends on:** Steps 1–4

## Goal

Write an array-based Max Heap by hand. The weakest subtopic must always be at the root.

## Index Rules

For the node at index i: parent = (i − 1) / 2, left child = 2i + 1, right child = 2i + 2.

## Functions

| Function | Behaviour |
|---|---|
| `higherPriority(a, b)` | Returns true if `a` should sit above `b`. If the priorities differ by less than `EPSILON`, the smaller `subtopicID` wins; otherwise the larger priority wins. **Every** heap comparison uses this function. |
| `heapifyUp(heap, i)` | Swaps the node with its parent while it beats the parent. |
| `heapifyDown(heap, i)` | Swaps the node with whichever child beats it by the most, until neither child does. |
| `insertHeap(heap, node)` | Checks the heap is not full, places the node at the end, then calls `heapifyUp`. |
| `extractMax(heap, out)` | Returns false if the heap is empty. Otherwise takes the root, moves the last node to the root, shrinks the size, and calls `heapifyDown`. |
| `buildHeap(heap)` | Bottom-up: calls `heapifyDown` for i from size/2 − 1 down to 0. |
| `createHeapByInsertion(heap, topicID)` | Used for the **first** build after the diagnostic. Inserts each assessed subtopic of the topic one at a time and verifies the heap after each insert. Reports any unassessed subtopic it skips. |
| `rebuildHeap(heap, topicID)` | Copies every assessed subtopic of the topic into the array, then calls `buildHeap` and verifies the heap. |
| `isValidMaxHeap(heap)` | Returns false if any child beats its parent. |
| `verifyHeap(heap, operationName)` | Prints `[Heap check after <operation>: VALID/INVALID, size n]`. |
| `displayHeap(heap)` | Prints a table with columns Index, ID, Subtopic, Priority, Parent, Left and Right; a tree view one level per line; the root's name; and whether the heap property holds. |

## Rules

- Never change a priority while it is inside the heap. Always rebuild from fresh values.
- Only the selected topic's subtopics may enter the heap.
- Careful: do not name a local variable `left` inside a function that also uses `std::left` with `cout`. The variable hides the manipulator.

## Acceptance Checklist

- [ ] Inserting priorities 20, 75, 10, 55.56, 90, 0, 33.33, 75 keeps the heap valid after every insert.
- [ ] Extracting them all returns 90, 75 (ID 1), 75 (ID 7), 55.56, 33.33, 20, 10, 0.
- [ ] Two subtopics with priority 33.33 and IDs 0 and 2: ID 0 ends up as the root.
- [ ] `buildHeap` on an unsorted array produces a valid heap.
- [ ] Inserting into a full heap, or extracting from an empty one, fails safely.

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md, structures.h and this step file, write heap.cpp implementing
every function in the table. Comment every swap decision. Explain why bottom-up buildHeap is
O(S) while S insertions cost O(S log S).
```
