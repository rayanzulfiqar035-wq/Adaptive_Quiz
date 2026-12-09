// structures.h -- constants, structures, global declarations and prototypes.
// Every other .cpp file includes this header.
//
// ARCHITECTURE (relationship chains)
//   Topic -> subtopicIDs[] -> Subtopic -> levels[3] -> Difficulty -> questionIDs[] -> Question
//   Subtopic.overallPriority -> HeapNode -> MaxHeap.nodes[]
//
// CONSISTENCY RULES
//   * Every ID equals its array index (question.id == index in questionBank, etc.).
//   * Questions are sorted into their levels' lists once, at start-up.
//   * A priority is only ever calculated from the history slots.
//   * The heap is rebuilt from fresh priorities; a priority is never edited inside the heap.
//   * NOT_ASSESSED never reaches an average or the heap.
#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
using namespace std;

// ---------------------------------------------------------------- Capacities
const int MAX_QUESTIONS            = 400;  // size of questionBank[] (the sample data uses 288)
const int MAX_TOPICS               = 10;   // size of topics[]
const int MAX_SUBTOPICS            = 30;   // size of subtopics[] (all topics together)
const int MAX_SUBTOPICS_PER_TOPIC  = 10;   // subtopics inside a single topic
const int MAX_Q_PER_LEVEL          = 30;   // question IDs stored per difficulty level
const int NUM_LEVELS               = 3;    // Easy, Medium, Hard
const int NUM_OPTIONS              = 4;    // A, B, C, D
const int HISTORY_SIZE             = 2;    // rolling window: the last two assessed quizzes

// ------------------------------------------------------------ Quiz settings
const int DIAGNOSTIC_PER_LEVEL     = 3;    // diagnostic questions per level per subtopic
const int MAX_SUBTOPICS_PER_QUIZ   = 2;    // subtopics chosen for one adaptive quiz
const int QUESTIONS_PER_SUBTOPIC   = 5;    // questions given to each chosen subtopic
const int MAX_ADAPTIVE_QUESTIONS   = 15;   // upper limit for an adaptive quiz
const int SECOND_SHARE_PERCENT     = 20;   // share of the 2nd-weakest level
const int THIRD_SHARE_PERCENT      = 20;   // share of the 3rd-ranked level
// Largest possible quiz: a diagnostic over a full topic.
const int MAX_QUIZ_SIZE = MAX_SUBTOPICS_PER_TOPIC * NUM_LEVELS * DIAGNOSTIC_PER_LEVEL;

const double EPSILON      = 1e-6;   // priorities closer than this are "equal" (A5)
const int    UI_WIDTH     = 70;     // width of every screen, in characters (ui.cpp)
const double NOT_ASSESSED = -1.0;   // marks missing data (A8)

const int EASY   = 0;
const int MEDIUM = 1;
const int HARD   = 2;

// ---------------------------------------------------------------- Structures
struct Question {
    int    id;                       // equals its index in questionBank[]
    int    topicID;                  // topic the question belongs to
    int    subtopicID;               // subtopic the question belongs to
    int    difficulty;               // EASY, MEDIUM or HARD
    string questionText;             // the question itself
    string options[NUM_OPTIONS];     // answer choices A-D
    int    correctAnswer;            // index 0-3 of the right option
    bool   attempted;                // shown already in the current practice cycle?
};

struct Difficulty {
    int    questionIDs[MAX_Q_PER_LEVEL]; // IDs of this level's questions
    int    questionCount;                // how many IDs are stored
    int    correct[HISTORY_SIZE];        // correct answers; [0] = previous quiz, [1] = latest (A6)
    int    attempted[HISTORY_SIZE];      // questions attempted; same slot convention
    int    historyCount;                 // valid history slots: 0, 1 or 2
    double priority;                     // 0-100, higher = weaker; NOT_ASSESSED if no data
    bool   isAssessed;                   // true once at least one quiz is recorded
};

struct Subtopic {
    int        id;                       // equals its index in subtopics[]
    int        topicID;                  // owning topic
    string     name;                     // e.g. "Graphs"
    Difficulty levels[NUM_LEVELS];       // Easy, Medium, Hard records
    double     overallPriority;          // average of the assessed level priorities
    bool       isAssessed;               // true if any level is assessed
};

struct Topic {
    int    id;                                    // equals its index in topics[]
    string name;                                  // e.g. "Data Structures"
    int    subtopicIDs[MAX_SUBTOPICS_PER_TOPIC];  // IDs of the topic's subtopics
    int    subtopicCount;                         // how many are stored
};

struct HeapNode {
    int    subtopicID;               // which subtopic this node stands for
    double priority;                 // copy of its overall priority when inserted
};

struct MaxHeap {
    HeapNode nodes[MAX_SUBTOPICS];   // array-based heap; root at index 0
    int      size;                   // number of nodes in use
};

struct Quiz {
    int questionIDs[MAX_QUIZ_SIZE];  // questions in presentation order
    int answers[MAX_QUIZ_SIZE];      // chosen option 0-3, or -1 if unanswered
    int count;                       // number of questions in the quiz
};

// ------------------------------------------------------------ Global data
// Defined in main.cpp.
extern Question questionBank[MAX_QUESTIONS];
extern int      questionCount;
extern Topic    topics[MAX_TOPICS];
extern int      topicCount;
extern Subtopic subtopics[MAX_SUBTOPICS];
extern int      subtopicCount;
extern MaxHeap  priorityHeap;
extern int      currentTopicID;

// -------------------------------------------------------------- Prototypes
// Data set-up (question_bank.cpp)
int  addTopic(const string &name);
int  addSubtopic(int topicID, const string &name);
void loadSampleData();

// Question management (questions.cpp)
bool      addQuestion(int topicID, int subtopicID, int difficulty, const string &text,
                      const string &a, const string &b, const string &c, const string &d,
                      int correct);
void      displayQuestion(int id, int number, int total);
Question *findQuestionByID(int id);
int       getQuestionsBySubtopic(int subtopicID, int outIDs[], int maxOut);
void      categorizeQuestions();
int       countUnattempted(int subtopicID, int level);
int       selectQuestions(int subtopicID, int level, int needed, Quiz &quiz);
const char *levelName(int level);

// Performance management (performance.cpp)
void   initializePerformanceRecords();
void   recordResult(Difficulty &level, int correct, int attempted);
void   updatePerformance(int subtopicID, int level, int correct, int attempted);
double calculateDifficultyPriority(Difficulty &level);
double calculateSubtopicPriority(Subtopic &subtopic);
void   recalculateTopicPriorities(int topicID);
bool   topicHasRecords(int topicID);
void   displayPerformanceReport(int topicID);

// Heap management (heap.cpp)
bool higherPriority(const HeapNode &a, const HeapNode &b);
void heapifyUp(MaxHeap &heap, int index);
void heapifyDown(MaxHeap &heap, int index);
bool insertHeap(MaxHeap &heap, const HeapNode &node);
bool extractMax(MaxHeap &heap, HeapNode &out);
void buildHeap(MaxHeap &heap);
void createHeapByInsertion(MaxHeap &heap, int topicID);
void rebuildHeap(MaxHeap &heap, int topicID);
bool isValidMaxHeap(const MaxHeap &heap);
void verifyHeap(const MaxHeap &heap, const string &operationName);
void displayHeap(const MaxHeap &heap);

// Quiz management (quiz.cpp)
bool generateDiagnosticQuiz(int topicID, Quiz &quiz);
bool generateAdaptiveQuiz(int topicID, Quiz &quiz);
void conductQuiz(Quiz &quiz);
void evaluateQuiz(int topicID, Quiz &quiz);
void sortDifficultiesByPriority(const Subtopic &subtopic, int order[NUM_LEVELS]);
int  computeAllocation(int needed, const int available[NUM_LEVELS], int allocated[NUM_LEVELS]);

// Application management (main.cpp)
void initializeData();
void selectTopic();
void startPractice();
void resetPracticeCycle(int topicID);
void mainMenu();

// Screen layout helpers (ui.cpp)
void   printRule(char ch);
void   printTitle(const string &title, const string &right = "");
void   printSection(const string &title);
void   printMenuItem(int key, const string &label);
void   printError(const string &message);
void   printNote(const string &message);
void   printWrapped(const string &text, const string &firstPrefix, const string &nextPrefix);
string makeBar(double fraction, int width);
int  readIntInRange(const string &prompt, int minValue, int maxValue);
int  readAnswer();

#endif // STRUCTURES_H
