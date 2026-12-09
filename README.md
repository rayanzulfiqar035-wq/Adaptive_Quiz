# Adaptive Quiz Generator (custom Max Heap)

A console quiz program in C++17. It asks multiple-choice questions, measures how well you do in each
subtopic and difficulty level, and uses a hand-written Max Heap to pick the weakest subtopics for the
next, adaptive quiz.

## Content
| Topic | Subtopics |
|---|---|
| Data Structures | Trees, Graphs, Hashing |
| Algorithms | Sorting, Searching, Complexity Analysis |
| Operating Systems | Processes and Threads, Memory Management, CPU Scheduling |
| Databases | SQL Basics, Normalization, Transactions |

288 questions: 8 Easy, 8 Medium and 8 Hard per subtopic.

## Build and run
From the `src` folder:

```
g++ -std=c++17 -Wall -Wextra *.cpp -o adaptive_quiz
.\adaptive_quiz.exe
```

## How it works
1. Choose **Select another topic**. The first quiz is a 27-question diagnostic (3 per level per subtopic).
2. Every later quiz is adaptive: the heap gives the weakest subtopic first, and questions are taken
   60/20/20 from its weakest, middle and strongest level. Two subtopics per quiz, 15 questions at most.
3. Priority = 100 - accuracy over the last two quizzes, so a higher number means weaker.

## Folders
- `src/` the program, and `DOCUMENTATION.md` (structures, pseudocode, dry trace, test table, complexity, viva answers).
- `archive_testing/` the development build with test mode and self-tests, plus the saved test runs. Not part of the program.
- `AdaptiveQuiz_Plan/` the original step-by-step plan.
