// heap.cpp -- hand-written, array-based Max Heap. The weakest subtopic is always at the root.
//
// INDEX RULES for the node at index i (root is index 0):
//   parent = (i - 1) / 2      left child = 2i + 1      right child = 2i + 2
//
// RULES
//   * EVERY comparison uses higherPriority(), so ties are always broken the same way (A5).
//   * A priority is never changed while its node is inside the heap: rebuild from fresh values.
//   * Only the selected topic's subtopics may enter the heap (A3).
//
// WHY buildHeap IS O(S) BUT S INSERTIONS COST O(S log S)
//   Inserting one node can climb the whole height of the heap, about log S swaps, so S inserts
//   cost O(S log S). Bottom-up buildHeap instead sifts nodes DOWN. Half the nodes are leaves
//   and cost nothing; a quarter can move at most 1 level, an eighth at most 2, and so on:
//   S/4*1 + S/8*2 + S/16*3 + ... <= S. The total work is therefore O(S).
#include "structures.h"
#include <iostream>
#include <iomanip>

// Swaps two nodes of the heap array.
static void swapNodes(HeapNode &a, HeapNode &b) {
    HeapNode temp = a;
    a = b;
    b = temp;
}

// Returns true if node a should sit ABOVE node b.
// A5: priorities closer than EPSILON are equal, and then the smaller subtopic ID wins.
bool higherPriority(const HeapNode &a, const HeapNode &b) {
    double difference = a.priority - b.priority;
    if (difference < 0) {
        difference = -difference;             // absolute difference
    }
    if (difference < EPSILON) {
        return a.subtopicID < b.subtopicID;   // equal priority: smaller ID wins
    }
    return a.priority > b.priority;           // otherwise the larger priority (weaker) wins
}

// Moves the node at `index` up while it beats its parent.
void heapifyUp(MaxHeap &heap, int index) {
    if (index < 0 || index >= heap.size) {
        return;                               // outside the used part of the array
    }
    while (index > 0) {
        int parent = (index - 1) / 2;
        // Swap decision: the child belongs above its parent only if it beats it.
        if (higherPriority(heap.nodes[index], heap.nodes[parent])) {
            swapNodes(heap.nodes[index], heap.nodes[parent]);
            index = parent;                   // keep climbing from the parent's old position
        } else {
            break;                            // parent is already stronger: heap property holds
        }
    }
}

// Moves the node at `index` down while one of its children beats it.
void heapifyDown(MaxHeap &heap, int index) {
    if (index < 0 || index >= heap.size) {
        return;
    }
    while (true) {
        int leftChild = 2 * index + 1;
        int rightChild = 2 * index + 2;
        int strongest = index;                // index of the strongest of: node, left, right

        // Swap decision: pick the child that beats the current strongest (checked in two steps,
        // so the winner is the child that beats the node by the most).
        if (leftChild < heap.size && higherPriority(heap.nodes[leftChild], heap.nodes[strongest])) {
            strongest = leftChild;
        }
        if (rightChild < heap.size && higherPriority(heap.nodes[rightChild], heap.nodes[strongest])) {
            strongest = rightChild;
        }
        if (strongest == index) {
            break;                            // neither child beats the node: done
        }
        swapNodes(heap.nodes[index], heap.nodes[strongest]);
        index = strongest;                    // continue from the child's position
    }
}

// Adds a node at the end, then lets it climb. Returns false if the heap is full.
bool insertHeap(MaxHeap &heap, const HeapNode &node) {
    if (heap.size >= MAX_SUBTOPICS) {
        printError("Heap is full: cannot insert subtopic " + to_string(node.subtopicID) + ".");
        return false;
    }
    heap.nodes[heap.size] = node;             // place at the first free slot
    heap.size++;
    heapifyUp(heap, heap.size - 1);
    return true;
}

// Removes the root (the weakest subtopic) into `out`. Returns false if the heap is empty.
bool extractMax(MaxHeap &heap, HeapNode &out) {
    if (heap.size <= 0) {
        return false;
    }
    out = heap.nodes[0];                      // the root is the maximum
    heap.nodes[0] = heap.nodes[heap.size - 1];// move the last node to the root
    heap.size--;
    if (heap.size > 0) {
        heapifyDown(heap, 0);                 // let the moved node sink to its place
    }
    return true;
}

// Bottom-up build: sift down every non-leaf node, starting from the last one.
// The last non-leaf node is at index size/2 - 1.
void buildHeap(MaxHeap &heap) {
    for (int i = heap.size / 2 - 1; i >= 0; i--) {
        heapifyDown(heap, i);
    }
}

// Returns false if any child beats its parent.
bool isValidMaxHeap(const MaxHeap &heap) {
    if (heap.size < 0 || heap.size > MAX_SUBTOPICS) {
        return false;
    }
    for (int i = 1; i < heap.size; i++) {
        int parent = (i - 1) / 2;
        if (higherPriority(heap.nodes[i], heap.nodes[parent])) {
            return false;
        }
    }
    return true;
}

// A12: prints the result of the heap-property check after an operation.
void verifyHeap(const MaxHeap &heap, const string &operationName) {
    cout << "  [heap check] after " << operationName << ": "
         << (isValidMaxHeap(heap) ? "VALID" : "INVALID") << " (size " << heap.size << ")\n";
}

// First build after the diagnostic (A14): insert each assessed subtopic one at a time.
void createHeapByInsertion(MaxHeap &heap, int topicID) {
    heap.size = 0;
    if (topicID < 0 || topicID >= topicCount) {
        return;
    }
    for (int i = 0; i < topics[topicID].subtopicCount; i++) {
        const Subtopic &sub = subtopics[topics[topicID].subtopicIDs[i]];
        if (!sub.isAssessed) {
            printNote("Skipping unassessed subtopic " + sub.name + " (it is not put in the heap).");
            continue;                         // A8: missing data never enters the heap
        }
        HeapNode node;
        node.subtopicID = sub.id;
        node.priority = sub.overallPriority;
        if (insertHeap(heap, node)) {
            verifyHeap(heap, "inserting " + sub.name);
        }
    }
}

// Every later build: copy all assessed subtopics into the array, then heapify bottom-up.
// The priorities are always read fresh from the subtopics, never edited inside the heap.
void rebuildHeap(MaxHeap &heap, int topicID) {
    heap.size = 0;
    if (topicID < 0 || topicID >= topicCount) {
        return;
    }
    for (int i = 0; i < topics[topicID].subtopicCount; i++) {
        const Subtopic &sub = subtopics[topics[topicID].subtopicIDs[i]];
        if (!sub.isAssessed) {
            continue;                         // A8: skip unassessed subtopics
        }
        if (heap.size >= MAX_SUBTOPICS) {     // bounds check before every write
            break;
        }
        heap.nodes[heap.size].subtopicID = sub.id;
        heap.nodes[heap.size].priority = sub.overallPriority;
        heap.size++;
    }
    buildHeap(heap);
    verifyHeap(heap, "rebuild");
}

// Prints the heap as an array table, as a tree (one level per line), and its root.
void displayHeap(const MaxHeap &heap) {
    if (heap.size == 0) {
        printTitle("MAX HEAP");
        printNote("The heap is empty. Complete a diagnostic quiz first.");
        return;
    }
    printTitle("MAX HEAP", "size " + to_string(heap.size));
    cout << "  " << left << setw(7) << "Index" << setw(5) << "ID" << setw(24) << "Subtopic"
         << setw(10) << "Priority" << setw(8) << "Parent" << setw(6) << "Left" << "Right\n";
    printRule('-');
    for (int i = 0; i < heap.size; i++) {
        int parent = (i - 1) / 2;
        int leftChild = 2 * i + 1;
        int rightChild = 2 * i + 2;
        cout << "  " << left << setw(7) << i << setw(5) << heap.nodes[i].subtopicID
             << setw(24) << subtopics[heap.nodes[i].subtopicID].name
             << setw(10) << fixed << setprecision(2) << heap.nodes[i].priority;
        if (i == 0) cout << setw(8) << "-"; else cout << setw(8) << parent;
        if (leftChild < heap.size) cout << setw(6) << leftChild; else cout << setw(6) << "-";
        if (rightChild < heap.size) cout << rightChild; else cout << "-";
        cout << "\n";
    }

    // Tree view: level 0 has 1 node, level 1 has 2, level 2 has 4, ...
    printSection("Tree view");
    int levelStart = 0;
    int levelWidth = 1;
    int levelNumber = 0;
    while (levelStart < heap.size) {
        cout << "  Level " << levelNumber << ":  ";
        for (int i = levelStart; i < levelStart + levelWidth && i < heap.size; i++) {
            cout << subtopics[heap.nodes[i].subtopicID].name << " ("
                 << fixed << setprecision(2) << heap.nodes[i].priority << ")   ";
        }
        cout << "\n";
        levelStart += levelWidth;
        levelWidth *= 2;
        levelNumber++;
    }

    printRule('-');
    cout << "  Weakest subtopic (root): " << subtopics[heap.nodes[0].subtopicID].name << "\n";
    cout << "  Max-heap property holds: " << (isValidMaxHeap(heap) ? "yes" : "NO") << "\n";
}
