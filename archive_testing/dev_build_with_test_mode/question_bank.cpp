// question_bank.cpp -- sample topic, subtopics and 72 MCQs.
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

// Creates the sample data: 1 topic, 3 subtopics, 72 questions (8 per level per subtopic).
// addQuestion(topic, subtopic, level, text, optionA, optionB, optionC, optionD, correctIndex)
// correctIndex: 0 = A, 1 = B, 2 = C, 3 = D.
void loadSampleData() {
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
