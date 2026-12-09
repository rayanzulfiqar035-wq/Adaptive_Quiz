# Step 8 — Menu System and Application Flow

**Attach with:** `00_MAIN_INSTRUCTIONS.md`, `structures.h`, all `.cpp` files so far
**Produces:** `main.cpp`
**Depends on:** Steps 1–7

## Goal

Connect everything into the required workflow (Stages 1–8), with every input validated.

## Contents

### Global definitions

Define every variable that `structures.h` declares as `extern`. Set the counts to 0, `currentTopicID` to -1 and `testMode` to false.

### Input helpers

- `trim(string)`: removes surrounding whitespace.
- A line reader that, at end of input (Ctrl+D, or the end of a piped test file), prints a message and exits cleanly.
- `readIntInRange(prompt, min, max)`: accepts only digits (at most 6 of them) within the range. Anything else is rejected with a message, and the user is asked again.
- `readAnswer()`: accepts A–D, a–d or 1–4, and returns 0–3. Anything else is rejected and the user is asked again.

### Application functions

| Function | Behaviour |
|---|---|
| `initializeData()` | Stage 1 in order: load the sample data, categorise the questions, initialise the records, empty the heap, mark every question unattempted, set every test pattern to 1. Then print what was loaded. |
| `selectTopic()` | Stage 2: list the topics, read a valid choice, show each subtopic's question counts (using `getQuestionsBySubtopic`). If the topic has records, rebuild the heap for **this** topic; otherwise empty the heap and announce the diagnostic. Then call `startPractice()`. |
| `startPractice()` | If no topic is selected, call `selectTopic()`. If any unassessed subtopic still has questions available, run a diagnostic; otherwise run an adaptive quiz. In both cases: conduct the quiz, then evaluate it. |
| `resetPracticeCycle(topicID)` | Clears `attempted` on every question in the topic and prints how many were reset. Performance history is **kept**. |
| `testModeMenu()` | Options: turn test mode on or off; set the pattern for one subtopic; show all patterns; and three presets — **weak in Graphs** (Trees 1,1,1 / Graphs 1,2,0 / Hashing 1,1,2), **everything correct**, and **Trees and Hashing equal** (1,1,0 / 1,1,1 / 1,1,0). |
| `mainMenu()` | Stage 8 loop: 1 Continue practising, 2 Select another topic, 3 Performance report, 4 View Max Heap, 5 Reset practice cycle, 6 Test mode settings, 7 Run self-tests, 0 Exit. |
| `main()` | Prints a banner, calls `initializeData()`, then `mainMenu()`. Nothing else. |

## Acceptance Checklist

- [ ] Typing `9`, `abc` or an empty line at the menu is rejected.
- [ ] Typing `E`, `5`, `xyz` or an empty line as an answer is rejected.
- [ ] The program exits cleanly when its input ends.
- [ ] Switching topic rebuilds the heap with that topic's subtopics only.
- [ ] A reset keeps the performance history.
- [ ] `main()` is under 10 lines.
- [ ] The whole project compiles with `-Wall -Wextra` and no warnings.

## Prompt to Use

```
Using 00_MAIN_INSTRUCTIONS.md, all files so far and this step file, write main.cpp.
Map each part of the code to Stages 1, 2 and 8 in comments. Then compile the full project with
g++ -std=c++17 -Wall -Wextra *.cpp and fix everything until there are zero warnings.
```
