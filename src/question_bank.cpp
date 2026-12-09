// question_bank.cpp -- the topics, subtopics and 288 MCQs (4 topics x 3 subtopics x 24).
// Kept separate from the quiz logic: new topics and questions can be added here
// without touching any other file. Contains no quiz or heap logic.
#include "structures.h"

// Stores a new topic at index topicCount. Returns its ID, or -1 if the array is full.
int addTopic(const string &name) {
    if (topicCount >= MAX_TOPICS) {
        return -1;                          // no room: never write past the array
    }
    int newID = topicCount;                 // ID equals the array index
    topics[newID].id = newID;
    topics[newID].name = name;
    topics[newID].subtopicCount = 0;
    topicCount++;
    return newID;
}

// Stores a new subtopic and links it to its topic. Returns its ID, or -1 on any error.
int addSubtopic(int topicID, const string &name) {
    if (topicID < 0 || topicID >= topicCount) {
        return -1;                          // invalid topic
    }
    if (subtopicCount >= MAX_SUBTOPICS) {
        return -1;                          // global subtopic array is full
    }
    if (topics[topicID].subtopicCount >= MAX_SUBTOPICS_PER_TOPIC) {
        return -1;                          // the topic's own list is full
    }
    int newID = subtopicCount;              // ID equals the array index
    subtopics[newID].id = newID;
    subtopics[newID].topicID = topicID;
    subtopics[newID].name = name;
    for (int level = 0; level < NUM_LEVELS; level++) {
        subtopics[newID].levels[level].questionCount = 0;
    }
    topics[topicID].subtopicIDs[topics[topicID].subtopicCount] = newID;
    topics[topicID].subtopicCount++;
    subtopicCount++;
    return newID;
}

// ---------------------------------------------------------------------------
// The question data. Every topic has 3 subtopics, every subtopic has 24 questions
// (8 Easy, 8 Medium, 8 Hard).
// addQuestion(topic, subtopic, level, text, optionA, optionB, optionC, optionD, correctIndex)
// correctIndex: 0 = A, 1 = B, 2 = C, 3 = D.
// To add a topic: write one more function like the ones below and call it from loadSampleData().
// ---------------------------------------------------------------------------

// ============================================================ DATA STRUCTURES
static void loadDataStructures() {
    int topicID = addTopic("Data Structures");
    int trees   = addSubtopic(topicID, "Trees");     // ID 0
    int graphs  = addSubtopic(topicID, "Graphs");    // ID 1
    int hashing = addSubtopic(topicID, "Hashing");   // ID 2

    // ================================================================ TREES
    // ---- Easy
    addQuestion(topicID, trees, EASY, "What is the topmost node of a tree called?",
                "Leaf", "Root", "Parent", "Edge", 1);
    addQuestion(topicID, trees, EASY, "A node with no children is called a:",
                "Root", "Internal node", "Leaf", "Sibling", 2);
    addQuestion(topicID, trees, EASY, "How many children can a node of a binary tree have at most?",
                "2", "3", "4", "Any number", 0);
    addQuestion(topicID, trees, EASY, "Which traversal visits nodes in the order Left, Root, Right?",
                "Preorder", "Postorder", "Level-order", "Inorder", 3);
    addQuestion(topicID, trees, EASY, "Inorder traversal of a Binary Search Tree gives the keys in:",
                "Random order", "Sorted ascending order", "Reverse insertion order", "Level order", 1);
    addQuestion(topicID, trees, EASY, "In a BST, every key in the left subtree of a node is ___ the node's key.",
                "Equal to", "Greater than", "Less than", "Unrelated to", 2);
    addQuestion(topicID, trees, EASY, "Which traversal uses a queue to visit nodes level by level?",
                "Level-order", "Inorder", "Preorder", "Postorder", 0);
    addQuestion(topicID, trees, EASY, "Two nodes that share the same parent are called:",
                "Cousins", "Ancestors", "Descendants", "Siblings", 3);

    // ---- Medium
    addQuestion(topicID, trees, MEDIUM,
                "What is the maximum number of nodes in a binary tree of height h (a single root has height 0)?",
                "2^(h+1) - 1", "2^h", "2h + 1", "h^2", 0);
    addQuestion(topicID, trees, MEDIUM,
                "What is the worst-case time to search a BST with n nodes that has degenerated into a chain?",
                "O(1)", "O(n)", "O(log n)", "O(n log n)", 1);
    addQuestion(topicID, trees, MEDIUM,
                "Which BST deletion case needs the inorder successor (or predecessor)?",
                "Deleting a leaf", "Deleting a node with one child", "Deleting the only node",
                "Deleting a node with two children", 3);
    addQuestion(topicID, trees, MEDIUM, "Which balance factors are allowed in an AVL tree?",
                "Any integer", "-1, 0 or +1", "0 only", "0, 1 or 2", 1);
    addQuestion(topicID, trees, MEDIUM,
                "Which pair of traversal sequences is enough to rebuild a binary tree uniquely?",
                "Preorder and Postorder only", "Level-order alone", "Postorder alone",
                "Inorder and Preorder", 3);
    addQuestion(topicID, trees, MEDIUM,
                "A complete binary tree is stored in an array with the root at index 0. Where is the left child of index i?",
                "i + 1", "2i", "2i + 1", "2i + 2", 2);
    addQuestion(topicID, trees, MEDIUM, "How many leaves does a full binary tree with 7 internal nodes have?",
                "8", "7", "14", "15", 0);
    addQuestion(topicID, trees, MEDIUM, "Postorder traversal visits the nodes in the order:",
                "Root, Left, Right", "Left, Root, Right", "Right, Left, Root", "Left, Right, Root", 3);

    // ---- Hard (short calculations / traces)
    // Keys 40,20,60,10,30,50,70 give: 40 root; 20 and 60 below it; 10,30 under 20; 50,70 under 60.
    // Preorder = 40 20 10 30 60 50 70.
    addQuestion(topicID, trees, HARD,
                "Keys 40, 20, 60, 10, 30, 50, 70 are inserted in this order into an empty BST. What is the preorder traversal?",
                "10 20 30 40 50 60 70", "40 20 60 10 30 50 70", "40 20 10 30 60 50 70",
                "10 30 20 50 70 60 40", 2);
    // 10,20,30 is a right-right case: a single LEFT rotation about 10 makes 20 the root.
    addQuestion(topicID, trees, HARD,
                "Keys 10, 20, 30 are inserted in this order into an empty AVL tree. Which rotation restores balance, and which key becomes the root?",
                "Right rotation; 10 is the root", "Left rotation; 20 is the root",
                "Left-Right rotation; 30 is the root", "No rotation is needed", 1);
    // 15 -> 20 -> 25 -> 30 is the longest path: 3 edges.
    addQuestion(topicID, trees, HARD,
                "Keys 15, 10, 20, 8, 12, 25, 30 are inserted in this order into an empty BST. What is its height, counted in edges?",
                "2", "4", "5", "3", 3);
    // Root A; inorder D B E | A | F C. Left: root B (D left, E right). Right: root C with F as left child.
    // Postorder = D E B F C A.
    addQuestion(topicID, trees, HARD,
                "Preorder is A B D E C F and inorder is D B E A F C. What is the postorder traversal?",
                "D B E F C A", "D E B F C A", "D E B C F A", "F D E B C A", 1);
    // Internal nodes = floor(20/2) = 10, so leaves = 20 - 10 = 10.
    addQuestion(topicID, trees, HARD, "How many leaf nodes does a complete binary tree with 20 nodes have?",
                "10", "9", "11", "12", 0);
    // 30 root, 10 left, 20 right child of 10: a Left-Right case; double rotation, 20 becomes the root.
    addQuestion(topicID, trees, HARD,
                "Keys 30, 10, 20 are inserted in this order into an empty AVL tree. Which rotation is needed?",
                "Single left rotation", "Right-Left double rotation", "Single right rotation",
                "Left-Right double rotation", 3);
    // Right subtree of 50 holds 60,70,80; the smallest key there (inorder successor) is 60.
    addQuestion(topicID, trees, HARD,
                "Keys 50, 30, 70, 20, 40, 60, 80 are inserted in a BST, then the root 50 is deleted using its inorder successor. Which key becomes the new root?",
                "40", "70", "60", "30", 2);
    // Preorder root = 1. Inorder 4 2 5 | 1 | 3: only key 3 lies to the right of 1.
    addQuestion(topicID, trees, HARD,
                "Preorder is 1 2 4 5 3 and inorder is 4 2 5 1 3. How many nodes are in the right subtree of the root?",
                "1", "2", "3", "4", 0);

    // =============================================================== GRAPHS
    // ---- Easy
    addQuestion(topicID, graphs, EASY, "A graph is made up of:",
                "Only nodes", "Vertices and edges", "Only edges", "Rows and columns", 1);
    addQuestion(topicID, graphs, EASY, "In an undirected graph, the degree of a vertex is:",
                "The number of edges connected to it", "The number of vertices in the graph",
                "The number of cycles through it", "The length of the longest path", 0);
    addQuestion(topicID, graphs, EASY, "Which data structure does Breadth-First Search (BFS) use?",
                "Stack", "Heap", "Queue", "Hash table", 2);
    addQuestion(topicID, graphs, EASY, "Which data structure does iterative Depth-First Search (DFS) use?",
                "Queue", "Heap", "Hash table", "Stack", 3);
    addQuestion(topicID, graphs, EASY, "A graph whose edges have a direction is called:",
                "Undirected", "Complete", "Directed", "Acyclic", 2);
    addQuestion(topicID, graphs, EASY, "An adjacency matrix for a graph with V vertices has size:",
                "V x V", "V x E", "E x E", "V + E", 0);
    addQuestion(topicID, graphs, EASY, "A path that starts and ends at the same vertex is called a:",
                "Tree", "Leaf", "Matching", "Cycle", 3);
    addQuestion(topicID, graphs, EASY, "A graph in which every pair of vertices is joined by an edge is a:",
                "Sparse graph", "Complete graph", "Directed graph", "Weighted graph", 1);

    // ---- Medium
    addQuestion(topicID, graphs, MEDIUM,
                "A connected undirected graph with V vertices is a tree exactly when it has how many edges?",
                "V", "V + 1", "V - 1", "V / 2", 2);
    addQuestion(topicID, graphs, MEDIUM, "What is the time complexity of BFS on a graph stored as adjacency lists?",
                "O(V + E)", "O(V^2)", "O(E^2)", "O(V log E)", 0);
    addQuestion(topicID, graphs, MEDIUM,
                "Which algorithm finds shortest paths from one source in a graph with non-negative edge weights?",
                "Kruskal's algorithm", "Dijkstra's algorithm", "Prim's algorithm", "Topological sort", 1);
    addQuestion(topicID, graphs, MEDIUM, "A topological ordering exists only for:",
                "Undirected graphs only", "Graphs that contain cycles", "Complete graphs",
                "Directed acyclic graphs", 3);
    addQuestion(topicID, graphs, MEDIUM,
                "How much space does an adjacency-list representation need for a graph with V vertices and E edges?",
                "O(V^2)", "O(E^2)", "O(V + E)", "O(V * E)", 2);
    addQuestion(topicID, graphs, MEDIUM, "Kruskal's algorithm produces:",
                "A shortest-path tree", "A topological order", "Strongly connected components",
                "A minimum spanning tree", 3);
    addQuestion(topicID, graphs, MEDIUM, "Which traversal can be used to check whether an undirected graph is connected?",
                "Either BFS or DFS", "Only BFS", "Only DFS", "Neither", 0);
    addQuestion(topicID, graphs, MEDIUM, "A DFS on a directed graph meets a back edge. What does this show?",
                "The graph is a tree", "The graph contains a cycle", "The graph is bipartite",
                "The graph is complete", 1);

    // ---- Hard (short calculations / traces)
    // Edges 0-1, 0-2, 1-3, 2-3, 3-4. BFS from 0, neighbours in ascending order:
    // 0 ; then 1, 2 ; then 3 (from 1) ; then 4 (from 3)  =>  0 1 2 3 4.
    addQuestion(topicID, graphs, HARD,
                "An undirected graph has edges 0-1, 0-2, 1-3, 2-3 and 3-4. BFS starts at 0 and visits neighbours in ascending order. What is the visiting order?",
                "0 1 3 2 4", "0 2 1 3 4", "0 1 2 3 4", "0 3 1 2 4", 2);
    // Same graph, recursive DFS: 0 -> 1 -> 3 -> 2 (smaller than 4) -> back -> 4  =>  0 1 3 2 4.
    addQuestion(topicID, graphs, HARD,
                "For the same graph (edges 0-1, 0-2, 1-3, 2-3, 3-4), what is the order of a recursive DFS from 0, neighbours in ascending order?",
                "0 1 2 3 4", "0 2 3 1 4", "0 1 3 4 2", "0 1 3 2 4", 3);
    // K5: 5*4/2 = 10 edges.
    addQuestion(topicID, graphs, HARD, "How many edges does a complete undirected graph with 5 vertices have?",
                "10", "20", "5", "25", 0);
    // Graph: A-B 4, A-C 1, B-C 2, B-D 5, C-D 3.  A->C->B costs 1+2 = 3, less than the direct edge 4.
    addQuestion(topicID, graphs, HARD,
                "A weighted undirected graph has edges A-B (4), A-C (1), B-C (2), B-D (5) and C-D (3). What is the shortest distance from A to B?",
                "4", "3", "2", "5", 1);
    // Kruskal: A-C 1, B-C 2, A-B 4 (cycle, skip), C-D 3  =>  1 + 2 + 3 = 6.
    addQuestion(topicID, graphs, HARD,
                "For the same weighted graph (A-B 4, A-C 1, B-C 2, B-D 5, C-D 3), what is the total weight of a minimum spanning tree?",
                "5", "7", "8", "6", 3);
    // 50 x 50 = 2500 entries.
    addQuestion(topicID, graphs, HARD, "How many entries does the adjacency matrix of a graph with 50 vertices contain?",
                "50", "2500", "1250", "100", 1);
    // Valid order must keep 1 before 2 and 3, 2 and 3 before 4, and 4 before 5.
    addQuestion(topicID, graphs, HARD,
                "A directed graph has edges 1->2, 1->3, 2->4, 3->4 and 4->5. Which is a valid topological order?",
                "1 3 2 4 5", "1 2 4 3 5", "2 1 3 4 5", "1 2 3 5 4", 0);
    // A spanning tree of V vertices has V - 1 = 11 edges.
    addQuestion(topicID, graphs, HARD, "How many edges does a spanning tree of a connected graph with 12 vertices have?",
                "10", "12", "11", "13", 2);

    // ============================================================== HASHING
    // ---- Easy
    addQuestion(topicID, hashing, EASY, "A hash function maps:",
                "A key to a position in the table", "A position to its key",
                "Two keys to one value", "A table to a list", 0);
    addQuestion(topicID, hashing, EASY, "When two different keys hash to the same index, it is called a:",
                "Overflow", "Underflow", "Collision", "Traversal", 2);
    addQuestion(topicID, hashing, EASY, "What is the average-case time to search a well-designed hash table?",
                "O(n)", "O(1)", "O(log n)", "O(n^2)", 1);
    addQuestion(topicID, hashing, EASY, "Chaining resolves collisions by:",
                "Deleting the old key", "Storing colliding keys in a linked list at the same index",
                "Ignoring the new key", "Sorting the table", 1);
    addQuestion(topicID, hashing, EASY, "A simple hash function for an integer key k and table size m is:",
                "k * m", "k + m", "k / m", "k mod m", 3);
    addQuestion(topicID, hashing, EASY, "The load factor of a hash table is:",
                "The number of stored keys divided by the table size",
                "The table size divided by the number of stored keys",
                "The number of collisions", "The table size minus the number of keys", 0);
    addQuestion(topicID, hashing, EASY, "Linear probing resolves a collision by:",
                "Using a linked list", "Using a second hash function", "Doubling the table",
                "Checking the following slots one by one", 3);
    addQuestion(topicID, hashing, EASY, "A good hash function should:",
                "Always return 0", "Be very slow", "Spread keys evenly over the table",
                "Depend on the order of insertions", 2);

    // ---- Medium
    // 15 -> slot 5. 25 also hashes to 5 (taken), so linear probing places it in slot 6.
    addQuestion(topicID, hashing, MEDIUM,
                "Table size 10, hash = k mod 10, linear probing. Keys 15 and then 25 are inserted into an empty table. Which slot does 25 take?",
                "5", "6", "7", "0", 1);
    addQuestion(topicID, hashing, MEDIUM, "Which problem is linear probing known for?",
                "Dangling pointers", "Stack overflow", "Primary clustering", "Cache coherence", 2);
    addQuestion(topicID, hashing, MEDIUM,
                "With chaining and load factor alpha, the expected time of an unsuccessful search is:",
                "O(alpha^2)", "O(1 + alpha)", "O(log alpha)", "O(n) always", 1);
    addQuestion(topicID, hashing, MEDIUM, "Why is a prime number often chosen as the table size?",
                "It reduces clustering when keys follow a pattern", "It makes the table smaller",
                "It removes the need for a hash function", "It guarantees no collisions", 0);
    addQuestion(topicID, hashing, MEDIUM,
                "In open addressing, why can simply emptying a deleted key's slot cause problems?",
                "The hash value changes", "The table shrinks", "The load factor doubles",
                "A later search may stop at the empty slot and miss keys", 3);
    // 0.75 * 16 = 12.
    addQuestion(topicID, hashing, MEDIUM, "A table of size 16 has a load factor of 0.75. How many keys does it hold?",
                "8", "10", "12", "16", 2);
    addQuestion(topicID, hashing, MEDIUM, "Which collision method allows a load factor greater than 1?",
                "Chaining", "Linear probing", "Quadratic probing", "Double hashing", 0);
    addQuestion(topicID, hashing, MEDIUM, "What does rehashing mean?",
                "Deleting all keys", "Swapping two keys", "Sorting the buckets",
                "Re-inserting all keys into a larger table using the new size", 3);

    // ---- Hard (short calculations / traces)
    // Size 7, hash = k mod 7: 10, 17, 24 and 3 all hash to 3. Slots 3, 4, 5 fill; the key 3 lands in slot 6.
    addQuestion(topicID, hashing, HARD,
                "Table size 7, hash = k mod 7, linear probing. Keys 10, 17, 24 and 3 are inserted in this order. Which slot holds key 3?",
                "3", "4", "5", "6", 3);
    // Size 11, probe (h + i^2) mod 11. 22 -> 0. 33 -> 0 taken, i=1 -> 1. 44 -> 0, 1 taken, i=2 -> 4.
    addQuestion(topicID, hashing, HARD,
                "Table size 11, hash = k mod 11, quadratic probing with (h + i^2) mod 11. Keys 22, 33 and 44 are inserted in this order. Which slot holds 44?",
                "1", "2", "4", "3", 2);
    // 8 -> slot 1. 15: h1 = 1 (taken); h2 = 5 - (15 mod 5) = 5; slot (1 + 5) mod 7 = 6.
    addQuestion(topicID, hashing, HARD,
                "Table size 7, h1(k) = k mod 7, h2(k) = 5 - (k mod 5), double hashing. Keys 8 and then 15 are inserted into an empty table. Which slot does 15 take?",
                "2", "6", "5", "1", 1);
    // Size 5, hash = k mod 5: 12, 22, 7, 17 all hash to 2 (chain of 4); 3 hashes to 3.
    addQuestion(topicID, hashing, HARD,
                "Table size 5, hash = k mod 5, chaining. Keys 12, 22, 7, 17 and 3 are inserted. How many keys are in the longest chain?",
                "4", "3", "2", "5", 0);
    // 4 keys -> 4/8 = 0.5 (not above 0.5). The 5th key gives 5/8 = 0.625, which exceeds 0.5.
    addQuestion(topicID, hashing, HARD,
                "A table of size 8 doubles as soon as its load factor exceeds 0.5. Which insertion triggers the resize?",
                "The 4th", "The 5th", "The 6th", "The 8th", 1);
    // Slots 5, 6, 7 hold other keys. Probing 45 examines 5, 6, 7 (all occupied), then 8 (empty): 4 slots.
    addQuestion(topicID, hashing, HARD,
                "Table size 10, hash = k mod 10, linear probing. Slots 5, 6 and 7 hold keys 15, 25 and 35; every other slot is empty. How many slots are examined when searching for the absent key 45?",
                "1", "3", "4", "5", 2);
    // h = 3, m = 13: i=0 -> 3, i=1 -> 4, i=2 -> 3+4 = 7, i=3 -> 3+9 = 12.
    addQuestion(topicID, hashing, HARD,
                "Quadratic probing with (h + i^2) mod 13 and h = 3. What are the probe positions for i = 0, 1, 2, 3?",
                "3, 4, 7, 12", "3, 4, 5, 6", "3, 5, 9, 15", "3, 4, 8, 14", 0);
    // Insert at head: after 4, 14, 24 the list reads 24 -> 14 -> 4.
    addQuestion(topicID, hashing, HARD,
                "Table size 10, hash = k mod 10, chaining with insertion at the head of each list. Keys 4, 14 and 24 are inserted in this order. How does the list at index 4 read from head to tail?",
                "4 -> 14 -> 24", "14 -> 4 -> 24", "24 -> 4 -> 14", "24 -> 14 -> 4", 3);
}

// ============================================================ ALGORITHMS
static void loadAlgorithms() {
    int topicID = addTopic("Algorithms");
    int sorting = addSubtopic(topicID, "Sorting");
    int searching = addSubtopic(topicID, "Searching");
    int complexity = addSubtopic(topicID, "Complexity Analysis");

    // ---------------------------------------------------------------- Sorting
    // ---- Easy
    addQuestion(topicID, sorting, EASY, "Which sorting algorithm repeatedly swaps adjacent elements that are in the wrong order?",
                "Bubble Sort", "Merge Sort", "Heap Sort", "Counting Sort", 0);
    addQuestion(topicID, sorting, EASY, "Which algorithm repeatedly selects the smallest remaining element and moves it to the front?",
                "Insertion Sort", "Quick Sort", "Selection Sort", "Shell Sort", 2);
    addQuestion(topicID, sorting, EASY, "A sorting algorithm is called stable if:",
                "it uses no extra memory", "equal keys keep their original relative order", "it always runs in O(n) time", "it never swaps two elements", 1);
    addQuestion(topicID, sorting, EASY, "Which sort works like arranging playing cards in your hand one card at a time?",
                "Selection Sort", "Insertion Sort", "Heap Sort", "Radix Sort", 1);
    addQuestion(topicID, sorting, EASY, "What is the best-case time of Bubble Sort (with an early-exit check) on an already sorted array?",
                "O(n^2)", "O(n)", "O(log n)", "O(n log n)", 1);
    addQuestion(topicID, sorting, EASY, "Which sort splits the array in half, sorts each half and then merges the halves?",
                "Bubble Sort", "Selection Sort", "Insertion Sort", "Merge Sort", 3);
    addQuestion(topicID, sorting, EASY, "After the first pass of Bubble Sort (ascending order), which element is certain to be in its final position?",
                "The smallest", "The median", "The first", "The largest", 3);
    addQuestion(topicID, sorting, EASY, "Which sorting algorithm is built on the Max Heap data structure?",
                "Merge Sort", "Shell Sort", "Heap Sort", "Bucket Sort", 2);
    // ---- Medium
    addQuestion(topicID, sorting, MEDIUM, "What is the worst-case time complexity of Quick Sort?",
                "O(n log n)", "O(n^2)", "O(n)", "O(log n)", 1);
    addQuestion(topicID, sorting, MEDIUM, "What is the time complexity of Merge Sort in the best, average and worst cases?",
                "O(n)", "O(n^2)", "O(log n)", "O(n log n)", 3);
    addQuestion(topicID, sorting, MEDIUM, "Which of these sorts is NOT stable in its usual array implementation?",
                "Merge Sort", "Insertion Sort", "Selection Sort", "Bubble Sort", 2);
    addQuestion(topicID, sorting, MEDIUM, "Which sort needs O(n) extra memory in its standard array implementation?",
                "Heap Sort", "Insertion Sort", "Selection Sort", "Merge Sort", 3);
    addQuestion(topicID, sorting, MEDIUM, "In Quick Sort, what does the partition step do?",
                "Splits the array into two equal halves", "Places the pivot in its final position, with smaller keys before it and larger keys after it", "Merges two sorted halves", "Finds the maximum and moves it to the end", 1);
    addQuestion(topicID, sorting, MEDIUM, "Insertion Sort performs best when the input is:",
                "already sorted or nearly sorted", "sorted in reverse order", "made of random values", "very large with few duplicates", 0);
    addQuestion(topicID, sorting, MEDIUM, "How many comparisons does Selection Sort make on n elements, whatever the input order?",
                "n - 1", "n log n", "n^2", "n(n - 1) / 2", 3);
    addQuestion(topicID, sorting, MEDIUM, "How many times can 16 elements be halved (as Merge Sort does) until every part has 1 element?",
                "3", "8", "16", "4", 3);
    // ---- Hard
    addQuestion(topicID, sorting, HARD, "Bubble Sort (ascending, swapping adjacent pairs) is applied to [5, 1, 4, 2]. What does the array look like after the first full pass?",
                "1, 4, 2, 5", "1, 2, 4, 5", "1, 4, 5, 2", "4, 1, 2, 5", 0);
    addQuestion(topicID, sorting, HARD, "Insertion Sort is applied to [4, 3, 2, 1]. How many times is an element shifted one place to the right in total?",
                "3", "6", "4", "10", 1);
    addQuestion(topicID, sorting, HARD, "Quick Sort with Lomuto partition (last element as pivot) is applied to [3, 8, 2, 5, 1, 4]. What is the array after the first partition?",
                "3, 2, 1, 4, 5, 8", "1, 2, 3, 4, 5, 8", "3, 2, 1, 4, 8, 5", "3, 8, 2, 1, 4, 5", 2);
    addQuestion(topicID, sorting, HARD, "Which recurrence describes Quick Sort in the worst case (sorted input, last element as pivot)?",
                "T(n) = 2T(n/2) + n", "T(n) = T(n - 1) + n", "T(n) = T(n/2) + 1", "T(n) = 2T(n - 1) + 1", 1);
    addQuestion(topicID, sorting, HARD, "Building a Max Heap from n elements with the bottom-up method costs:",
                "O(n)", "O(n log n)", "O(n^2)", "O(log n)", 0);
    addQuestion(topicID, sorting, HARD, "Any comparison-based sorting algorithm needs at least how many comparisons in the worst case?",
                "Omega(n log n)", "Omega(n)", "Omega(n^2)", "Omega(log n)", 0);
    addQuestion(topicID, sorting, HARD, "Counting Sort is applied to n integers in the range 0 to k. What is its time complexity?",
                "O(n log k)", "O(n * k)", "O(n + k)", "O(n^2)", 2);
    addQuestion(topicID, sorting, HARD, "The standard merge of the sorted arrays [1, 4, 7] and [2, 3, 9] stops comparing as soon as one array is used up. How many comparisons are made?",
                "4", "5", "6", "3", 1);

    // ---------------------------------------------------------------- Searching
    // ---- Easy
    addQuestion(topicID, searching, EASY, "Which search checks the elements one by one from the start?",
                "Binary search", "Interpolation search", "Exponential search", "Linear search", 3);
    addQuestion(topicID, searching, EASY, "Binary search requires the array to be:",
                "of even length", "sorted", "free of duplicates", "stored in a linked list", 1);
    addQuestion(topicID, searching, EASY, "What is the worst-case time of linear search on n elements?",
                "O(1)", "O(log n)", "O(n)", "O(n^2)", 2);
    addQuestion(topicID, searching, EASY, "What is the worst-case time of binary search on n elements?",
                "O(n)", "O(1)", "O(n log n)", "O(log n)", 3);
    addQuestion(topicID, searching, EASY, "Binary search compares the target with which element first?",
                "The first element", "The last element", "The middle element", "A random element", 2);
    addQuestion(topicID, searching, EASY, "What is the best case of linear search?",
                "The target is the last element", "The target is absent", "The array is sorted", "The target is the first element", 3);
    addQuestion(topicID, searching, EASY, "When a linear search finds nothing, a function commonly returns:",
                "0", "the last index", "-1 (meaning not found)", "the smallest element", 2);
    addQuestion(topicID, searching, EASY, "Binary search repeatedly does what to the search range?",
                "Halves it", "Doubles it", "Shuffles it", "Leaves it unchanged", 0);
    // ---- Medium
    addQuestion(topicID, searching, MEDIUM, "At most how many comparisons does binary search need on a sorted array of 1000 elements?",
                "10", "7", "100", "500", 0);
    addQuestion(topicID, searching, MEDIUM, "Binary search runs on [2, 5, 8, 12, 16, 23, 38, 56] (indices 0 to 7) with mid = (low + high) / 2 using integer division. Which index is checked first?",
                "4", "2", "3", "7", 2);
    addQuestion(topicID, searching, MEDIUM, "What is the auxiliary space of a recursive binary search?",
                "O(1)", "O(log n)", "O(n)", "O(n log n)", 1);
    addQuestion(topicID, searching, MEDIUM, "What is the average number of comparisons of a successful linear search over n distinct, equally likely positions?",
                "(n + 1) / 2", "1", "log n", "n^2", 0);
    addQuestion(topicID, searching, MEDIUM, "When is linear search the better choice?",
                "When the data is sorted and searched millions of times", "When the array is sorted and accessed by index", "When the data is unsorted and is searched only once", "When the list is huge and sorted", 2);
    addQuestion(topicID, searching, MEDIUM, "A sentinel linear search places the target at the end of the array to:",
                "sort the array", "reduce the time to O(log n)", "find all duplicates", "avoid testing the index bound in every iteration", 3);
    addQuestion(topicID, searching, MEDIUM, "Binary search for 11 in [1, 3, 5, 7, 9, 11, 13] (low = 0, high = 6). How many elements are compared?",
                "1", "3", "2", "6", 2);
    addQuestion(topicID, searching, MEDIUM, "In an iterative binary search with inclusive bounds, which condition keeps the loop running?",
                "low < high", "low > high", "low <= high", "mid == target", 2);
    // ---- Hard
    addQuestion(topicID, searching, HARD, "Binary search with mid = (low + high) / 2 looks for 24 in [3, 6, 9, 12, 15, 18, 21, 24, 27] (indices 0 to 8). Which middle values are examined, in order?",
                "15, 24", "15, 21, 24", "12, 21, 24", "15, 18, 21, 24", 1);
    addQuestion(topicID, searching, HARD, "Which expression for the middle index avoids integer overflow when low and high are large?",
                "(low + high) / 2", "(high - low) * 2", "low * high / 2", "low + (high - low) / 2", 3);
    addQuestion(topicID, searching, HARD, "A sorted array has n = 2^20 elements. What is the maximum number of loop iterations of binary search?",
                "21", "20", "19", "1,048,576", 0);
    addQuestion(topicID, searching, HARD, "Interpolation search reaches about O(log log n) when the keys are:",
                "sorted and uniformly distributed", "sorted with many duplicates", "unsorted", "clustered exponentially", 0);
    addQuestion(topicID, searching, HARD, "Which technique first finds a range by doubling an index and then runs binary search inside it?",
                "Jump search", "Exponential search", "Linear probing", "Sentinel search", 1);
    addQuestion(topicID, searching, HARD, "Jump search on a sorted array with the best block size has which time complexity?",
                "O(sqrt n)", "O(log n)", "O(n)", "O(n log n)", 0);
    addQuestion(topicID, searching, HARD, "Linear search is used once for each of the n distinct keys of an array, and the keys are looked up in array order. How many comparisons are made in total?",
                "n", "n^2", "n(n + 1) / 2", "n log n", 2);
    addQuestion(topicID, searching, HARD, "A standard binary search that returns as soon as mid equals the target is run for 5 on [1, 5, 5, 5, 9]. Which index does it return?",
                "1", "0", "2", "3", 2);

    // ---------------------------------------------------------------- Complexity Analysis
    // ---- Easy
    addQuestion(topicID, complexity, EASY, "What does Big-O notation describe?",
                "An upper bound on the growth rate", "The exact running time in seconds", "The amount of RAM installed", "The number of lines of code", 0);
    addQuestion(topicID, complexity, EASY, "Which of these is the smallest (best) complexity for large n?",
                "O(1)", "O(n)", "O(log n)", "O(n^2)", 0);
    addQuestion(topicID, complexity, EASY, "What is the time complexity of reading an array element by its index?",
                "O(n)", "O(log n)", "O(1)", "O(n^2)", 2);
    addQuestion(topicID, complexity, EASY, "A single loop that runs from 1 to n has which time complexity?",
                "O(1)", "O(log n)", "O(n^2)", "O(n)", 3);
    addQuestion(topicID, complexity, EASY, "Two nested loops that each run n times give which time complexity?",
                "O(n)", "O(2n)", "O(log n)", "O(n^2)", 3);
    addQuestion(topicID, complexity, EASY, "Which term dominates 3n^2 + 5n + 7 as n grows large?",
                "5n", "7", "3n^2", "All terms equally", 2);
    addQuestion(topicID, complexity, EASY, "Time complexity measures:",
                "how the running time grows with the input size", "how many bytes the program file uses", "how many users run the program", "how many comments the code has", 0);
    addQuestion(topicID, complexity, EASY, "Space complexity measures:",
                "how long the program takes", "how the memory use grows with the input size", "how many functions it has", "how fast the CPU is", 1);
    // ---- Medium
    addQuestion(topicID, complexity, MEDIUM, "What is the time complexity of: for (i = 1; i < n; i *= 2) { ... }?",
                "O(log n)", "O(n)", "O(n^2)", "O(sqrt n)", 0);
    addQuestion(topicID, complexity, MEDIUM, "Simplify O(n^2 + n log n + 100).",
                "O(n log n)", "O(n^2 + n log n)", "O(n^2)", "O(100)", 2);
    addQuestion(topicID, complexity, MEDIUM, "What is the tightest Big-O bound for f(n) = 4n + 10?",
                "O(1)", "O(log n)", "O(n^2)", "O(n)", 3);
    addQuestion(topicID, complexity, MEDIUM, "A loop over n items calls binary search on a sorted array of n items in each iteration. What is the total time?",
                "O(n)", "O(log n)", "O(n^2)", "O(n log n)", 3);
    addQuestion(topicID, complexity, MEDIUM, "Which notation gives a tight bound (both upper and lower)?",
                "Big-O", "Big-Theta", "Big-Omega", "Little-o", 1);
    addQuestion(topicID, complexity, MEDIUM, "Which list is in increasing order of growth?",
                "O(n), O(log n), O(n^2), O(n log n)", "O(n^2), O(n log n), O(n), O(log n)", "O(log n), O(n log n), O(n), O(n^2)", "O(log n), O(n), O(n log n), O(n^2)", 3);
    addQuestion(topicID, complexity, MEDIUM, "A recursive Fibonacci function calls fib(n - 1) and fib(n - 2) with no memoization. Its time complexity is about:",
                "O(2^n)", "O(n)", "O(n^2)", "O(log n)", 0);
    addQuestion(topicID, complexity, MEDIUM, "A function creates one array of size n and a few int variables. Its space complexity is:",
                "O(n)", "O(1)", "O(log n)", "O(n^2)", 0);
    // ---- Hard
    addQuestion(topicID, complexity, HARD, "for (i = 0; i < n; i++) for (j = 0; j < i; j++) { work; } How many times does work run for n = 5?",
                "25", "15", "10", "20", 2);
    addQuestion(topicID, complexity, HARD, "Solve the recurrence T(n) = T(n/2) + 1.",
                "O(n)", "O(log n)", "O(1)", "O(n log n)", 1);
    addQuestion(topicID, complexity, HARD, "Solve T(n) = 2T(n/2) + n using the Master theorem.",
                "O(n)", "O(n^2)", "O(log n)", "O(n log n)", 3);
    addQuestion(topicID, complexity, HARD, "What is the time complexity of: for (i = 1; i <= n; i++) for (j = 1; j <= n; j *= 2) { ... }?",
                "O(n^2)", "O(n)", "O(log^2 n)", "O(n log n)", 3);
    addQuestion(topicID, complexity, HARD, "Which statement about growth rates is correct?",
                "n log n is O(n^2)", "n^2 is O(n log n)", "2^n is O(n^3)", "n is O(log n)", 0);
    addQuestion(topicID, complexity, HARD, "An O(n^2) algorithm takes 1 second for n = 1000. About how long will it take for n = 4000?",
                "4 seconds", "16 seconds", "8 seconds", "64 seconds", 1);
    addQuestion(topicID, complexity, HARD, "What is the amortised cost of appending to a dynamic array that doubles its capacity when full?",
                "O(n) per append", "O(1) per append", "O(log n) per append", "O(n^2) per append", 1);
    addQuestion(topicID, complexity, HARD, "Which loop runs in O(sqrt n) time?",
                "for (i = 1; i <= n; i *= 2)", "for (i = 1; i * i <= n; i++)", "for (i = 1; i <= n; i++)", "for (i = n; i > 1; i /= 3)", 1);
}

// ============================================================ OPERATING SYSTEMS
static void loadOperatingSystems() {
    int topicID = addTopic("Operating Systems");
    int processes = addSubtopic(topicID, "Processes and Threads");
    int memory = addSubtopic(topicID, "Memory Management");
    int scheduling = addSubtopic(topicID, "CPU Scheduling");

    // ---------------------------------------------------------------- Processes and Threads
    // ---- Easy
    addQuestion(topicID, processes, EASY, "What is a process?",
                "A file stored on disk", "A program in execution", "A piece of hardware", "A compiler error", 1);
    addQuestion(topicID, processes, EASY, "Which of these is NOT a basic process state?",
                "Ready", "Compiled", "Running", "Waiting", 1);
    addQuestion(topicID, processes, EASY, "Which structure stores a process's state, registers and other details?",
                "Page table", "File allocation table", "Process Control Block (PCB)", "Interrupt vector", 2);
    addQuestion(topicID, processes, EASY, "A process that is waiting for the CPU to be assigned to it is in which state?",
                "Ready", "Running", "Terminated", "New", 0);
    addQuestion(topicID, processes, EASY, "A thread is best described as:",
                "a separate program with its own memory", "a type of file", "a hardware interrupt", "a lightweight unit of execution inside a process", 3);
    addQuestion(topicID, processes, EASY, "Which UNIX system call creates a new process?",
                "fork()", "open()", "read()", "close()", 0);
    addQuestion(topicID, processes, EASY, "What is a process called whose parent has finished while it is still running?",
                "Zombie process", "Daemon process", "Child thread", "Orphan process", 3);
    addQuestion(topicID, processes, EASY, "Which of these is shared by all threads of one process?",
                "The stack", "Code, data and heap", "The program counter", "The register values", 1);
    // ---- Medium
    addQuestion(topicID, processes, MEDIUM, "What does a context switch do?",
                "Deletes a finished process", "Increases the CPU clock speed", "Moves a file to disk", "Saves the state of one process and loads the state of another", 3);
    addQuestion(topicID, processes, MEDIUM, "Which transition happens when a running process requests an I/O operation?",
                "Running to Ready", "Running to Waiting (Blocked)", "Ready to Running", "Waiting to Terminated", 1);
    addQuestion(topicID, processes, MEDIUM, "What does fork() return in the child process?",
                "0", "The child's PID", "-1", "The parent's PID", 0);
    addQuestion(topicID, processes, MEDIUM, "A zombie process is one that:",
                "has finished but still has an entry in the process table", "is still running without a parent", "is waiting for the CPU", "has been swapped out", 0);
    addQuestion(topicID, processes, MEDIUM, "Which IPC mechanism gives a one-way byte stream between related processes?",
                "Semaphore", "Page table", "Pipe", "Interrupt", 2);
    addQuestion(topicID, processes, MEDIUM, "What is a race condition?",
                "The result depends on the unpredictable order in which processes access shared data", "Two processes finishing at the same time with the same result", "A process running faster than the CPU clock", "A scheduler giving priority to short jobs", 0);
    addQuestion(topicID, processes, MEDIUM, "Which of these is a necessary condition for deadlock?",
                "Preemption", "Time slicing", "Spooling", "Circular wait", 3);
    addQuestion(topicID, processes, MEDIUM, "With user-level threads, the kernel is:",
                "responsible for scheduling each thread", "unaware of the individual threads", "required to create each thread", "able to run the threads on separate cores independently", 1);
    // ---- Hard
    addQuestion(topicID, processes, HARD, "A program calls fork() three times in a row with no conditions. How many processes exist in total, including the original?",
                "8", "3", "6", "9", 0);
    addQuestion(topicID, processes, HARD, "Which Coffman condition is broken if a process must request all its resources at once, before it starts?",
                "Hold and wait", "Mutual exclusion", "No preemption", "Circular wait", 0);
    addQuestion(topicID, processes, HARD, "A binary semaphore (initial value 1) is mainly used to:",
                "allow unlimited access", "let only one process at a time enter a critical section", "block every process forever", "raise a timer interrupt", 1);
    addQuestion(topicID, processes, HARD, "A resource has 3 instances. P1, P2 and P3 each hold one instance and each requests one more. Is the system deadlocked?",
                "No: one process can always finish", "No: only mutual exclusion is violated", "Yes: no instance is free and every process waits", "It cannot be determined", 2);
    addQuestion(topicID, processes, HARD, "How does a process become a zombie, and how is it removed?",
                "It crashes, and the kernel reboots", "It is swapped out, and the pager frees it", "It exits, and its parent calls wait() to collect it", "It loops forever, and a timer kills it", 2);
    addQuestion(topicID, processes, HARD, "Which item is kept separately for each thread instead of being shared?",
                "Open file table", "Heap memory", "Stack and register set", "Global variables", 2);
    addQuestion(topicID, processes, HARD, "The Banker's algorithm is used for:",
                "deadlock detection only", "page replacement", "disk scheduling", "deadlock avoidance", 3);
    addQuestion(topicID, processes, HARD, "Priority inversion occurs when:",
                "a high-priority process runs forever", "two processes have the same priority", "the scheduler uses round robin", "a low-priority process holding a lock delays a high-priority process", 3);

    // ---------------------------------------------------------------- Memory Management
    // ---- Easy
    addQuestion(topicID, memory, EASY, "What is virtual memory?",
                "A technique that lets programs use more memory than the physical RAM by using disk space", "A faster type of RAM chip", "A cache inside the CPU", "Memory used only by the kernel", 0);
    addQuestion(topicID, memory, EASY, "A page is:",
                "a fixed-size block of a process's address space", "a variable-size block of disk", "a CPU register", "a network packet", 0);
    addQuestion(topicID, memory, EASY, "What does the page table store?",
                "The mapping from pages to frames", "The list of running processes", "The order of disk requests", "The CPU clock speed", 0);
    addQuestion(topicID, memory, EASY, "A page fault occurs when:",
                "the requested page is not in physical memory", "the CPU overheats", "a process finishes", "the disk is full", 0);
    addQuestion(topicID, memory, EASY, "Which term names a fixed-size block of physical memory?",
                "Frame", "Page", "Segment", "Sector", 0);
    addQuestion(topicID, memory, EASY, "Internal fragmentation is wasted space:",
                "between two allocated blocks", "on the disk platter", "in the CPU cache only", "inside an allocated block", 3);
    addQuestion(topicID, memory, EASY, "Which memory is the fastest?",
                "Hard disk", "CPU registers", "Main memory (RAM)", "Solid state drive", 1);
    addQuestion(topicID, memory, EASY, "Paging mainly helps to avoid:",
                "all internal fragmentation", "page faults", "external fragmentation", "context switches", 2);
    // ---- Medium
    addQuestion(topicID, memory, MEDIUM, "A process of 10,000 bytes uses 4 KB pages (4096 bytes). How many pages does it need?",
                "2", "4", "10", "3", 3);
    addQuestion(topicID, memory, MEDIUM, "With 4096-byte pages, logical address 9000 lies in which page, at which offset?",
                "Page 2, offset 808", "Page 2, offset 4904", "Page 3, offset 808", "Page 1, offset 4904", 0);
    addQuestion(topicID, memory, MEDIUM, "Which page replacement algorithm removes the page that has been in memory the longest?",
                "LRU", "Optimal", "FIFO", "LFU", 2);
    addQuestion(topicID, memory, MEDIUM, "Which page replacement algorithm removes the page that has not been used for the longest time?",
                "FIFO", "MRU", "LRU", "Random", 2);
    addQuestion(topicID, memory, MEDIUM, "What is thrashing?",
                "A CPU running too hot", "Fragmentation of the disk", "Excessive paging, so the CPU spends most of its time swapping pages", "A process stuck in an infinite loop", 2);
    addQuestion(topicID, memory, MEDIUM, "What is the role of the TLB?",
                "It caches recent page-table translations to speed up address translation", "It stores the process's code", "It schedules disk reads", "It holds the stack of each thread", 0);
    addQuestion(topicID, memory, MEDIUM, "Which allocation strategy chooses the smallest free hole that is big enough?",
                "First fit", "Worst fit", "Next fit", "Best fit", 3);
    addQuestion(topicID, memory, MEDIUM, "Segmentation divides memory according to:",
                "equal fixed-size blocks", "disk sectors", "CPU cores", "logical units such as code, data and stack", 3);
    // ---- Hard
    addQuestion(topicID, memory, HARD, "FIFO page replacement uses 3 frames for the reference string 1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5. How many page faults occur?",
                "8", "10", "9", "7", 2);
    addQuestion(topicID, memory, HARD, "FIFO on the string 1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5 gives 10 faults with 4 frames, more than the 9 faults with 3 frames. What is this effect called?",
                "Belady's anomaly", "Thrashing", "Fragmentation", "Priority inversion", 0);
    addQuestion(topicID, memory, HARD, "LRU with 3 frames serves the reference string 7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2. How many page faults occur?",
                "7", "9", "10", "12", 1);
    addQuestion(topicID, memory, HARD, "Optimal replacement with 3 frames serves the string 7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2. How many page faults occur?",
                "9", "6", "7", "10", 2);
    addQuestion(topicID, memory, HARD, "A system has 32-bit logical addresses and 4 KB pages. How many bits form the page number?",
                "12", "10", "20", "32", 2);
    addQuestion(topicID, memory, HARD, "With 32-bit addresses and 4 KB pages, how many entries does a single-level page table need?",
                "2^12 (4,096)", "2^32", "2^10 (1,024)", "2^20 (1,048,576)", 3);
    addQuestion(topicID, memory, HARD, "A TLB hit costs 10 ns and a miss costs 110 ns (including the page-table lookup). With a 90% hit rate, what is the effective access time?",
                "10 ns", "30 ns", "20 ns", "100 ns", 2);
    addQuestion(topicID, memory, HARD, "A process of 10,000 bytes is stored in 4096-byte pages. How many bytes are wasted in its last page?",
                "96 bytes", "2288 bytes", "4096 bytes", "1808 bytes", 1);

    // ---------------------------------------------------------------- CPU Scheduling
    // ---- Easy
    addQuestion(topicID, scheduling, EASY, "Which scheduling algorithm runs processes in the order in which they arrive?",
                "SJF", "FCFS", "Round Robin", "Priority scheduling", 1);
    addQuestion(topicID, scheduling, EASY, "Round Robin gives each process:",
                "the whole CPU until it finishes", "a fixed time slice (quantum) in turn", "priority by memory use", "a random disk block", 1);
    addQuestion(topicID, scheduling, EASY, "The turnaround time of a process is:",
                "the time it runs on the CPU only", "arrival time plus burst time", "the time until its first response", "completion time minus arrival time", 3);
    addQuestion(topicID, scheduling, EASY, "Burst time is:",
                "the CPU time a process needs to finish", "the time it waits in the queue", "the time it spends on I/O only", "the time a user waits for a reply", 0);
    addQuestion(topicID, scheduling, EASY, "Which scheduler picks the process with the shortest next CPU burst?",
                "FCFS", "Round Robin", "Multilevel queue", "SJF", 3);
    addQuestion(topicID, scheduling, EASY, "Waiting time is:",
                "the time it spends running", "the time it spends on disk", "the time the computer needs to boot", "the time a process spends in the ready queue", 3);
    addQuestion(topicID, scheduling, EASY, "Which algorithm is non-preemptive by nature?",
                "Round Robin", "SRTF (preemptive SJF)", "Preemptive priority", "FCFS", 3);
    addQuestion(topicID, scheduling, EASY, "The goal of CPU scheduling is to:",
                "increase the disk size", "encrypt processes", "keep the CPU busy and share it among processes", "reduce the screen brightness", 2);
    // ---- Medium
    addQuestion(topicID, scheduling, MEDIUM, "FCFS runs P1 (burst 5), P2 (burst 3) and P3 (burst 2), all arriving at time 0 in that order. What is P3's waiting time?",
                "5", "8", "3", "10", 1);
    addQuestion(topicID, scheduling, MEDIUM, "For the same processes (P1 = 5, P2 = 3, P3 = 2, FCFS, all arrive at 0), what is the average waiting time?",
                "3.33", "4.33", "5.00", "8.00", 1);
    addQuestion(topicID, scheduling, MEDIUM, "Which problem can SJF cause for long jobs?",
                "Deadlock", "Starvation", "Thrashing", "Fragmentation", 1);
    addQuestion(topicID, scheduling, MEDIUM, "Which technique reduces starvation in priority scheduling?",
                "Paging", "Aging", "Spooling", "Swapping out", 1);
    addQuestion(topicID, scheduling, MEDIUM, "Round Robin with a very large time quantum behaves like:",
                "SJF", "Priority scheduling", "FCFS", "A multilevel feedback queue", 2);
    addQuestion(topicID, scheduling, MEDIUM, "Round Robin with a very small quantum causes:",
                "starvation of short jobs", "deadlock", "too many context switches", "no preemption", 2);
    addQuestion(topicID, scheduling, MEDIUM, "SJF runs P1 (burst 6), P2 (burst 2) and P3 (burst 4), all arriving at time 0. In which order do they run?",
                "P1, P2, P3", "P2, P1, P3", "P3, P2, P1", "P2, P3, P1", 3);
    addQuestion(topicID, scheduling, MEDIUM, "The convoy effect is mostly seen in:",
                "Round Robin", "SRTF", "FCFS", "Priority scheduling with aging", 2);
    // ---- Hard
    addQuestion(topicID, scheduling, HARD, "Round Robin with quantum 2 serves P1 (burst 5), P2 (burst 3) and P3 (burst 1), all arriving at 0 in that order. At what time does P1 finish?",
                "5", "9", "8", "10", 1);
    addQuestion(topicID, scheduling, HARD, "In the same Round Robin example (quantum 2; P1 = 5, P2 = 3, P3 = 1), what is P2's waiting time?",
                "3", "4", "7", "5", 3);
    addQuestion(topicID, scheduling, HARD, "SRTF: P1 arrives at 0 with burst 7, P2 at 2 with burst 4, P3 at 4 with burst 1. In which order do they complete?",
                "P1, P2, P3", "P2, P3, P1", "P3, P1, P2", "P3, P2, P1", 3);
    addQuestion(topicID, scheduling, HARD, "In the same SRTF example, what is the average waiting time?",
                "3.00", "2.00", "4.00", "5.00", 1);
    addQuestion(topicID, scheduling, HARD, "In a multilevel feedback queue, a process that uses its whole quantum is usually:",
                "moved to a higher-priority queue", "removed from the system", "moved to a lower-priority queue", "given an infinite quantum", 2);
    addQuestion(topicID, scheduling, HARD, "Which algorithm gives the minimum average waiting time when all processes arrive together?",
                "SJF", "FCFS", "Round Robin", "Priority scheduling", 0);
    addQuestion(topicID, scheduling, HARD, "12 processes complete in 4 seconds. What is the throughput?",
                "3 processes per second", "48 processes per second", "0.33 processes per second", "12 processes per second", 0);
    addQuestion(topicID, scheduling, HARD, "FCFS runs P1 (burst 24), P2 (burst 3) and P3 (burst 3), all arriving at 0 in that order. What is the average waiting time?",
                "3", "17", "10", "27", 1);
}

// ============================================================ DATABASES
static void loadDatabases() {
    int topicID = addTopic("Databases");
    int sql = addSubtopic(topicID, "SQL Basics");
    int normalization = addSubtopic(topicID, "Normalization");
    int transactions = addSubtopic(topicID, "Transactions");

    // ---------------------------------------------------------------- SQL Basics
    // ---- Easy
    addQuestion(topicID, sql, EASY, "Which SQL statement retrieves data from a table?",
                "INSERT", "SELECT", "UPDATE", "DELETE", 1);
    addQuestion(topicID, sql, EASY, "Which clause filters rows?",
                "WHERE", "ORDER BY", "GROUP BY", "FROM", 0);
    addQuestion(topicID, sql, EASY, "Which statement adds a new row to a table?",
                "SELECT", "ALTER", "DROP", "INSERT", 3);
    addQuestion(topicID, sql, EASY, "Which clause sorts the result?",
                "WHERE", "HAVING", "ORDER BY", "JOIN", 2);
    addQuestion(topicID, sql, EASY, "Which keyword removes duplicate rows from a result?",
                "DISTINCT", "LIMIT", "GROUP", "UNION ALL", 0);
    addQuestion(topicID, sql, EASY, "What does SELECT * FROM students; return?",
                "Only the first row", "All columns of all rows", "Only the column names", "The number of rows", 1);
    addQuestion(topicID, sql, EASY, "Which function counts rows?",
                "SUM()", "COUNT()", "AVG()", "MAX()", 1);
    addQuestion(topicID, sql, EASY, "Which statement changes existing data in a row?",
                "INSERT", "CREATE", "SELECT", "UPDATE", 3);
    // ---- Medium
    addQuestion(topicID, sql, MEDIUM, "Which clause filters groups after GROUP BY?",
                "HAVING", "WHERE", "ORDER BY", "DISTINCT", 0);
    addQuestion(topicID, sql, MEDIUM, "An INNER JOIN returns:",
                "only the rows with matching values in both tables", "all rows of both tables", "all rows of the left table only", "the Cartesian product always", 0);
    addQuestion(topicID, sql, MEDIUM, "A LEFT JOIN returns:",
                "only the matching rows", "all rows of the left table, with matches from the right (NULL if none)", "all rows of the right table only", "rows with no match in either table", 1);
    addQuestion(topicID, sql, MEDIUM, "Which operator tests for a missing value?",
                "= NULL", "== NULL", "EQUALS NULL", "IS NULL", 3);
    addQuestion(topicID, sql, MEDIUM, "What does LIKE 'A%' match?",
                "Values that end with A", "Values that start with A", "Values that contain exactly one A", "The text 'A%' only", 1);
    addQuestion(topicID, sql, MEDIUM, "Which aggregate function returns the largest value of a column?",
                "MAX()", "TOP()", "BIG()", "LAST()", 0);
    addQuestion(topicID, sql, MEDIUM, "Which command removes a table and its structure completely?",
                "DELETE FROM", "TRUNCATE ROW", "DROP TABLE", "REMOVE TABLE", 2);
    addQuestion(topicID, sql, MEDIUM, "Which constraint uniquely identifies each row of a table?",
                "FOREIGN KEY", "CHECK", "PRIMARY KEY", "DEFAULT", 2);
    // ---- Hard
    addQuestion(topicID, sql, HARD, "Table students(id, name, marks) holds (1, Ann, 80), (2, Bob, 60), (3, Cid, 80), (4, Dee, NULL). What does SELECT COUNT(*) FROM students; return?",
                "3", "5", "1", "4", 3);
    addQuestion(topicID, sql, HARD, "Using the same students table (marks 80, 60, 80, NULL), what does SELECT COUNT(marks) FROM students; return?",
                "4", "2", "3", "1", 2);
    addQuestion(topicID, sql, HARD, "Using the same students table, what does SELECT AVG(marks) FROM students; return?",
                "55.00", "73.33", "73.00", "220.00", 1);
    addQuestion(topicID, sql, HARD, "Using the same students table, what does SELECT COUNT(DISTINCT marks) FROM students; return?",
                "3", "2", "4", "1", 1);
    addQuestion(topicID, sql, HARD, "Using the same students table, which names does SELECT name FROM students WHERE marks > 70 ORDER BY name DESC; return?",
                "Ann, Cid", "Cid, Ann, Dee", "Ann, Bob, Cid", "Cid, Ann", 3);
    addQuestion(topicID, sql, HARD, "Using the same students table, which names does SELECT name FROM students WHERE marks <> 80; return?",
                "Bob, Dee", "Dee", "Ann, Cid", "Bob", 3);
    addQuestion(topicID, sql, HARD, "Using the same students table, what does SELECT marks, COUNT(*) FROM students GROUP BY marks HAVING COUNT(*) > 1; return?",
                "Two rows: 80 and 60", "One row: 60 and 1", "No rows", "One row: 80 and 2", 3);
    addQuestion(topicID, sql, HARD, "Table A has 3 rows and table B has 4 rows. How many rows does A CROSS JOIN B return?",
                "7", "12", "3", "4", 1);

    // ---------------------------------------------------------------- Normalization
    // ---- Easy
    addQuestion(topicID, normalization, EASY, "What is normalization?",
                "Encrypting a database", "Organising tables to reduce redundancy", "Backing up a database", "Running queries in parallel", 1);
    addQuestion(topicID, normalization, EASY, "Which problems does normalization mainly try to prevent?",
                "Power failures", "Data redundancy and update anomalies", "A slow network", "Weak passwords", 1);
    addQuestion(topicID, normalization, EASY, "A table is in First Normal Form (1NF) if:",
                "it has no primary key", "it has at most two columns", "every column holds atomic (single) values", "every column is a foreign key", 2);
    addQuestion(topicID, normalization, EASY, "A primary key must be:",
                "repeated in every row", "always text", "optional", "unique and not NULL", 3);
    addQuestion(topicID, normalization, EASY, "A foreign key:",
                "always equals the primary key of its own table", "can never be NULL", "refers to the primary key of another table", "stores passwords", 2);
    addQuestion(topicID, normalization, EASY, "Which anomaly occurs when changing one fact means updating many rows?",
                "Select anomaly", "Join anomaly", "Index anomaly", "Update anomaly", 3);
    addQuestion(topicID, normalization, EASY, "What is a candidate key?",
                "Any column that contains text", "A column that is always NULL", "A copy of the table", "A minimal set of attributes that uniquely identifies a row", 3);
    addQuestion(topicID, normalization, EASY, "Which normal form comes immediately after 1NF?",
                "3NF", "BCNF", "4NF", "2NF", 3);
    // ---- Medium
    addQuestion(topicID, normalization, MEDIUM, "A table is in 2NF if it is in 1NF and:",
                "has no primary key", "has no partial dependency on part of a composite key", "has only one row", "has no foreign keys", 1);
    addQuestion(topicID, normalization, MEDIUM, "A table is in 3NF if it is in 2NF and has no:",
                "composite keys", "transitive dependency of a non-key attribute on the key", "NULL values", "duplicate tables", 1);
    addQuestion(topicID, normalization, MEDIUM, "Which dependency says that rows that agree on X must also agree on Y?",
                "Join dependency", "Foreign key dependency", "Cyclic dependency", "Functional dependency X -> Y", 3);
    addQuestion(topicID, normalization, MEDIUM, "Orders(OrderID, CustomerID, CustomerName) has OrderID -> CustomerID and CustomerID -> CustomerName. Which normal form does it violate?",
                "3NF (transitive dependency)", "1NF", "2NF (partial dependency)", "None", 0);
    addQuestion(topicID, normalization, MEDIUM, "Storing the phone numbers '123, 456' in one column violates:",
                "2NF", "1NF", "3NF", "BCNF", 1);
    addQuestion(topicID, normalization, MEDIUM, "What is denormalization?",
                "Deleting all keys", "Encrypting tables", "Splitting a table into rows", "Deliberately adding redundancy to make reads faster", 3);
    addQuestion(topicID, normalization, MEDIUM, "Which statement is true for BCNF?",
                "Every attribute is a key", "For every functional dependency X -> Y, X is a superkey", "No foreign keys are allowed", "Tables must have exactly two columns", 1);
    addQuestion(topicID, normalization, MEDIUM, "An insertion anomaly occurs when:",
                "a fact cannot be recorded without recording unrelated data", "a row is inserted twice automatically", "an index becomes full", "the database is offline", 0);
    // ---- Hard
    addQuestion(topicID, normalization, HARD, "R(A, B, C) has the functional dependencies A -> B and B -> C, and A is the key. What is the highest normal form of R?",
                "1NF", "3NF", "BCNF", "2NF", 3);
    addQuestion(topicID, normalization, HARD, "R(A, B, C, D) has the functional dependencies AB -> C and B -> D, and AB is the key. What is the highest normal form of R?",
                "2NF", "3NF", "BCNF", "1NF", 3);
    addQuestion(topicID, normalization, HARD, "R(A, B, C, D) has the dependencies A -> B and B -> C. What is the attribute closure of {A}?",
                "{A, B}", "{A}", "{A, B, C}", "{A, B, C, D}", 2);
    addQuestion(topicID, normalization, HARD, "For the same R(A, B, C, D) with A -> B and B -> C, which set is a candidate key?",
                "{A, D}", "{A}", "{A, B}", "{B, C}", 0);
    addQuestion(topicID, normalization, HARD, "Which statement is true?",
                "Every relation in 3NF is also in BCNF", "BCNF allows partial dependencies", "3NF allows non-atomic values", "Every relation in BCNF is also in 3NF", 3);
    addQuestion(topicID, normalization, HARD, "A decomposition is lossless if:",
                "every part has fewer rows", "every part has one column", "joining the parts gives back exactly the original table", "no keys exist", 2);
    addQuestion(topicID, normalization, HARD, "R(A, B, C) has the key {A, C} and the dependency A -> B. Which decomposition removes the partial dependency and is lossless?",
                "R1(A, B) and R2(B, C)", "R1(A, C) and R2(B, C)", "R1(A, B) and R2(A, C)", "R1(A, B, C) only", 2);
    addQuestion(topicID, normalization, HARD, "A table with columns (A, B) holds the rows (1, x) and (1, y). Does the dependency A -> B hold?",
                "No: the same A has different B values", "Yes: A is 1 in both rows", "Yes: B is a letter", "Only if B is the key", 0);

    // ---------------------------------------------------------------- Transactions
    // ---- Easy
    addQuestion(topicID, transactions, EASY, "What is a transaction?",
                "A single SELECT only", "A backup file", "A group of operations treated as one unit of work", "A network packet", 2);
    addQuestion(topicID, transactions, EASY, "What does ACID stand for?",
                "Atomicity, Consistency, Isolation, Durability", "Accuracy, Control, Integrity, Data", "Atomicity, Concurrency, Isolation, Deadlock", "Access, Commit, Index, Durability", 0);
    addQuestion(topicID, transactions, EASY, "Which command makes the changes of a transaction permanent?",
                "ROLLBACK", "SAVEPOINT", "COMMIT", "BEGIN", 2);
    addQuestion(topicID, transactions, EASY, "Which command undoes the changes of a transaction?",
                "COMMIT", "GRANT", "ROLLBACK", "SELECT", 2);
    addQuestion(topicID, transactions, EASY, "Atomicity means:",
                "all operations of the transaction happen, or none of them do", "transactions always run one at a time", "data is stored on disk", "users must log in", 0);
    addQuestion(topicID, transactions, EASY, "Durability means:",
                "queries always finish fast", "tables never grow", "rows are never deleted", "committed changes survive a crash", 3);
    addQuestion(topicID, transactions, EASY, "Isolation means that concurrent transactions:",
                "always run on separate servers", "do not see each other's uncommitted changes", "use the same lock", "never commit", 1);
    addQuestion(topicID, transactions, EASY, "Consistency means a transaction takes the database from:",
                "one valid state to another valid state", "an empty state to a full state", "a backup to the live copy", "one server to another", 0);
    // ---- Medium
    addQuestion(topicID, transactions, MEDIUM, "A transfer deducts 100 from account A, then fails before adding 100 to account B. Which property makes sure A is restored?",
                "Isolation", "Durability", "Indexing", "Atomicity", 3);
    addQuestion(topicID, transactions, MEDIUM, "What is a dirty read?",
                "Reading data written by a transaction that has not committed", "Reading a corrupted disk block", "Reading the same data twice", "Reading an empty table", 0);
    addQuestion(topicID, transactions, MEDIUM, "Which lock mode lets other transactions read an item but not write it?",
                "Shared (read) lock", "Exclusive lock", "No lock", "Deadlock", 0);
    addQuestion(topicID, transactions, MEDIUM, "A deadlock between transactions is usually resolved by:",
                "adding more RAM", "committing all transactions", "aborting one transaction (the victim)", "deleting the table", 2);
    addQuestion(topicID, transactions, MEDIUM, "Two-phase locking (2PL) means a transaction:",
                "locks each row twice", "acquires all its locks before it releases any", "uses two databases", "runs two copies of itself", 1);
    addQuestion(topicID, transactions, MEDIUM, "What does a write-ahead log record before the changes reach the data files?",
                "The change, so it can be redone or undone after a crash", "The user's password", "The query plan only", "A copy of the operating system", 0);
    addQuestion(topicID, transactions, MEDIUM, "Which isolation level allows dirty reads?",
                "Read Uncommitted", "Serializable", "Repeatable Read", "Read Committed", 0);
    addQuestion(topicID, transactions, MEDIUM, "A SAVEPOINT lets you:",
                "copy a table", "grant permissions", "roll back only part of a transaction", "rename a column", 2);
    // ---- Hard
    addQuestion(topicID, transactions, HARD, "A non-repeatable read happens when:",
                "a transaction reads uncommitted data", "a transaction reads the same row twice and gets different committed values", "a transaction sees new rows that match its query", "two transactions deadlock", 1);
    addQuestion(topicID, transactions, HARD, "A phantom read happens when:",
                "a row changes its value between two reads", "uncommitted data is read", "re-running a query returns extra rows inserted by another committed transaction", "a lock is never released", 2);
    addQuestion(topicID, transactions, HARD, "Which isolation level prevents dirty reads, non-repeatable reads and phantom reads?",
                "Read Committed", "Repeatable Read", "Serializable", "Read Uncommitted", 2);
    addQuestion(topicID, transactions, HARD, "T1 reads X, T2 then writes X, and T1 then writes X based on the value it read earlier. Which problem is this?",
                "Lost update", "Dirty read", "Phantom read", "Deadlock", 0);
    addQuestion(topicID, transactions, HARD, "Which problem can still occur under two-phase locking?",
                "Lost update", "Dirty read", "Deadlock", "A non-serializable schedule", 2);
    addQuestion(topicID, transactions, HARD, "Two operations conflict if they are on the same item, belong to different transactions, and at least one of them is:",
                "a read", "a commit", "a write", "a lock release", 2);
    addQuestion(topicID, transactions, HARD, "Which schedule is serial?",
                "T1 and T2 operations are interleaved", "T1 completes fully, then T2 runs fully", "T2 starts before T1 commits", "Both run at the same time on two CPUs", 1);
    addQuestion(topicID, transactions, HARD, "A wait-for graph contains the cycle T1 -> T2 -> T1. What does it show?",
                "A deadlock", "A serial schedule", "A committed transaction", "A phantom read", 0);
}

// Stage 1: loads every topic. Question IDs are assigned in this order (0, 1, 2, ...).
void loadSampleData() {
    loadDataStructures();
    loadAlgorithms();
    loadOperatingSystems();
    loadDatabases();
}
