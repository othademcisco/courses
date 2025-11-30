# DSP Lab Programs - Complete Index

## 📚 Data Structures and Algorithms Lab Manual

This comprehensive lab manual contains detailed preparation material for all 11 lab programs with complete C implementations, explanations, examples, and practice problems.

---

## 📑 Lab Programs Index

### Lab 1: Amount in Words (Cheque Format)
**File:** [lab01_amount_in_words.md](./lab01_amount_in_words.md)

**Topics Covered:**
- String manipulation in C
- Number to text conversion algorithms
- Modular programming
- Recursive and iterative approaches

**Key Learning:** Convert numerical amounts to words like in a cheque (e.g., 5247.50 → "Five Thousand Two Hundred Forty Seven Rupees and Fifty Paise Only")

---

### Lab 2: Palindrome Checker Using Stacks
**File:** [lab02_palindrome_stacks.md](./lab02_palindrome_stacks.md)

**Topics Covered:**
- Stack data structure (LIFO)
- String palindrome checking
- Three different stack variations
- Recursion vs iteration

**Key Learning:** Verify if strings are palindromes using stacks (e.g., "MADAM" → Palindrome ✓)

---

### Lab 3: Set Operations Using Bit Vectors & Linked Lists
**File:** [lab03_set_operations.md](./lab03_set_operations.md)

**Topics Covered:**
- Bit manipulation techniques
- Set theory operations (Union, Intersection, Difference)
- Ordered linked lists
- Space-time tradeoff analysis

**Key Learning:** Implement sets using both bit vectors (O(1) operations) and linked lists, compare efficiency

---

### Lab 4: Towers of Hanoi
**File:** [lab04_towers_of_hanoi.md](./lab04_towers_of_hanoi.md)

**Topics Covered:**
- Recursive problem solving
- Divide and conquer strategy
- Exponential time complexity
- Recursion tree visualization

**Key Learning:** Solve classic puzzle with 3 rods and n disks (minimum moves = 2^n - 1)

---

### Lab 5: Binary Search Trees - All Operations
**File:** [lab05_binary_search_trees.md](./lab05_binary_search_trees.md)

**Topics Covered:**
- BST properties and operations
- Insert, Delete, Search (O(log n) average)
- Tree traversals (Inorder, Preorder, Postorder)
- BST validation and statistics

**Key Learning:** Master binary search trees with all fundamental operations and traversals

---

### Lab 6: Josephus Problem Using Circular Linked List
**File:** [lab06_josephus_problem.md](./lab06_josephus_problem.md)

**Topics Covered:**
- Circular linked list implementation
- Mathematical problem solving
- Simulation algorithms
- Recursive vs formula approaches

**Key Learning:** Find survivor position in Josephus problem (n people, eliminate every kth)

---

### Lab 7: BST Level Order Traversal & Full Binary Tree Check
**File:** [lab07_bst_level_order_full_tree.md](./lab07_bst_level_order_full_tree.md)

**Topics Covered:**
- Breadth-First Search (BFS)
- Queue-based tree traversal
- Tree property verification
- Full, Complete, and Perfect binary trees

**Key Learning:** Implement level-order traversal and check various binary tree properties

---

### Lab 8: Floyd-Warshall Algorithm (All-Pairs Shortest Path)
**File:** [lab08_floyd_warshall.md](./lab08_floyd_warshall.md)

**Topics Covered:**
- Dynamic programming on graphs
- All-pairs shortest path (O(V³))
- Path reconstruction
- Negative cycle detection

**Key Learning:** Find shortest paths between all pairs of vertices in weighted graphs

---

### Lab 9: Infix to Postfix Conversion
**File:** [lab09_infix_to_postfix.md](./lab09_infix_to_postfix.md)

**Topics Covered:**
- Stack-based expression parsing
- Operator precedence and associativity
- Unary operators handling
- Exponentiation (right associative)

**Key Learning:** Convert infix expressions to postfix using stacks (e.g., "A+B*C" → "ABC*+")

---

### Lab 10: Graph BFS, DFS & Cycle Detection
**File:** [lab10_graph_bfs_dfs_cycles.md](./lab10_graph_bfs_dfs_cycles.md)

**Topics Covered:**
- Graph representations (Matrix & List)
- BFS and DFS traversals
- Cycle detection (Directed & Undirected)
- Graph algorithms

**Key Learning:** Master graph traversals and detect cycles in various graph types

---

### Lab 11: Permutations and Combinations Generator
**File:** [lab11_permutations_combinations.md](./lab11_permutations_combinations.md)

**Topics Covered:**
- Backtracking algorithms
- Combinatorial mathematics
- P(n,r) and C(n,r) generation
- Power set and subsets

**Key Learning:** Generate all permutations and combinations using recursive backtracking

---

## 📊 Quick Reference Table

| Lab | Topic | Algorithm Type | Time Complexity | Space |
|-----|-------|----------------|-----------------|-------|
| 1   | Amount to Words | String Processing | O(log n) | O(1) |
| 2   | Palindrome | Stack | O(n) | O(n) |
| 3   | Set Operations | Bit/List | O(1)/O(n) | O(u)/O(n) |
| 4   | Towers of Hanoi | Recursion | O(2^n) | O(n) |
| 5   | BST Operations | Tree | O(log n) avg | O(h) |
| 6   | Josephus | Circular List | O(n*k) | O(n) |
| 7   | Level Order | BFS | O(n) | O(w) |
| 8   | Floyd-Warshall | Dynamic Programming | O(V³) | O(V²) |
| 9   | Infix→Postfix | Stack | O(n) | O(n) |
| 10  | Graph Traversal | BFS/DFS | O(V+E) | O(V) |
| 11  | Combinations | Backtracking | O(n!) | O(r) |

---

## 🎯 Study Tips

### For Each Lab:

1. **Understand the Problem** - Read real-life applications
2. **Study the Algorithm** - Follow mermaid diagrams and flowcharts
3. **Trace Manually** - Use provided step-by-step examples
4. **Code & Test** - Implement with all test cases
5. **Analyze Complexity** - Understand time and space tradeoffs
6. **Practice Problems** - Solve variations and extensions

### Preparation Strategy:

- **Week 1-2:** Labs 1-4 (Basics, Stacks, Recursion)
- **Week 3-4:** Labs 5-7 (Trees, Advanced Data Structures)
- **Week 5-6:** Labs 8-11 (Graphs, Advanced Algorithms)

### Common Patterns:

- **Recursion:** Labs 4, 5, 11
- **Stack:** Labs 2, 9
- **Queue:** Labs 7, 10
- **Dynamic Programming:** Labs 8
- **Backtracking:** Labs 11

---

## 🔧 Compilation and Execution

### Standard Compilation:
```bash
gcc lab01_amount_in_words.c -o lab01
./lab01
```

### With Debugging:
```bash
gcc -g -Wall lab01_amount_in_words.c -o lab01
./lab01
```

### With Optimization:
```bash
gcc -O2 lab01_amount_in_words.c -o lab01
./lab01
```

---

## 📖 Common C Features Used

### Data Structures:
- Arrays, Strings, Structures
- Pointers and Dynamic Memory
- Linked Lists (Single, Circular)
- Stacks, Queues
- Trees, Graphs

### Algorithms:
- Recursion and Iteration
- Searching and Sorting
- Tree Traversals
- Graph Algorithms
- Backtracking
- Dynamic Programming

### C Concepts:
- `malloc()`, `free()` for dynamic allocation
- `typedef struct` for custom types
- Function pointers
- Bitwise operations
- String manipulation

---

## ✅ Lab Exam Preparation Checklist

### Must Know for Each Lab:

- [ ] Algorithm flow and logic
- [ ] Time and space complexity
- [ ] Key data structure operations
- [ ] Edge cases and error handling
- [ ] At least 2-3 variations

### Code Quality:

- [ ] Proper indentation and formatting
- [ ] Meaningful variable names
- [ ] Comprehensive comments
- [ ] Error checking
- [ ] Test cases coverage

### Conceptual Understanding:

- [ ] When to use this algorithm
- [ ] Comparison with alternatives
- [ ] Real-world applications
- [ ] Optimization possibilities

---

## 🏆 Additional Resources

### Books:
- "Data Structures Using C" by Reema Thareja
- "Introduction to Algorithms" by CLRS
- "The C Programming Language" by K&R

### Online:
- GeeksforGeeks - Data Structures
- Visualgo.net - Algorithm Visualizations
- LeetCode - Practice Problems

### Tools:
- GDB - GNU Debugger
- Valgrind - Memory Leak Detection
- Online C Compiler - For quick testing

---

## 📝 Notes

- All programs include detailed comments
- Each lab has multiple test cases
- Complexity analysis provided for all algorithms
- Mermaid diagrams for visualization
- Practice problems for each topic
- Real-life examples from student and employee perspectives

---

## 🎓 Learning Outcomes

After completing all 11 labs, you will:

1. ✅ Master fundamental data structures (Arrays, Lists, Stacks, Queues, Trees, Graphs)
2. ✅ Implement classic algorithms (Sorting, Searching, Traversal, Shortest Path)
3. ✅ Understand algorithm analysis (Time/Space complexity)
4. ✅ Apply problem-solving techniques (Recursion, Backtracking, DP)
5. ✅ Write efficient, well-documented C code
6. ✅ Debug and test programs thoroughly
7. ✅ Solve real-world computational problems

---

## 📧 Feedback

If you find any errors or have suggestions for improvement, please let the instructor know!

---

**Happy Learning and Coding! 🚀**

*"Data structures are not about memorizing code - they're about understanding when and why to use each one!"*

---

**Last Updated:** November 30, 2025
**Version:** 1.0
**Course:** Data Structures Programming (DSP)
