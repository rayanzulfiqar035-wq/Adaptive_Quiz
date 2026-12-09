// quiz.cpp -- quiz generation, conducting and evaluation.
// Part 1 (Step 6): diagnostic quiz, conductQuiz, evaluateQuiz.
// Part 2 (Step 7): adaptive quiz (sorting levels, allocation, heap-driven selection).
#include "structures.h"
#include <iostream>
#include <iomanip>

// ---------------------------------------------------------------------------
// Diagnostic quiz: used for subtopics that have no performance data yet.
// ---------------------------------------------------------------------------

// Builds a quiz from the topic's UNASSESSED subtopics only: up to DIAGNOSTIC_PER_LEVEL
// unattempted questions for every level. On the first run that is every subtopic.
// Returns true if the quiz contains at least one question.
bool generateDiagnosticQuiz(int topicID, Quiz &quiz) {
    quiz.count = 0;
    if (topicID < 0 || topicID >= topicCount) {
        cout << "Cannot generate a diagnostic quiz: no valid topic.\n";
        return false;
    }

    for (int i = 0; i < topics[topicID].subtopicCount; i++) {
        const Subtopic &sub = subtopics[topics[topicID].subtopicIDs[i]];
        if (sub.isAssessed) {
            continue;                          // already has data: handled by adaptive quizzes
        }
        for (int level = 0; level < NUM_LEVELS; level++) {
            int picked = selectQuestions(sub.id, level, DIAGNOSTIC_PER_LEVEL, quiz);
            if (picked < DIAGNOSTIC_PER_LEVEL) {
                cout << "Note: only " << picked << " unattempted " << levelName(level)
                     << " question(s) left in " << sub.name << ".\n";
            }
        }
    }

    cout << "Diagnostic quiz generated: " << quiz.count << " question(s).\n";
    return quiz.count > 0;
}

// ---------------------------------------------------------------------------
// Conducting a quiz
// ---------------------------------------------------------------------------

// Shows every question and collects an answer for it.
void conductQuiz(Quiz &quiz) {
    // Test mode (A13), pattern 2 = "alternate": counts how many questions of each
    // subtopic/level have been answered in this quiz, so answers go correct, wrong, correct, ...
    int answeredSoFar[MAX_SUBTOPICS][NUM_LEVELS] = {{0}};

    for (int i = 0; i < quiz.count; i++) {
        int id = quiz.questionIDs[i];
        Question *q = findQuestionByID(id);
        if (q == nullptr) {
            quiz.answers[i] = -1;              // should never happen; counts as unanswered
            continue;
        }

        displayQuestion(id, i + 1, quiz.count);

        // ATTEMPT TRACKING: the question is marked attempted NOW, at the moment it is shown.
        // From here on it can never be selected again in this practice cycle, even if the
        // student quits half way through.
        q->attempted = true;

        if (testMode) {
            int pattern = testPattern[q->subtopicID][q->difficulty];
            int occurrence = answeredSoFar[q->subtopicID][q->difficulty];
            answeredSoFar[q->subtopicID][q->difficulty]++;

            bool giveCorrectAnswer;
            if (pattern == 0) {
                giveCorrectAnswer = false;                 // 0 = always wrong
            } else if (pattern == 2) {
                giveCorrectAnswer = (occurrence % 2 == 0); // 2 = correct, wrong, correct, ...
            } else {
                giveCorrectAnswer = true;                  // 1 = always correct
            }

            if (giveCorrectAnswer) {
                quiz.answers[i] = q->correctAnswer;
            } else {
                quiz.answers[i] = (q->correctAnswer + 1) % NUM_OPTIONS;   // a guaranteed wrong option
            }
            cout << "Your answer: " << static_cast<char>('A' + quiz.answers[i]) << " [test mode]\n";
        } else {
            quiz.answers[i] = readAnswer();    // validated input: always 0-3
        }
    }
}

// ---------------------------------------------------------------------------
// Evaluating a quiz
// ---------------------------------------------------------------------------

// Marks the quiz, updates the history of the levels that appeared, and refreshes the heap.
void evaluateQuiz(int topicID, Quiz &quiz) {
    if (quiz.count <= 0) {
        cout << "Nothing to evaluate: the quiz has no questions.\n";
        return;
    }

    // Results grouped by subtopic and difficulty, all starting at zero.
    int correctCount[MAX_SUBTOPICS][NUM_LEVELS] = {{0}};
    int attemptedCount[MAX_SUBTOPICS][NUM_LEVELS] = {{0}};
    int totalCorrect = 0;

    cout << "\n=== Quiz results ===\n";
    for (int i = 0; i < quiz.count; i++) {
        Question *q = findQuestionByID(quiz.questionIDs[i]);
        if (q == nullptr) {
            continue;
        }
        bool isCorrect = (quiz.answers[i] == q->correctAnswer);
        if (isCorrect) {
            cout << "Q" << (i + 1) << ": Correct\n";
            totalCorrect++;
            correctCount[q->subtopicID][q->difficulty]++;
        } else {
            cout << "Q" << (i + 1) << ": Incorrect (correct answer: "
                 << static_cast<char>('A' + q->correctAnswer) << ")\n";
        }
        attemptedCount[q->subtopicID][q->difficulty]++;
    }

    int totalIncorrect = quiz.count - totalCorrect;
    double scorePercent = static_cast<double>(totalCorrect) / static_cast<double>(quiz.count) * 100.0;
    cout << "\nCorrect: " << totalCorrect << "   Incorrect: " << totalIncorrect
         << "   Score: " << fixed << setprecision(2) << scorePercent << "%\n";

    // Update the history ONLY for levels that appeared in this quiz (attempted > 0).
    // A level that was not in the quiz keeps its old history untouched: it is not given a
    // fake 0/0 result, which would push its real previous result out of the two-quiz window.
    for (int s = 0; s < subtopicCount; s++) {
        for (int level = 0; level < NUM_LEVELS; level++) {
            if (attemptedCount[s][level] > 0) {
                updatePerformance(s, level, correctCount[s][level], attemptedCount[s][level]);
            }
        }
    }
    recalculateTopicPriorities(topicID);

    // A14: the very first heap is built by repeated insertion; every later one bottom-up.
    if (priorityHeap.size == 0) {
        createHeapByInsertion(priorityHeap, topicID);
    } else {
        rebuildHeap(priorityHeap, topicID);
    }

    displayPerformanceReport(topicID);
    displayHeap(priorityHeap);
}

// ---------------------------------------------------------------------------
// Adaptive quiz (Step 7): the heap picks the weakest subtopics; inside each one,
// most questions go to its weakest difficulty level.
// ---------------------------------------------------------------------------

// Fills order[] with the three levels, highest priority (weakest) first.
// A7: an UNASSESSED level ranks above everything, so it gets the key 101 (real priorities
// never exceed 100). It is never treated as priority 0.
void sortDifficultiesByPriority(const Subtopic &subtopic, int order[NUM_LEVELS]) {
    double key[NUM_LEVELS];
    for (int level = 0; level < NUM_LEVELS; level++) {
        order[level] = level;                  // start in the order Easy, Medium, Hard
        key[level] = subtopic.levels[level].isAssessed ? subtopic.levels[level].priority : 101.0;
    }

    // Insertion sort, descending. An item moves ahead of its neighbour ONLY if its key is
    // greater by more than EPSILON. Equal items are never swapped, so ties keep the order
    // Easy, Medium, Hard.
    for (int i = 1; i < NUM_LEVELS; i++) {
        int current = order[i];
        int j = i - 1;
        while (j >= 0 && key[current] > key[order[j]] + EPSILON) {
            order[j + 1] = order[j];           // shift the weaker level one place to the right
            j--;
        }
        order[j + 1] = current;
    }
}

// Splits `needed` questions into the three share targets (60% / 20% / 20% by default).
// targets[0] belongs to the highest-priority level, targets[1] to the second, targets[2] to the third.
static void computeTargets(int needed, int targets[NUM_LEVELS]) {
    if (needed < 0) {
        needed = 0;
    }
    targets[1] = needed * SECOND_SHARE_PERCENT / 100;   // second level: 20%  (1 of 5)
    targets[2] = needed * THIRD_SHARE_PERCENT / 100;    // third level:  20%  (1 of 5)
    targets[0] = needed - targets[1] - targets[2];      // first level gets the rest (3 of 5)
}

// Decides how many questions each level gives. Both arrays are in the SORTED order
// (highest priority first). Returns the total number of questions allocated.
//
// Example: needed = 5, available = {2, 5, 5}
//   targets            = 3 / 1 / 1
//   Pass 1: level 1 wants 3 but has 2 -> takes 2, carries 1 forward
//           level 2 wants 1 + 1 carried = 2, has 5 -> takes 2
//           level 3 wants 1, has 5 -> takes 1            => 2 / 2 / 1, total 5
int computeAllocation(int needed, const int available[NUM_LEVELS], int allocated[NUM_LEVELS]) {
    int targets[NUM_LEVELS];
    computeTargets(needed, targets);

    // Pass 1: go through the levels in order. Each takes as much of (its target + anything
    // carried over from earlier levels) as it has available, and carries the shortfall on.
    int carried = 0;
    for (int i = 0; i < NUM_LEVELS; i++) {
        int wanted = targets[i] + carried;
        int taken = (wanted < available[i]) ? wanted : available[i];
        allocated[i] = taken;
        carried = wanted - taken;
    }

    // Pass 2: if anything is still unplaced (the last levels were short), give it to any
    // level that still has spare questions, in sorted order.
    int leftover = carried;
    for (int i = 0; i < NUM_LEVELS && leftover > 0; i++) {
        int spare = available[i] - allocated[i];
        int extra = (leftover < spare) ? leftover : spare;
        allocated[i] += extra;
        leftover -= extra;
    }

    int total = 0;
    for (int i = 0; i < NUM_LEVELS; i++) {
        total += allocated[i];
    }
    return total;
}

// Adds up to `needed` questions of one subtopic to the quiz, weakest level first.
// Returns how many were added (0 means the subtopic is exhausted and was skipped).
static int addAdaptiveQuestions(int subtopicID, int needed, Quiz &quiz) {
    if (subtopicID < 0 || subtopicID >= subtopicCount) {
        return 0;
    }
    const Subtopic &sub = subtopics[subtopicID];

    // 1. Sort the levels and count the questions still available at each.
    int order[NUM_LEVELS];
    sortDifficultiesByPriority(sub, order);
    int available[NUM_LEVELS];
    for (int i = 0; i < NUM_LEVELS; i++) {
        available[i] = countUnattempted(subtopicID, order[i]);
    }

    // 2. Compute the allocation.
    int allocated[NUM_LEVELS];
    int total = computeAllocation(needed, available, allocated);

    // 3. Nothing left in this subtopic: skip it.
    if (total == 0) {
        cout << sub.name << " has no unattempted questions left and was skipped.\n";
        return 0;
    }

    // 4. Print the plan, e.g. "Plan for Graphs: Hard(100.00) x3, Medium(33.33) x1, Easy(0.00) x1".
    cout << "Plan for " << sub.name << ": ";
    bool firstItem = true;
    for (int i = 0; i < NUM_LEVELS; i++) {
        if (allocated[i] == 0) {
            continue;
        }
        if (!firstItem) {
            cout << ", ";
        }
        firstItem = false;
        cout << levelName(order[i]) << "(";
        if (sub.levels[order[i]].isAssessed) {
            cout << fixed << setprecision(2) << sub.levels[order[i]].priority;
        } else {
            cout << "unassessed";
        }
        cout << ") x" << allocated[i];
    }
    cout << "\n";

    // 5. Note every level that had fewer questions than its target.
    int targets[NUM_LEVELS];
    computeTargets(needed, targets);
    for (int i = 0; i < NUM_LEVELS; i++) {
        if (available[i] < targets[i]) {
            cout << "  Note: " << levelName(order[i]) << " has only " << available[i]
                 << " unattempted question(s) (target " << targets[i] << ").\n";
        }
    }

    // 6. Select the questions, weakest level first.
    int added = 0;
    for (int i = 0; i < NUM_LEVELS; i++) {
        added += selectQuestions(subtopicID, order[i], allocated[i], quiz);
    }
    return added;
}

// Builds an adaptive quiz: take the weakest subtopics from the heap, one after another.
bool generateAdaptiveQuiz(int topicID, Quiz &quiz) {
    quiz.count = 0;
    if (topicID < 0 || topicID >= topicCount) {
        cout << "Cannot generate an adaptive quiz: no valid topic.\n";
        return false;
    }
    if (priorityHeap.size == 0) {
        cout << "The heap is empty: take a diagnostic quiz first.\n";
        return false;
    }

    // A9: work on a COPY. Extracting from the copy leaves the real heap complete.
    MaxHeap heapCopy = priorityHeap;

    int subtopicsUsed = 0;
    while (subtopicsUsed < MAX_SUBTOPICS_PER_QUIZ && heapCopy.size > 0
           && quiz.count < MAX_ADAPTIVE_QUESTIONS) {
        HeapNode weakest;
        extractMax(heapCopy, weakest);         // the root is the weakest remaining subtopic
        verifyHeap(heapCopy, "extraction");

        int room = MAX_ADAPTIVE_QUESTIONS - quiz.count;
        int needed = (QUESTIONS_PER_SUBTOPIC < room) ? QUESTIONS_PER_SUBTOPIC : room;

        cout << "Next weakest subtopic: " << subtopics[weakest.subtopicID].name
             << " (priority " << fixed << setprecision(2) << weakest.priority << ")\n";
        int added = addAdaptiveQuestions(weakest.subtopicID, needed, quiz);
        if (added > 0) {
            subtopicsUsed++;                   // only a subtopic that gave questions uses a slot
        }
        // An exhausted subtopic is skipped and does NOT use a slot: the loop simply takes the
        // next-weakest one.
    }

    if (quiz.count == 0) {
        cout << "No questions are left for this topic. Reset the practice cycle to start again.\n";
        return false;
    }
    cout << "Adaptive quiz generated: " << quiz.count << " question(s) from "
         << subtopicsUsed << " subtopic(s).\n";
    return true;
}
