// questions.cpp -- question management and selection.
// Stores questions, sorts them into subtopic/difficulty lists, and selects them
// for quizzes without repeats.
#include "structures.h"
#include <iostream>

// Returns the printable name of a difficulty level.
const char *levelName(int level) {
    switch (level) {
        case EASY:   return "Easy";
        case MEDIUM: return "Medium";
        case HARD:   return "Hard";
        default:     return "Unknown";   // never happens for valid input
    }
}

// Validates and stores one question. Returns true on success, false (with a message) otherwise.
bool addQuestion(int topicID, int subtopicID, int difficulty, const string &text,
                 const string &a, const string &b, const string &c, const string &d,
                 int correct) {
    if (questionCount >= MAX_QUESTIONS) {
        cout << "Rejected question: the question bank is full.\n";
        return false;
    }
    if (topicID < 0 || topicID >= topicCount) {
        cout << "Rejected question: invalid topic ID " << topicID << ".\n";
        return false;
    }
    if (subtopicID < 0 || subtopicID >= subtopicCount) {
        cout << "Rejected question: invalid subtopic ID " << subtopicID << ".\n";
        return false;
    }
    if (subtopics[subtopicID].topicID != topicID) {
        cout << "Rejected question: subtopic " << subtopicID
             << " does not belong to topic " << topicID << ".\n";
        return false;
    }
    if (difficulty < EASY || difficulty > HARD) {
        cout << "Rejected question: difficulty must be 0-2, got " << difficulty << ".\n";
        return false;
    }
    if (correct < 0 || correct >= NUM_OPTIONS) {
        cout << "Rejected question: correct answer index must be 0-3, got " << correct << ".\n";
        return false;
    }

    int newID = questionCount;               // A10: the ID equals the array index
    Question &q = questionBank[newID];
    q.id = newID;
    q.topicID = topicID;
    q.subtopicID = subtopicID;
    q.difficulty = difficulty;
    q.questionText = text;
    q.options[0] = a;
    q.options[1] = b;
    q.options[2] = c;
    q.options[3] = d;
    q.correctAnswer = correct;
    q.attempted = false;                     // not yet shown in the current practice cycle
    questionCount++;
    return true;
}

// Stage 1, step 4: copies each question's ID into the list of its subtopic and level.
// Done once at start-up, so later look-ups never scan the whole bank.
void categorizeQuestions() {
    // Reset every level first, so calling this twice never duplicates IDs.
    for (int s = 0; s < subtopicCount; s++) {
        for (int level = 0; level < NUM_LEVELS; level++) {
            subtopics[s].levels[level].questionCount = 0;
        }
    }
    for (int i = 0; i < questionCount; i++) {
        int s = questionBank[i].subtopicID;
        int level = questionBank[i].difficulty;
        Difficulty &slot = subtopics[s].levels[level];
        if (slot.questionCount >= MAX_Q_PER_LEVEL) {      // bounds check before every write
            cout << "Warning: too many questions in " << subtopics[s].name << " - "
                 << levelName(level) << "; question " << i << " was not listed.\n";
            continue;
        }
        slot.questionIDs[slot.questionCount] = i;
        slot.questionCount++;
    }
}

// O(1) look-up. Because question.id equals its array index (A10), the ID *is* the
// position: we jump straight to questionBank[id] with no searching or looping.
Question *findQuestionByID(int id) {
    if (id < 0 || id >= questionCount) {
        return nullptr;                       // out of range
    }
    return &questionBank[id];
}

// Prints a header "Question n of N   Subtopic | Level", the wrapped text and the options A) to D).
void displayQuestion(int id, int number, int total) {
    Question *q = findQuestionByID(id);
    if (q == nullptr) {
        printError("Cannot display question: invalid ID " + to_string(id) + ".");
        return;
    }
    string where = subtopics[q->subtopicID].name + " | " + levelName(q->difficulty);
    string counter = "Question " + to_string(number) + " of " + to_string(total);
    int gap = UI_WIDTH - 4 - static_cast<int>(counter.size()) - static_cast<int>(where.size());
    cout << "\n";
    printRule('-');
    cout << "  " << counter << string(gap > 1 ? gap : 2, ' ') << where << "\n";
    printRule('-');
    printWrapped(q->questionText, "  ", "  ");
    cout << "\n";
    for (int o = 0; o < NUM_OPTIONS; o++) {
        string label = "    ";
        label += static_cast<char>('A' + o);
        label += ")  ";
        printWrapped(q->options[o], label, "        ");
    }
}

// Scans the whole bank (O(Q)) and copies out the IDs of one subtopic's questions.
// Never writes more than maxOut entries. Returns how many were copied.
int getQuestionsBySubtopic(int subtopicID, int outIDs[], int maxOut) {
    int found = 0;
    for (int i = 0; i < questionCount; i++) {
        if (questionBank[i].subtopicID == subtopicID) {
            if (found >= maxOut) {
                break;                        // output array is full
            }
            outIDs[found] = i;
            found++;
        }
    }
    return found;
}

// Counts the questions of one subtopic level that have not been attempted
// in the current practice cycle.
int countUnattempted(int subtopicID, int level) {
    if (subtopicID < 0 || subtopicID >= subtopicCount || level < 0 || level >= NUM_LEVELS) {
        return 0;
    }
    const Difficulty &slot = subtopics[subtopicID].levels[level];
    int count = 0;
    for (int i = 0; i < slot.questionCount; i++) {
        if (!questionBank[slot.questionIDs[i]].attempted) {
            count++;
        }
    }
    return count;
}

// Appends up to `needed` unattempted questions of one level to the quiz.
// ATTEMPT TRACKING: this function only READS the attempted flag. A question is marked
// attempted later, in conductQuiz (Step 6), at the moment it is actually shown. So a quiz
// that is generated but never taken does not use up any questions.
// Returns how many questions were added.
int selectQuestions(int subtopicID, int level, int needed, Quiz &quiz) {
    if (subtopicID < 0 || subtopicID >= subtopicCount || level < 0 || level >= NUM_LEVELS) {
        return 0;
    }
    const Difficulty &slot = subtopics[subtopicID].levels[level];
    int picked = 0;
    for (int i = 0; i < slot.questionCount && picked < needed; i++) {
        if (quiz.count >= MAX_QUIZ_SIZE) {
            break;                            // never write past the quiz arrays
        }
        int id = slot.questionIDs[i];
        if (questionBank[id].attempted) {
            continue;                         // already used in this practice cycle
        }
        // Also skip a question that is already in this quiz (not yet marked attempted).
        bool alreadyInQuiz = false;
        for (int j = 0; j < quiz.count; j++) {
            if (quiz.questionIDs[j] == id) {
                alreadyInQuiz = true;
                break;
            }
        }
        if (alreadyInQuiz) {
            continue;
        }
        quiz.questionIDs[quiz.count] = id;
        quiz.answers[quiz.count] = -1;        // -1 = not answered yet
        quiz.count++;
        picked++;
    }
    return picked;
}
