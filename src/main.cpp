// main.cpp -- global data, input validation, menus and main().
//
// STAGES (the application workflow)
//   Stage 1: initializeData()        load and organise the data
//   Stage 2: selectTopic()           choose a topic, build or reset the heap
//   Stages 3-7: startPractice()      diagnostic or adaptive quiz -> conduct -> evaluate
//   Stage 8: mainMenu()              repeat until the user exits
#include "structures.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>

// ---------------------------------------------------------------------------
// Global definitions (declared extern in structures.h)
// ---------------------------------------------------------------------------
Question questionBank[MAX_QUESTIONS];
int      questionCount = 0;
Topic    topics[MAX_TOPICS];
int      topicCount = 0;
Subtopic subtopics[MAX_SUBTOPICS];
int      subtopicCount = 0;
MaxHeap  priorityHeap = {};                  // zero-initialised: size 0
int      currentTopicID = -1;                // -1 = no topic selected yet

// ---------------------------------------------------------------------------
// Input helpers
// ---------------------------------------------------------------------------

// Removes spaces, tabs and line endings from both ends of a string.
static string trim(const string &text) {
    const string whitespace = " \t\r\n";
    size_t first = text.find_first_not_of(whitespace);
    if (first == string::npos) {
        return "";                            // the string was empty or only whitespace
    }
    size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

// Reads one line. At the end of input (Ctrl+D, Ctrl+Z, or the end of piped input)
// it prints a message and exits cleanly instead of looping forever.
static string readLine() {
    string line;
    if (!getline(cin, line)) {
        cout << "\n\n  End of input reached. Goodbye!\n\n";
        exit(0);
    }
    return trim(line);
}

// Asks until the user types a whole number between minValue and maxValue.
// Only digits are accepted, at most 6 of them (so the number can never overflow).
int readIntInRange(const string &prompt, int minValue, int maxValue) {
    while (true) {
        cout << "\n  > " << prompt;
        string text = readLine();

        if (text.empty()) {
            printError("Invalid input: please type a number.");
            continue;
        }
        if (text.size() > 6) {
            printError("Invalid input: the number is too long.");
            continue;
        }
        bool onlyDigits = true;
        int value = 0;
        for (size_t i = 0; i < text.size(); i++) {
            if (text[i] < '0' || text[i] > '9') {
                onlyDigits = false;
                break;
            }
            value = value * 10 + (text[i] - '0');
        }
        if (!onlyDigits) {
            printError("Invalid input: use digits only.");
            continue;
        }
        if (value < minValue || value > maxValue) {
            printError("Invalid input: choose a number from " + to_string(minValue) + " to " + to_string(maxValue) + ".");
            continue;
        }
        return value;
    }
}

// Asks until the user types A-D, a-d or 1-4. Returns the option index 0-3 (A11).
int readAnswer() {
    while (true) {
        cout << "\n  > Your answer (A-D or 1-4): ";
        string text = readLine();
        if (text.size() == 1) {
            char c = text[0];
            if (c >= 'A' && c <= 'D') {
                return c - 'A';
            }
            if (c >= 'a' && c <= 'd') {
                return c - 'a';
            }
            if (c >= '1' && c <= '4') {
                return c - '1';
            }
        }
        printError("Invalid answer: type A, B, C, D (or 1, 2, 3, 4).");
    }
}

// ---------------------------------------------------------------------------
// Stage 1: data initialisation
// ---------------------------------------------------------------------------
void initializeData() {
    loadSampleData();                         // topics, subtopics and questions
    categorizeQuestions();                    // sort question IDs into subtopic/level lists
    initializePerformanceRecords();           // every history slot empty, everything unassessed
    priorityHeap.size = 0;                    // empty heap
    for (int i = 0; i < questionCount; i++) {
        questionBank[i].attempted = false;    // nothing attempted yet
    }
    currentTopicID = -1;

    printNote("Loaded " + to_string(topicCount) + " topics, " + to_string(subtopicCount)
             + " subtopics and " + to_string(questionCount) + " questions.");
}

// ---------------------------------------------------------------------------
// Stage 2: topic selection
// ---------------------------------------------------------------------------
void selectTopic() {
    if (topicCount == 0) {
        printError("There are no topics to choose from.");
        return;
    }
    printTitle("SELECT A TOPIC");
    for (int t = 0; t < topicCount; t++) {
        int questionsInTopic = 0;
        for (int q = 0; q < questionCount; q++) {
            if (questionBank[q].topicID == t) {
                questionsInTopic++;
            }
        }
        string label = topics[t].name;
        if (label.size() < 24) label += string(24 - label.size(), ' ');   // align the counts
        printMenuItem(t + 1, label + to_string(topics[t].subtopicCount) + " subtopics, "
                                   + to_string(questionsInTopic) + " questions");
    }
    int choice = readIntInRange("Choose a topic: ", 1, topicCount);
    currentTopicID = choice - 1;
    const Topic &topic = topics[currentTopicID];

    // Show how many questions each subtopic has, per difficulty.
    printSection("Topic: " + topic.name);
    cout << "  " << left << setw(26) << "Subtopic" << right << setw(6) << "Easy" << setw(8) << "Medium"
         << setw(6) << "Hard" << setw(7) << "Total" << "\n";
    for (int i = 0; i < topic.subtopicCount; i++) {
        int subtopicID = topic.subtopicIDs[i];
        int ids[MAX_QUESTIONS];
        int total = getQuestionsBySubtopic(subtopicID, ids, MAX_QUESTIONS);
        int perLevel[NUM_LEVELS] = {0, 0, 0};
        for (int k = 0; k < total; k++) {
            perLevel[questionBank[ids[k]].difficulty]++;
        }
        cout << "  " << left << setw(26) << subtopics[subtopicID].name << right
             << setw(6) << perLevel[EASY] << setw(8) << perLevel[MEDIUM]
             << setw(6) << perLevel[HARD] << setw(7) << total << "\n";
    }
    cout << left;

    // A3: the heap holds ONLY this topic's subtopics.
    if (topicHasRecords(currentTopicID)) {
        rebuildHeap(priorityHeap, currentTopicID);
    } else {
        priorityHeap.size = 0;
        printNote("No performance records yet: a diagnostic quiz will be given first.");
    }
    startPractice();
}

// ---------------------------------------------------------------------------
// Stages 3-7: one practice session (a diagnostic or an adaptive quiz)
// ---------------------------------------------------------------------------
void startPractice() {
    if (currentTopicID < 0) {
        selectTopic();                        // selectTopic() calls startPractice() itself
        return;
    }
    // A diagnostic is needed while an unassessed subtopic still has unattempted questions.
    bool needDiagnostic = false;
    const Topic &topic = topics[currentTopicID];
    for (int i = 0; i < topic.subtopicCount && !needDiagnostic; i++) {
        const Subtopic &sub = subtopics[topic.subtopicIDs[i]];
        if (sub.isAssessed) {
            continue;
        }
        for (int level = 0; level < NUM_LEVELS; level++) {
            if (countUnattempted(sub.id, level) > 0) {
                needDiagnostic = true;
                break;
            }
        }
    }

    Quiz quiz;
    quiz.count = 0;
    if (needDiagnostic) {
        printTitle("DIAGNOSTIC QUIZ", topic.name);
        if (!generateDiagnosticQuiz(currentTopicID, quiz)) {
            return;
        }
    } else {
        if (priorityHeap.size == 0) {
            printNote("No questions are left and there is no performance data.");
            printNote("Use the menu to reset the practice cycle.");
            return;
        }
        printTitle("ADAPTIVE QUIZ", topic.name);
        if (!generateAdaptiveQuiz(currentTopicID, quiz)) {
            return;
        }
    }
    conductQuiz(quiz);
    evaluateQuiz(currentTopicID, quiz);
}

// Clears the attempted flag of every question in the topic. Performance history is KEPT.
void resetPracticeCycle(int topicID) {
    if (topicID < 0 || topicID >= topicCount) {
        printNote("Select a topic first (menu option 2).");
        return;
    }
    int resetCount = 0;
    for (int i = 0; i < questionCount; i++) {
        if (questionBank[i].topicID == topicID && questionBank[i].attempted) {
            questionBank[i].attempted = false;
            resetCount++;
        }
    }
    printNote("Practice cycle reset: " + to_string(resetCount) + " question(s) can be asked again.");
    printNote("Your performance history was kept.");
}

// ---------------------------------------------------------------------------
// Stage 8: the main menu loop
// ---------------------------------------------------------------------------
void mainMenu() {
    while (true) {
        printTitle("MAIN MENU", currentTopicID >= 0 ? "Topic: " + topics[currentTopicID].name : "No topic selected");
        printMenuItem(1, "Continue practising");
        printMenuItem(2, "Select another topic");
        printMenuItem(3, "Performance report");
        printMenuItem(4, "View Max Heap");
        printMenuItem(5, "Reset practice cycle");
        printMenuItem(0, "Exit");
        int choice = readIntInRange("Choose: ", 0, 5);

        if (choice == 0) {
            cout << "\n  Goodbye! Keep practising.\n\n";
            return;
        } else if (choice == 1) {
            startPractice();
        } else if (choice == 2) {
            selectTopic();
        } else if (choice == 3) {
            if (currentTopicID < 0) printNote("Select a topic first (menu option 2).");
            else displayPerformanceReport(currentTopicID);
        } else if (choice == 4) {
            if (currentTopicID < 0) printNote("Select a topic first (menu option 2).");
            else displayHeap(priorityHeap);
        } else {
            resetPracticeCycle(currentTopicID);
        }
    }
}

// The start-up banner.
static void printBanner() {
    cout << "\n";
    printRule('=');
    cout << "  ADAPTIVE QUIZ GENERATOR\n"
         << "  Weak-topic practice driven by a custom Max Heap\n";
    printRule('=');
}

int main() {
    printBanner();
    initializeData();
    mainMenu();
    return 0;
}
