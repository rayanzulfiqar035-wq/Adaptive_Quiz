// performance.cpp -- rolling two-quiz history, difficulty priority, subtopic priority, report.
//
// FORMULAS
//   Difficulty priority    = 100 - (total correct / total attempted * 100)
//                            using the valid history slots only. Higher = weaker.
//   Overall subtopic prio. = average of the ASSESSED difficulty priorities only.
//   No attempts            -> NOT_ASSESSED. Never divide by zero, never use 0 for missing data.
//
// ROLLING WINDOW (A6): slot [0] = previous quiz, slot [1] = latest quiz.
//
// WORKED EXAMPLE (Graphs): Easy 3/3, Medium 1/3, Hard 0/3
//   Easy   = 100 - 3/3*100 =   0.00
//   Medium = 100 - 1/3*100 =  66.67
//   Hard   = 100 - 0/3*100 = 100.00
//   Overall = (0 + 66.67 + 100) / 3 = 55.56
//
// WHY AN UNASSESSED LEVEL IS LEFT OUT (Easy 2/2, Medium 1/2, Hard has no data):
//   Easy = 0, Medium = 50. Only 2 levels are assessed, so the average is (0 + 50) / 2 = 25.00.
//   Counting the missing Hard level as 0 would give (0 + 50 + 0) / 3 = 16.67, which would
//   wrongly say the student is stronger than the evidence shows.
#include "structures.h"
#include <iostream>
#include <iomanip>

// Clears both history slots of every level and marks everything unassessed.
void initializePerformanceRecords() {
    for (int s = 0; s < subtopicCount; s++) {
        for (int level = 0; level < NUM_LEVELS; level++) {
            Difficulty &slot = subtopics[s].levels[level];
            for (int h = 0; h < HISTORY_SIZE; h++) {
                slot.correct[h] = 0;
                slot.attempted[h] = 0;
            }
            slot.historyCount = 0;
            slot.priority = NOT_ASSESSED;
            slot.isAssessed = false;
        }
        subtopics[s].overallPriority = NOT_ASSESSED;
        subtopics[s].isAssessed = false;
    }
}

// Priority of one level, calculated ONLY from the valid history slots.
// Stores the result in the level (priority, isAssessed) and returns it.
double calculateDifficultyPriority(Difficulty &level) {
    int totalCorrect = 0;
    int totalAttempted = 0;

    // historyCount == 1 -> only slot [1] (the latest quiz) is valid.
    // historyCount == 2 -> slots [0] and [1] are both valid.
    int firstSlot = HISTORY_SIZE - level.historyCount;
    for (int h = firstSlot; h < HISTORY_SIZE; h++) {
        totalCorrect += level.correct[h];
        totalAttempted += level.attempted[h];
    }

    if (level.historyCount == 0 || totalAttempted == 0) {
        level.priority = NOT_ASSESSED;        // no data: never divide by zero (A8)
        level.isAssessed = false;
        return level.priority;
    }

    // A4: cast to double BEFORE dividing, otherwise 1/3 would become 0.
    double accuracyPercent = static_cast<double>(totalCorrect) / static_cast<double>(totalAttempted) * 100.0;
    level.priority = 100.0 - accuracyPercent;
    level.isAssessed = true;
    return level.priority;
}

// Adds one quiz result to a level's rolling window and recalculates its priority.
void recordResult(Difficulty &level, int correct, int attempted) {
    if (attempted == 0) {
        return;                               // the level was not in this quiz: history unchanged
    }
    if (attempted < 0 || correct < 0 || correct > attempted) {
        printNote("Ignored an impossible result (" + to_string(correct) + "/" + to_string(attempted) + ").");
        return;
    }

    // Rolling window:
    // (1) the latest quiz becomes the previous quiz  [0] <- [1]
    level.correct[0] = level.correct[1];
    level.attempted[0] = level.attempted[1];
    // (2) store the new result in the latest slot    [1] <- new
    level.correct[1] = correct;
    level.attempted[1] = attempted;
    // (3) one more valid slot, but never more than the window size
    if (level.historyCount < HISTORY_SIZE) {
        level.historyCount++;
    }
    // (4) the priority is always recalculated from the slots, never edited directly
    calculateDifficultyPriority(level);
}

// Records a result for one subtopic level after checking the IDs.
void updatePerformance(int subtopicID, int level, int correct, int attempted) {
    if (subtopicID < 0 || subtopicID >= subtopicCount) {
        cout << "updatePerformance: invalid subtopic ID " << subtopicID << ".\n";
        return;
    }
    if (level < 0 || level >= NUM_LEVELS) {
        cout << "updatePerformance: invalid level " << level << ".\n";
        return;
    }
    recordResult(subtopics[subtopicID].levels[level], correct, attempted);
}

// Recalculates all three level priorities, then averages the ASSESSED ones only.
double calculateSubtopicPriority(Subtopic &subtopic) {
    double sum = 0.0;
    int assessedLevels = 0;
    for (int level = 0; level < NUM_LEVELS; level++) {
        double p = calculateDifficultyPriority(subtopic.levels[level]);
        if (subtopic.levels[level].isAssessed) {   // skip NOT_ASSESSED levels completely
            sum += p;
            assessedLevels++;
        }
    }
    if (assessedLevels == 0) {
        subtopic.overallPriority = NOT_ASSESSED;   // goes to the diagnostic quiz, not the heap
        subtopic.isAssessed = false;
    } else {
        subtopic.overallPriority = sum / static_cast<double>(assessedLevels);
        subtopic.isAssessed = true;
    }
    return subtopic.overallPriority;
}

// Recalculates the priority of every subtopic that belongs to the topic.
void recalculateTopicPriorities(int topicID) {
    if (topicID < 0 || topicID >= topicCount) {
        return;
    }
    for (int i = 0; i < topics[topicID].subtopicCount; i++) {
        calculateSubtopicPriority(subtopics[topics[topicID].subtopicIDs[i]]);
    }
}

// True if at least one subtopic of the topic has been assessed.
bool topicHasRecords(int topicID) {
    if (topicID < 0 || topicID >= topicCount) {
        return false;
    }
    for (int i = 0; i < topics[topicID].subtopicCount; i++) {
        if (subtopics[topics[topicID].subtopicIDs[i]].isAssessed) {
            return true;
        }
    }
    return false;
}

// Prints "correct/attempted" for one history slot.
static string slotText(const Difficulty &level, int slot) {
    return to_string(level.correct[slot]) + "/" + to_string(level.attempted[slot]);
}

// Prints the performance report for a topic: one block per subtopic.
// Columns: Previous / Latest = correct/attempted of the last two quizzes, Window = quizzes in use
// (of 2), Total = correct/attempted inside the window, Priority = 0-100 (higher = weaker).
void displayPerformanceReport(int topicID) {
    if (topicID < 0 || topicID >= topicCount) {
        printNote("No topic selected.");
        return;
    }
    printTitle("PERFORMANCE REPORT", topics[topicID].name);
    printNote("Priority = 100 - accuracy over the last two quizzes (higher = weaker).");

    for (int i = 0; i < topics[topicID].subtopicCount; i++) {
        const Subtopic &sub = subtopics[topics[topicID].subtopicIDs[i]];
        cout << "\n  " << sub.name;
        if (sub.isAssessed) {
            cout << "   -   overall priority " << fixed << setprecision(2) << sub.overallPriority
                 << "  " << makeBar(sub.overallPriority / 100.0, 20);
        } else {
            cout << "   -   not assessed yet";
        }
        cout << "\n";
        printRule('-');
        cout << "  " << left << setw(9) << "Level" << setw(10) << "Previous" << setw(9) << "Latest"
             << setw(8) << "Window" << setw(8) << "Total" << "Priority\n";
        for (int level = 0; level < NUM_LEVELS; level++) {
            const Difficulty &lv = sub.levels[level];
            // The previous quiz exists only when two slots are valid; the latest when at least one.
            string prevText = (lv.historyCount >= 2) ? slotText(lv, 0) : "-";
            string latestText = (lv.historyCount >= 1) ? slotText(lv, 1) : "-";
            int totalCorrect = 0, totalAttempted = 0;
            for (int h = HISTORY_SIZE - lv.historyCount; h < HISTORY_SIZE; h++) {
                totalCorrect += lv.correct[h];
                totalAttempted += lv.attempted[h];
            }
            string historyText = (lv.historyCount > 0)
                ? to_string(totalCorrect) + "/" + to_string(totalAttempted) : "-";
            string windowText = to_string(lv.historyCount) + "/" + to_string(HISTORY_SIZE);

            cout << "  " << left << setw(9) << levelName(level)
                 << setw(10) << prevText << setw(9) << latestText
                 << setw(8) << windowText << setw(8) << historyText;
            if (lv.isAssessed) {
                cout << setw(10) << fixed << setprecision(2) << lv.priority
                     << makeBar(lv.priority / 100.0, 10) << "\n";
            } else {
                cout << "not assessed\n";
            }
        }
    }
    cout << "\n";
}
