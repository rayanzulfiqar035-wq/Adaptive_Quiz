// ui.cpp -- small helpers that give every screen the same look.
// Contains only printing code: no quiz, heap or priority logic. Uses plain ASCII characters
// so the layout is identical in every console (Windows, Linux, IDE output windows).
#include "structures.h"
#include <iostream>

// A line of one repeated character, indented by two spaces.
void printRule(char ch) {
    cout << "  " << string(UI_WIDTH - 4, ch) << "\n";
}

// A big heading between two '=' rules. 'right' (optional) is shown at the right-hand edge.
void printTitle(const string &title, const string &right) {
    cout << "\n";
    printRule('=');
    int inner = UI_WIDTH - 4;
    int gap = inner - static_cast<int>(title.size()) - static_cast<int>(right.size());
    if (right.empty()) {
        cout << "  " << title << "\n";
    } else if (gap >= 2) {
        cout << "  " << title << string(gap, ' ') << right << "\n";
    } else {
        cout << "  " << title << "  " << right << "\n";    // too long to align: just separate them
    }
    printRule('=');
}

// A smaller heading with a '-' rule below it.
void printSection(const string &title) {
    cout << "\n  " << title << "\n";
    printRule('-');
}

// One menu entry:  [1] Continue practising
void printMenuItem(int key, const string &label) {
    cout << "   [" << key << "] " << label << "\n";
}

// Messages. [!] = something the user must correct, [i] = information.
void printError(const string &message) {
    cout << "  [!] " << message << "\n";
}

void printNote(const string &message) {
    cout << "  [i] " << message << "\n";
}

// Prints text wrapped to the screen width. The first line starts with firstPrefix, the
// following lines with nextPrefix (so wrapped lines line up under the first one).
void printWrapped(const string &text, const string &firstPrefix, const string &nextPrefix) {
    const size_t limit = static_cast<size_t>(UI_WIDTH - 2);
    string line = firstPrefix;
    bool lineHasWord = false;
    size_t pos = 0;
    while (pos < text.size()) {
        size_t end = text.find(' ', pos);
        if (end == string::npos) {
            end = text.size();
        }
        string word = text.substr(pos, end - pos);
        pos = end + 1;
        if (word.empty()) {
            continue;
        }
        if (lineHasWord && line.size() + 1 + word.size() > limit) {
            cout << line << "\n";
            line = nextPrefix;
            lineHasWord = false;
        }
        if (lineHasWord) {
            line += " ";
        }
        line += word;
        lineHasWord = true;
    }
    cout << line << "\n";
}

// A text progress bar, e.g. [#####.....] for fraction 0.5 and width 10. The fraction is
// clamped to 0..1, so a bad value can never produce a bar of the wrong length.
string makeBar(double fraction, int width) {
    if (fraction < 0.0) fraction = 0.0;
    if (fraction > 1.0) fraction = 1.0;
    int filled = static_cast<int>(fraction * width + 0.5);
    return "[" + string(filled, '#') + string(width - filled, '.') + "]";
}
