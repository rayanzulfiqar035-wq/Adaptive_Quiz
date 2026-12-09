// main.cpp -- global data, input validation, menus and main().
//
// STAGES (the application workflow)
//   Stage 1: initializeData()        load and organise the data
//   Stage 2: selectTopic()           choose a topic, build or reset the heap
//   Stages 3-7: startPractice()      diagnostic or adaptive quiz -> conduct -> evaluate
//   Stage 8: mainMenu()              repeat until the user exits
#include "structures.h"
#include <iostream>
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
bool     testMode = false;
int      testPattern[MAX_SUBTOPICS][NUM_LEVELS] = {{0}};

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

// Reads one line. At the end of input (Ctrl+D, Ctrl+Z, or the end of a piped test file)
// it prints a message and exits cleanly instead of looping forever.
static string readLine() {
    string line;
    if (!getline(cin, line)) {
        cout << "\nEnd of input reached. Goodbye!\n";
        exit(0);
    }
    return trim(line);
}

// Asks until the user types a whole number between minValue and maxValue.
// Only digits are accepted, at most 6 of them (so the number can never overflow).
int readIntInRange(const string &prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;
        string text = readLine();

        if (text.empty()) {
            cout << "Invalid input: please type a number.\n";
            continue;
        }
        if (text.size() > 6) {
            cout << "Invalid input: the number is too long.\n";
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
            cout << "Invalid input: use digits only.\n";
            continue;
        }
        if (value < minValue || value > maxValue) {
            cout << "Invalid input: choose a number from " << minValue << " to " << maxValue << ".\n";
            continue;
        }
        return value;
    }
}

// Asks until the user types A-D, a-d or 1-4. Returns the option index 0-3 (A11).
int readAnswer() {
    while (true) {
        cout << "Your answer (A-D or 1-4): ";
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
        cout << "Invalid answer: type A, B, C, D (or 1, 2, 3, 4).\n";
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
    for (int s = 0; s < MAX_SUBTOPICS; s++) {
        for (int level = 0; level < NUM_LEVELS; level++) {
            testPattern[s][level] = 1;        // default test pattern: always correct
        }
    }
    currentTopicID = -1;
    testMode = false;

    cout << "Loaded " << topicCount << " topic(s), " << subtopicCount << " subtopic(s) and "
         << questionCount << " questions.\n";
}

// ---------------------------------------------------------------------------
// Stage 2: topic selection
// ---------------------------------------------------------------------------
void selectTopic() {
    if (topicCount == 0) {
        cout << "There are no topics to choose from.\n";
        return;
    }
    cout << "\nAvailable topics:\n";
    for (int t = 0; t < topicCount; t++) {
        cout << "  " << (t + 1) << ". " << topics[t].name << "\n";
    }
    int choice = readIntInRange("Choose a topic: ", 1, topicCount);
    currentTopicID = choice - 1;
    const Topic &topic = topics[currentTopicID];
    cout << "\nTopic selected: " << topic.name << "\n";

    // Show how many questions each subtopic has, per difficulty.
    for (int i = 0; i < topic.subtopicCount; i++) {
        int subtopicID = topic.subtopicIDs[i];
        int ids[MAX_QUESTIONS];
        int total = getQuestionsBySubtopic(subtopicID, ids, MAX_QUESTIONS);
        int perLevel[NUM_LEVELS] = {0, 0, 0};
        for (int k = 0; k < total; k++) {
            perLevel[questionBank[ids[k]].difficulty]++;
        }
        cout << "  " << subtopics[subtopicID].name << ": " << total << " questions (Easy "
             << perLevel[EASY] << ", Medium " << perLevel[MEDIUM] << ", Hard "
             << perLevel[HARD] << ")\n";
    }

    // A3: the heap holds ONLY this topic's subtopics.
    if (topicHasRecords(currentTopicID)) {
        rebuildHeap(priorityHeap, currentTopicID);
    } else {
        priorityHeap.size = 0;
        cout << "No performance records yet: a diagnostic quiz will be given first.\n";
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
    if (testMode) {
        cout << "[Test mode is ON: answers are chosen automatically.]\n";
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
        cout << "\n--- Diagnostic quiz ---\n";
        if (!generateDiagnosticQuiz(currentTopicID, quiz)) {
            return;
        }
    } else {
        if (priorityHeap.size == 0) {
            cout << "No questions are left and there is no performance data.\n"
                 << "Use the menu to reset the practice cycle.\n";
            return;
        }
        cout << "\n--- Adaptive quiz ---\n";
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
        cout << "Select a topic first.\n";
        return;
    }
    int resetCount = 0;
    for (int i = 0; i < questionCount; i++) {
        if (questionBank[i].topicID == topicID && questionBank[i].attempted) {
            questionBank[i].attempted = false;
            resetCount++;
        }
    }
    cout << "Practice cycle reset: " << resetCount << " question(s) can be asked again. "
         << "Your performance history was kept.\n";
}

// ---------------------------------------------------------------------------
// Test mode menu (A13)
// ---------------------------------------------------------------------------

// Sets one subtopic's patterns (Easy, Medium, Hard) if that subtopic exists.
static void setPattern(int subtopicID, int easy, int medium, int hard) {
    if (subtopicID < 0 || subtopicID >= subtopicCount) {
        return;
    }
    testPattern[subtopicID][EASY] = easy;
    testPattern[subtopicID][MEDIUM] = medium;
    testPattern[subtopicID][HARD] = hard;
}

static const char *patternName(int pattern) {
    if (pattern == 0) return "always wrong";
    if (pattern == 2) return "alternate";
    return "always correct";
}

static void showPatterns() {
    cout << "\nTest patterns (0 = always wrong, 1 = always correct, 2 = alternate):\n";
    for (int s = 0; s < subtopicCount; s++) {
        cout << "  " << subtopics[s].name
             << ": Easy " << testPattern[s][EASY] << " (" << patternName(testPattern[s][EASY]) << "), Medium "
             << testPattern[s][MEDIUM] << " (" << patternName(testPattern[s][MEDIUM]) << "), Hard "
             << testPattern[s][HARD] << " (" << patternName(testPattern[s][HARD]) << ")\n";
    }
}

void testModeMenu() {
    while (true) {
        cout << "\n=== Test mode settings (currently " << (testMode ? "ON" : "OFF") << ") ===\n"
             << "1. Turn test mode on/off\n"
             << "2. Set the pattern for one subtopic\n"
             << "3. Show all patterns\n"
             << "4. Preset: weak in Graphs\n"
             << "5. Preset: everything correct\n"
             << "6. Preset: Trees and Hashing equal\n"
             << "0. Back\n";
        int choice = readIntInRange("Choose: ", 0, 6);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            testMode = !testMode;
            cout << "Test mode is now " << (testMode ? "ON" : "OFF") << ".\n";
        } else if (choice == 2) {
            if (subtopicCount == 0) {
                cout << "There are no subtopics.\n";
                continue;
            }
            for (int s = 0; s < subtopicCount; s++) {
                cout << "  " << (s + 1) << ". " << subtopics[s].name << "\n";
            }
            int s = readIntInRange("Subtopic: ", 1, subtopicCount) - 1;
            for (int level = 0; level < NUM_LEVELS; level++) {
                string prompt = string(levelName(level)) + " pattern (0 wrong, 1 correct, 2 alternate): ";
                testPattern[s][level] = readIntInRange(prompt, 0, 2);
            }
            cout << subtopics[s].name << " set.\n";
        } else if (choice == 3) {
            showPatterns();
        } else if (choice == 4) {
            // Trees 1,1,1 / Graphs 1,2,0 / Hashing 1,1,2  -> Graphs is the weakest.
            setPattern(0, 1, 1, 1);
            setPattern(1, 1, 2, 0);
            setPattern(2, 1, 1, 2);
            cout << "Preset applied: weak in Graphs.\n";
        } else if (choice == 5) {
            for (int s = 0; s < subtopicCount; s++) {
                setPattern(s, 1, 1, 1);
            }
            cout << "Preset applied: everything correct.\n";
        } else {
            // Trees 1,1,0 / Graphs 1,1,1 / Hashing 1,1,0 -> Trees and Hashing tie.
            setPattern(0, 1, 1, 0);
            setPattern(1, 1, 1, 1);
            setPattern(2, 1, 1, 0);
            cout << "Preset applied: Trees and Hashing equal.\n";
        }
    }
}

// ---------------------------------------------------------------------------
// Stage 8: the main menu loop
// ---------------------------------------------------------------------------
void mainMenu() {
    while (true) {
        cout << "\n=== Main menu ===";
        if (currentTopicID >= 0) {
            cout << "  [Topic: " << topics[currentTopicID].name << "]";
        }
        cout << "\n1. Continue practising\n"
             << "2. Select another topic\n"
             << "3. Performance report\n"
             << "4. View Max Heap\n"
             << "5. Reset practice cycle\n"
             << "6. Test mode settings\n"
             << "7. Run self-tests\n"
             << "0. Exit\n";
        int choice = readIntInRange("Choose: ", 0, 7);

        if (choice == 0) {
            cout << "Goodbye!\n";
            return;
        } else if (choice == 1) {
            startPractice();
        } else if (choice == 2) {
            selectTopic();
        } else if (choice == 3) {
            if (currentTopicID < 0) cout << "Select a topic first.\n";
            else displayPerformanceReport(currentTopicID);
        } else if (choice == 4) {
            if (currentTopicID < 0) cout << "Select a topic first.\n";
            else displayHeap(priorityHeap);
        } else if (choice == 5) {
            resetPracticeCycle(currentTopicID);
        } else if (choice == 6) {
            testModeMenu();
        } else {
            runSelfTests();
        }
    }
}

int main() {
    cout << "==============================================\n"
         << "  Adaptive Quiz Generator (custom Max Heap)\n"
         << "==============================================\n";
    initializeData();
    mainMenu();
    return 0;
}
