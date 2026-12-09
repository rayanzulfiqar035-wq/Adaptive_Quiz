// selftest.cpp -- automated checks (menu option 7).
// Every check works on LOCAL structures only, so the student's real data is never changed.
// Each line prints PASS or FAIL together with the expected and the actual value.
#include "structures.h"
#include <iostream>
#include <iomanip>

static int checksRun = 0;
static int checksFailed = 0;

static void report(bool passed, const string &name, const string &expected, const string &actual) {
    checksRun++;
    if (!passed) {
        checksFailed++;
    }
    cout << (passed ? "  PASS  " : "  FAIL  ") << name
         << "   expected: " << expected << "   actual: " << actual << "\n";
}

static string num(double value) {
    // Two decimals, built without changing the stream flags of cout.
    long long hundredths = static_cast<long long>(value * 100.0 + (value >= 0 ? 0.5 : -0.5));
    bool negative = hundredths < 0;
    if (negative) {
        hundredths = -hundredths;
    }
    string text = to_string(hundredths / 100) + ".";
    int cents = static_cast<int>(hundredths % 100);
    text += (cents < 10 ? "0" : "") + to_string(cents);
    return (negative ? "-" : "") + text;
}

static void checkNumber(const string &name, double expected, double actual) {
    double difference = expected - actual;
    if (difference < 0) {
        difference = -difference;
    }
    report(difference < 0.005, name, num(expected), num(actual));
}

static void checkInt(const string &name, int expected, int actual) {
    report(expected == actual, name, to_string(expected), to_string(actual));
}

static void checkBool(const string &name, bool expected, bool actual) {
    report(expected == actual, name, expected ? "true" : "false", actual ? "true" : "false");
}

// Gives a local subtopic an empty record (the global initializePerformanceRecords is not used).
static void clearSubtopic(Subtopic &sub) {
    sub.id = 0;
    sub.topicID = 0;
    sub.name = "Local";
    for (int level = 0; level < NUM_LEVELS; level++) {
        Difficulty &d = sub.levels[level];
        d.questionCount = 0;
        for (int h = 0; h < HISTORY_SIZE; h++) {
            d.correct[h] = 0;
            d.attempted[h] = 0;
        }
        d.historyCount = 0;
        d.priority = NOT_ASSESSED;
        d.isAssessed = false;
    }
    sub.overallPriority = NOT_ASSESSED;
    sub.isAssessed = false;
}

static HeapNode makeNode(int id, double priority) {
    HeapNode node;
    node.subtopicID = id;
    node.priority = priority;
    return node;
}

static string levelsToText(const int order[NUM_LEVELS]) {
    return string(levelName(order[0])) + "," + levelName(order[1]) + "," + levelName(order[2]);
}

// ---- 1. The Stage 4 example --------------------------------------------------------------
static void testStage4Example() {
    cout << "\n[1] Stage 4 example: Graphs Easy 3/3, Medium 1/3, Hard 0/3\n";
    Subtopic graphs;
    clearSubtopic(graphs);
    recordResult(graphs.levels[EASY], 3, 3);
    recordResult(graphs.levels[MEDIUM], 1, 3);
    recordResult(graphs.levels[HARD], 0, 3);
    calculateSubtopicPriority(graphs);
    checkNumber("Easy priority", 0.0, graphs.levels[EASY].priority);
    checkNumber("Medium priority", 66.67, graphs.levels[MEDIUM].priority);
    checkNumber("Hard priority", 100.0, graphs.levels[HARD].priority);
    checkNumber("Overall priority", 55.56, graphs.overallPriority);
}

// ---- 2. The rolling window ---------------------------------------------------------------
static void testRollingWindow() {
    cout << "\n[2] Rolling window\n";
    Subtopic sub;
    clearSubtopic(sub);
    Difficulty &level = sub.levels[EASY];
    recordResult(level, 1, 3);
    checkNumber("after 1/3", 66.67, calculateDifficultyPriority(level));
    recordResult(level, 3, 3);
    checkNumber("after 1/3 then 3/3 (4/6 correct)", 33.33, calculateDifficultyPriority(level));
    recordResult(level, 0, 2);   // the oldest quiz (1/3) drops out: window is 3/3 and 0/2
    checkNumber("after adding 0/2 (oldest dropped)", 40.0, calculateDifficultyPriority(level));
    checkInt("slot [0] correct (previous quiz)", 3, level.correct[0]);
    checkInt("slot [1] attempted (latest quiz)", 2, level.attempted[1]);
    recordResult(level, 0, 0);   // 0 attempts: nothing may change
    checkNumber("after a 0-attempt result", 40.0, calculateDifficultyPriority(level));
    checkInt("history count stays", 2, level.historyCount);
}

// ---- 3. Unassessed data ------------------------------------------------------------------
static void testUnassessed() {
    cout << "\n[3] Unassessed data\n";
    Subtopic sub;
    clearSubtopic(sub);
    recordResult(sub.levels[EASY], 2, 2);     // priority 0
    recordResult(sub.levels[MEDIUM], 1, 2);   // priority 50
    calculateSubtopicPriority(sub);           // Hard has no data
    checkNumber("overall with Hard unassessed (not 16.67)", 25.0, sub.overallPriority);
    checkBool("Hard stays unassessed", false, sub.levels[HARD].isAssessed);
    checkNumber("Hard priority is NOT_ASSESSED, not 0", NOT_ASSESSED, sub.levels[HARD].priority);

    Subtopic empty;
    clearSubtopic(empty);
    calculateSubtopicPriority(empty);
    checkBool("subtopic with no data is unassessed", false, empty.isAssessed);
    checkNumber("its overall priority is NOT_ASSESSED", NOT_ASSESSED, empty.overallPriority);
}

// ---- 4. Tie-breaking ---------------------------------------------------------------------
static void testTie() {
    cout << "\n[4] Tie at 33.33: the smaller ID is the root\n";
    MaxHeap heap;
    heap.size = 0;
    insertHeap(heap, makeNode(2, 33.33));
    insertHeap(heap, makeNode(0, 33.33));
    checkInt("root ID (inserted 2 then 0)", 0, heap.nodes[0].subtopicID);
    heap.size = 0;
    insertHeap(heap, makeNode(0, 33.33));
    insertHeap(heap, makeNode(2, 33.33));
    checkInt("root ID (inserted 0 then 2)", 0, heap.nodes[0].subtopicID);
}

// ---- 5. Validity after every insert and extraction, descending order ---------------------
static void testHeapOperations() {
    cout << "\n[5] Heap validity and extraction order\n";
    const double priorities[8] = {20, 75, 10, 55.56, 90, 0, 33.33, 75};
    MaxHeap heap;
    heap.size = 0;
    bool validAfterInserts = true;
    for (int i = 0; i < 8; i++) {
        insertHeap(heap, makeNode(i, priorities[i]));
        if (!isValidMaxHeap(heap)) {
            validAfterInserts = false;
        }
    }
    checkBool("valid after every insert", true, validAfterInserts);

    const double expectedOrder[8] = {90, 75, 75, 55.56, 33.33, 20, 10, 0};
    bool orderCorrect = true;
    bool validAfterExtracts = true;
    string actualText;
    for (int i = 0; i < 8; i++) {
        HeapNode out;
        if (!extractMax(heap, out)) {
            orderCorrect = false;
            break;
        }
        actualText += num(out.priority) + (i < 7 ? " " : "");
        double diff = out.priority - expectedOrder[i];
        if (diff < -0.005 || diff > 0.005) {
            orderCorrect = false;
        }
        if (!isValidMaxHeap(heap)) {
            validAfterExtracts = false;
        }
    }
    checkBool("valid after every extraction", true, validAfterExtracts);
    report(orderCorrect, "extraction order is descending", "90.00 75.00 75.00 55.56 33.33 20.00 10.00 0.00", actualText);
    HeapNode unused;
    checkBool("extract from empty heap fails safely", false, extractMax(heap, unused));
}

// ---- 6. buildHeap ------------------------------------------------------------------------
static void testBuildHeap() {
    cout << "\n[6] Bottom-up buildHeap\n";
    MaxHeap heap;
    heap.size = 8;
    const double unsorted[8] = {5, 12, 3, 40, 18, 99, 1, 60};
    for (int i = 0; i < 8; i++) {
        heap.nodes[i] = makeNode(i, unsorted[i]);
    }
    checkBool("unsorted array is NOT a valid heap", false, isValidMaxHeap(heap));
    buildHeap(heap);
    checkBool("valid after buildHeap", true, isValidMaxHeap(heap));
    checkNumber("root is the maximum", 99.0, heap.nodes[0].priority);
}

// ---- 7. Difficulty ordering --------------------------------------------------------------
static void testDifficultyOrdering() {
    cout << "\n[7] Difficulty ordering\n";
    Subtopic sub;
    int order[NUM_LEVELS];

    clearSubtopic(sub);
    recordResult(sub.levels[EASY], 1, 2);     // 50
    recordResult(sub.levels[MEDIUM], 1, 2);   // 50
    recordResult(sub.levels[HARD], 0, 2);     // 100
    calculateSubtopicPriority(sub);
    sortDifficultiesByPriority(sub, order);
    report(levelsToText(order) == "Hard,Easy,Medium", "E=50 M=50 H=100", "Hard,Easy,Medium", levelsToText(order));

    clearSubtopic(sub);
    recordResult(sub.levels[EASY], 1, 2);     // all three 50: a full tie
    recordResult(sub.levels[MEDIUM], 1, 2);
    recordResult(sub.levels[HARD], 1, 2);
    calculateSubtopicPriority(sub);
    sortDifficultiesByPriority(sub, order);
    report(levelsToText(order) == "Easy,Medium,Hard", "all equal: tie order", "Easy,Medium,Hard", levelsToText(order));

    clearSubtopic(sub);
    recordResult(sub.levels[EASY], 2, 2);     // 0
    recordResult(sub.levels[MEDIUM], 1, 2);   // 50, Hard has no data
    calculateSubtopicPriority(sub);
    sortDifficultiesByPriority(sub, order);
    report(levelsToText(order) == "Hard,Medium,Easy", "unassessed Hard ranks first", "Hard,Medium,Easy", levelsToText(order));

    clearSubtopic(sub);
    sortDifficultiesByPriority(sub, order);
    report(levelsToText(order) == "Easy,Medium,Hard", "all unassessed: tie order", "Easy,Medium,Hard", levelsToText(order));
}

// ---- 8. The four allocation cases --------------------------------------------------------
static void checkAllocation(const string &name, int a0, int a1, int a2,
                            int expectedTotal, const string &expectedSplit) {
    int available[NUM_LEVELS] = {a0, a1, a2};
    int allocated[NUM_LEVELS] = {0, 0, 0};
    int total = computeAllocation(QUESTIONS_PER_SUBTOPIC, available, allocated);
    string split = to_string(allocated[0]) + "/" + to_string(allocated[1]) + "/" + to_string(allocated[2]);
    report(total == expectedTotal && split == expectedSplit, name,
           "total " + to_string(expectedTotal) + " (" + expectedSplit + ")",
           "total " + to_string(total) + " (" + split + ")");
}

static void testAllocation() {
    cout << "\n[8] Allocation of 5 questions\n";
    checkAllocation("available {5,5,5}", 5, 5, 5, 5, "3/1/1");
    checkAllocation("available {2,5,5}", 2, 5, 5, 5, "2/2/1");
    checkAllocation("available {3,1,0}", 3, 1, 0, 4, "3/1/0");
    checkAllocation("available {0,0,0}", 0, 0, 0, 0, "0/0/0");
}

void runSelfTests() {
    checksRun = 0;
    checksFailed = 0;
    cout << "\n=== Self-tests (local data only: your records are not touched) ===\n";
    testStage4Example();
    testRollingWindow();
    testUnassessed();
    testTie();
    testHeapOperations();
    testBuildHeap();
    testDifficultyOrdering();
    testAllocation();
    cout << "\n=== " << (checksRun - checksFailed) << " of " << checksRun << " checks passed";
    if (checksFailed == 0) {
        cout << ": ALL PASSED ===\n";
    } else {
        cout << ": " << checksFailed << " FAILED ===\n";
    }
}
