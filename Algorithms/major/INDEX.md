# Algorithms Major Exam - Complete Study Guide & Index

**Course:** Algorithms  
**Exam Type:** Major Exam  
**Academic Year:** 2025  
**Total Lectures:** 18

---

## 📋 Table of Contents

1. [Quick Reference](#quick-reference)
2. [Lecture-by-Lecture Coverage](#lecture-by-lecture-coverage)
3. [Topic-wise Index](#topic-wise-index)
4. [Algorithm Complexity Cheat Sheet](#algorithm-complexity-cheat-sheet)
5. [Key Theorems & Proofs](#key-theorems--proofs)
6. [Problem-Solving Strategies](#problem-solving-strategies)
7. [Reference Books](#reference-books)
8. [Study Plan](#study-plan)

---

## 📚 Quick Reference

### Core Topics Coverage

| Topic Area | Lectures | Key Concepts | Importance |
|------------|----------|--------------|------------|
| **Randomization & Probability** | 1, 2, 3, 16 | Expected value, QuickSort, Min-Cut | ⭐⭐⭐ |
| **Sorting Algorithms** | 2, 3, 4 | QuickSort, Counting/Radix/Bucket Sort | ⭐⭐⭐ |
| **Graph Algorithms** | 5, 13, 14, 15, 16 | BFS, Dijkstra, Network Flow, Matching | ⭐⭐⭐⭐ |
| **Greedy Algorithms** | 6, 7, 8, 9 | Interval Scheduling, MST, Huffman | ⭐⭐⭐⭐ |
| **Dynamic Programming** | 6, 12 | Weighted Intervals, LIS | ⭐⭐⭐⭐ |
| **Computational Geometry** | 4, 9, 12 | Convex Hull, Line Segments | ⭐⭐⭐ |
| **NP-Completeness** | 11, 15, 17 | Reductions, TSP, 3D-Matching | ⭐⭐⭐⭐ |
| **Data Structures** | 5, 8, 10, 18 | Heaps, Union-Find, AVL Trees, Hashing | ⭐⭐⭐ |
| **Divide & Conquer** | 12, 17, 18 | Counting Inversions, Closest Pair | ⭐⭐⭐ |

---

## 📖 Lecture-by-Lecture Coverage

### ✅ **Lecture 1** (29/08/2025): Probability and Randomization
**File:** [`01_probability_and_randomization.md`](./01_probability_and_randomization.md)

**Topics:**
- Basic probability concepts
- Contention resolution problem
- Expected value and linearity of expectation
- Randomized algorithms fundamentals

**Key Algorithms:**
- Randomized contention resolution: Expected $O(1)$ rounds

**References:** [B1, Ch. 13.1]

---

### ✅ **Lecture 2** (02/09/2025): Median Finding & QuickSort
**File:** [`02_median_quicksort_selection.md`](./02_median_quicksort_selection.md)

**Topics:**
- Selection problem
- Selection Sort: $\Theta(n^2)$
- Partitioning technique
- QuickSort algorithm
- Randomized QuickSort
- Indicator random variables

**Key Algorithms:**
- Selection Sort: $\Theta(n^2)$
- QuickSort: Expected $O(n \log n)$
- QuickSelect: Expected $O(n)$

**References:** [B1, Ch. 13.3]

---

### ✅ **Lecture 3** (09/09/2025): Sorting Analysis & Lower Bounds
**File:** [`03_sorting_analysis_lower_bounds.md`](./03_sorting_analysis_lower_bounds.md)

**Topics:**
- Expected running time analysis of randomized QuickSort
- Decision tree model
- $\Omega(n \log n)$ lower bound for comparison sorting
- Counting Sort: $O(n + k)$
- Median of Medians algorithm: $O(n)$ worst-case

**Key Theorems:**
- Randomized QuickSort: $E[T(n)] = O(n \log n)$
- Comparison-based sorting lower bound: $\Omega(n \log n)$

**References:** [B1, Ch. 13.5], [B3, Ch. 8.1, 8.2, 9.3]

---

### ✅ **Lecture 4** (12/09/2025): Radix Sort, Bucket Sort & Convex Hull
**File:** [`04_radix_bucket_convexhull.md`](./04_radix_bucket_convexhull.md)

**Topics:**
- Radix Sort: $\Theta(d(n+k))$
- Bucket Sort: Expected $\Theta(n)$
- Graham's Scan for convex hull
- Cross product for orientation testing

**Key Algorithms:**
- Radix Sort (LSD): $O(d(n+k))$
- Bucket Sort: Expected $O(n)$
- Graham's Scan: $O(n \log n)$

**References:** [B3, Ch. 8], [B4, Ch. 1]

---

### ✅ **Lecture 5** (16/09/2025): Graph Algorithms - BFS & Dijkstra
**File:** [`05_graph_bfs_dijkstra.md`](./05_graph_bfs_dijkstra.md)

**Topics:**
- Graph representations
- Breadth-First Search (BFS)
- Shortest paths in unweighted graphs
- Dijkstra's algorithm
- Priority queues and binary heaps

**Key Algorithms:**
- BFS: $O(V + E)$
- Dijkstra (binary heap): $O(E \log V)$
- Dijkstra (Fibonacci heap): $O(V \log V + E)$

**References:** [B2, Ch. 4]

---

### ✅ **Lecture 6** (23/09/2025): Greedy vs Dynamic Programming
**File:** [`06_greedy_vs_dynamic.md`](./06_greedy_vs_dynamic.md)

**Topics:**
- Greedy algorithm paradigm
- Interval scheduling (unweighted): Greedy $O(n \log n)$
- Weighted interval scheduling: DP $O(n \log n)$
- When to use greedy vs DP

**Key Algorithms:**
- Unweighted interval scheduling: $O(n \log n)$
- Weighted interval scheduling (DP): $O(n \log n)$

**References:** [B1, Ch. 4.1, 6.1]

---

### ✅ **Lecture 7-8** (26/09/2025, 30/09/2025): MST & Union-Find
**File:** [`07_08_mst_union_find.md`](./07_08_mst_union_find.md)

**Topics:**
- Minimum Spanning Tree problem
- Kruskal's algorithm
- Union-Find data structure
- Union by rank and path compression
- Prim's algorithm

**Key Algorithms:**
- Kruskal: $O(E \log V)$
- Union-Find: $O(\alpha(n))$ amortized
- Prim (binary heap): $O(E \log V)$

**References:** [B1, Ch. 4.5, 4.6], [B2, Ch. 5.1]

---

### **Lecture 9** (14/10/2025): Line Segments & Huffman Coding
**Topics:**
- Sweep line algorithm for line segment intersections
- Huffman coding for data compression
- Greedy prefix-free codes

**Key Algorithms:**
- Sweep line: $O((n+k) \log n)$ where $k$ = intersections
- Huffman coding: $O(n \log n)$

**References:** [B4, Ch. 2.1], [B3, Ch. 16.3]

---

### **Lecture 10** (17/10/2025): Binary Search Trees & AVL Trees
**Topics:**
- Binary Search Tree operations
- AVL tree rotations
- Balanced tree properties
- Self-balancing mechanisms

**Key Algorithms:**
- BST operations: $O(h)$ where $h$ = height
- AVL operations: $O(\log n)$ guaranteed

**References:** [B3, Ch. 12, 13]

---

### ✅ **Lecture 11** (21/10/2025): NP-Completeness Introduction
**File:** [`11_15_np_completeness.md`](./11_15_np_completeness.md)

**Topics:**
- Complexity classes P and NP
- Polynomial-time reductions
- NP-complete problems
- Cook-Levin theorem

**Key Concepts:**
- $P \subseteq NP$ (P vs NP question)
- Reductions transfer hardness
- 3-SAT, Independent Set, Vertex Cover

**References:** [B1, Ch. 8]

---

### **Lecture 12** (22/10/2025): Sweep Line & Longest Increasing Subsequence
**Topics:**
- Line segment intersection implementation
- Longest Increasing Subsequence (LIS)
- Dynamic programming for LIS: $O(n^2)$
- Optimized LIS: $O(n \log n)$

**Key Algorithms:**
- LIS (DP): $O(n^2)$
- LIS (binary search): $O(n \log n)$

**References:** [B4, Ch. 2.1], [B1, Ch. 6.2]

---

### **Lecture 13** (04/11/2025): Network Flow
**Topics:**
- Maximum flow problem
- Ford-Fulkerson method
- Augmenting paths
- Residual graph

**Key Algorithms:**
- Ford-Fulkerson: $O(E \cdot f_{max})$
- Edmonds-Karp: $O(VE^2)$

**References:** [B1, Ch. 7.1]

---

### **Lecture 14** (07/11/2025): Bipartite Matching
**Topics:**
- Bipartite graphs
- Maximum matching via max flow
- Hall's Marriage Theorem
- Perfect matching conditions

**Key Algorithms:**
- Bipartite matching: $O(VE)$

**References:** [B1, Ch. 7.5]

---

### ✅ **Lecture 15** (07/11/2025): Max Flow & Min Cut, TSP NP-hardness
**File:** [`11_15_np_completeness.md`](./11_15_np_completeness.md)

**Topics:**
- Max-flow min-cut theorem
- NP-hardness of TSP
- Reduction from Hamiltonian Cycle

**Key Theorems:**
- Max-flow equals min-cut
- TSP is NP-complete

**References:** [B1, Ch. 7.2, 8]

---

### **Lecture 16** (11/11/2025): Perfect Matching & Randomized Min-Cut
**Topics:**
- Perfect matching in bipartite graphs
- Hall's theorem (necessary and sufficient)
- Karger's randomized min-cut algorithm
- Contraction algorithm

**Key Algorithms:**
- Randomized min-cut: $O(n^2)$ with high success probability

**References:** [B1, Ch. 7.5, 13.2]

---

### **Lecture 17** (12/11/2025): Advanced Topics
**Topics:**
- 3-Dimensional Matching (NP-hard)
- Stabbing line segments with lines
- Counting inversions: $O(n \log n)$
- Integer multiplication (Karatsuba): $O(n^{1.585})$

**Key Algorithms:**
- Counting inversions (divide & conquer): $O(n \log n)$
- Karatsuba multiplication: $O(n^{\log_2 3})$

**References:** [B1, Ch. 8, 5.3, 5.5], [P1]

---

### **Lecture 18** (14/11/2025): Closest Pair & Hashing
**Topics:**
- Closest pair of points (divide & conquer)
- Hashing techniques
- Universal hashing
- Hash functions

**Key Algorithms:**
- Closest pair: $O(n \log n)$
- Hashing operations: Expected $O(1)$

**References:** [B1, Ch. 5.4, 13.6, 13.7]

---

## 🗂️ Topic-wise Index

### Sorting Algorithms

| Algorithm | Time Complexity | Space | Stable | Use Case |
|-----------|----------------|-------|--------|----------|
| Selection Sort | $\Theta(n^2)$ | $O(1)$ | No | Educational |
| QuickSort (Randomized) | Expected $O(n \log n)$ | $O(\log n)$ | No | General purpose |
| MergeSort | $O(n \log n)$ | $O(n)$ | Yes | Stable sorting |
| Counting Sort | $O(n + k)$ | $O(n + k)$ | Yes | Small integer range |
| Radix Sort | $O(d(n + k))$ | $O(n + k)$ | Yes | Fixed-length keys |
| Bucket Sort | Expected $O(n)$ | $O(n)$ | Yes | Uniform distribution |

**Lower bound:** $\Omega(n \log n)$ for comparison-based sorting

---

### Graph Algorithms

| Algorithm | Problem | Time Complexity | Notes |
|-----------|---------|----------------|-------|
| BFS | Shortest paths (unweighted) | $O(V + E)$ | Level-by-level |
| Dijkstra | SSSP (non-negative) | $O(E \log V)$ | Greedy, needs heap |
| Kruskal | MST | $O(E \log V)$ | Sort edges, Union-Find |
| Prim | MST | $O(E \log V)$ | Grow tree, priority queue |
| Ford-Fulkerson | Max flow | $O(E \cdot f_{max})$ | Augmenting paths |
| Edmonds-Karp | Max flow | $O(VE^2)$ | BFS for augmenting paths |

---

### Dynamic Programming Problems

| Problem | Recurrence | Time | Space |
|---------|-----------|------|-------|
| Weighted Interval Scheduling | $OPT(j) = \max(w_j + OPT(p(j)), OPT(j-1))$ | $O(n \log n)$ | $O(n)$ |
| Longest Increasing Subsequence | $L(i) = 1 + \max\{L(j) : j < i, a_j < a_i\}$ | $O(n^2)$ or $O(n \log n)$ | $O(n)$ |
| Knapsack (0/1) | $K(i,w) = \max(K(i-1,w), v_i + K(i-1, w-w_i))$ | $O(nW)$ | $O(nW)$ |

---

### Data Structures

| Structure | Operations | Time Complexity | Use Case |
|-----------|-----------|----------------|----------|
| Binary Heap | Insert, Extract-Min | $O(\log n)$ | Priority queue |
| Union-Find | Find, Union | $O(\alpha(n))$ amortized | Disjoint sets |
| AVL Tree | Search, Insert, Delete | $O(\log n)$ | Balanced BST |
| Hash Table | Insert, Search, Delete | Expected $O(1)$ | Fast lookup |

---

### Computational Geometry

| Algorithm | Problem | Time Complexity |
|-----------|---------|----------------|
| Graham's Scan | Convex hull | $O(n \log n)$ |
| Sweep Line | Line segment intersections | $O((n+k) \log n)$ |
| Closest Pair | Divide & conquer | $O(n \log n)$ |

---

## 📐 Algorithm Complexity Cheat Sheet

### Time Complexity Hierarchy
$$O(1) < O(\log n) < O(\sqrt{n}) < O(n) < O(n \log n) < O(n^2) < O(n^3) < O(2^n) < O(n!)$$

### Common Recurrences

| Recurrence | Solution | Example |
|------------|----------|---------|
| $T(n) = T(n/2) + O(1)$ | $O(\log n)$ | Binary search |
| $T(n) = T(n/2) + O(n)$ | $O(n)$ | Randomized median |
| $T(n) = 2T(n/2) + O(n)$ | $O(n \log n)$ | MergeSort, QuickSort |
| $T(n) = 2T(n/2) + O(1)$ | $O(n)$ | Tree traversal |
| $T(n) = T(n-1) + O(n)$ | $O(n^2)$ | Selection Sort |

### Master Theorem

For $T(n) = aT(n/b) + f(n)$:

1. If $f(n) = O(n^{\log_b a - \epsilon})$ for $\epsilon > 0$, then $T(n) = \Theta(n^{\log_b a})$
2. If $f(n) = \Theta(n^{\log_b a})$, then $T(n) = \Theta(n^{\log_b a} \log n)$
3. If $f(n) = \Omega(n^{\log_b a + \epsilon})$ and regularity condition, then $T(n) = \Theta(f(n))$

---

## 🎓 Key Theorems & Proofs

### 1. Randomized QuickSort Expected Time

**Theorem:** Expected running time of randomized QuickSort is $O(n \log n)$.

**Proof technique:** Indicator random variables, count expected comparisons

**Key insight:** Probability elements $z_i$ and $z_j$ compared is $\frac{2}{j-i+1}$

---

### 2. Comparison-Based Sorting Lower Bound

**Theorem:** Any comparison-based sorting algorithm requires $\Omega(n \log n)$ comparisons in worst case.

**Proof:** Decision tree has $\geq n!$ leaves, height $\geq \log(n!) = \Theta(n \log n)$

---

### 3. Greedy Algorithm Correctness (Interval Scheduling)

**Theorem:** Earliest finish time greedy algorithm gives optimal solution.

**Proof technique:** Exchange argument, prove $f(g_i) \leq f(o_i)$ for all $i$

---

### 4. MST Cut Property

**Theorem:** For any cut $(S, V-S)$, minimum weight edge crossing cut is in some MST.

**Proof:** Exchange argument - if not in MST, can swap to reduce weight (contradiction)

---

### 5. Max-Flow Min-Cut Theorem

**Theorem:** Maximum flow value equals minimum cut capacity.

**Proof:** Show max flow $\leq$ min cut, and construct cut from final residual graph

---

### 6. NP-Completeness of TSP

**Theorem:** TSP (decision version) is NP-complete.

**Proof:** Reduction from Hamiltonian Cycle

---

## 🧩 Problem-Solving Strategies

### When to Use Each Paradigm

#### Greedy Algorithm
**Use when:**
- Local optimal choice leads to global optimum
- Can prove greedy choice property
- Examples: MST, Huffman, Dijkstra

**Proof techniques:**
- Exchange argument
- Cut property
- Staying ahead

#### Dynamic Programming
**Use when:**
- Optimal substructure present
- Overlapping subproblems
- Need to consider multiple choices
- Examples: Weighted intervals, LIS, Knapsack

**Steps:**
1. Characterize optimal solution
2. Define recurrence
3. Compute bottom-up
4. Reconstruct solution

#### Divide & Conquer
**Use when:**
- Problem can be split into independent subproblems
- Combine solutions efficiently
- Examples: MergeSort, Closest Pair, FFT

**Analysis:** Master Theorem

#### Network Flow
**Use when:**
- Matching, assignment, or flow problems
- Can model as source-sink flow
- Examples: Bipartite matching, min-cut

---

## 📚 Reference Books

### Primary Textbooks

1. **[B1] Algorithm Design** - Kleinberg & Tardos
   - Best for: Greedy, DP, Network Flow, NP-completeness
   - Chapters: 4, 5, 6, 7, 8, 13

2. **[B2] Algorithms** - Dasgupta, Papadimitriou, Vazirani
   - Best for: Graph algorithms, divide & conquer
   - Chapters: 4, 5

3. **[B3] Introduction to Algorithms (CLRS)** - Cormen et al.
   - Best for: Comprehensive coverage, detailed proofs
   - Chapters: 7, 8, 9, 12, 13, 15, 22-26, 34

4. **[B4] Computational Geometry** - de Berg et al.
   - Best for: Geometric algorithms
   - Chapters: 1, 2

### Papers

- **[P1]** Approximation algorithms for hitting objects with straight lines - Hassin & Megiddo

---

## 📅 Study Plan (Recommended)

### Week 1: Foundations
- **Day 1-2:** Probability, randomization, expected value (Lecture 1)
- **Day 3-4:** Sorting algorithms: QuickSort, analysis (Lectures 2-3)
- **Day 5-6:** Linear-time sorts, Convex Hull (Lecture 4)
- **Day 7:** Review and practice problems

### Week 2: Graphs & Greedy
- **Day 1-2:** BFS, Dijkstra, heaps (Lecture 5)
- **Day 3:** Greedy vs DP, interval scheduling (Lecture 6)
- **Day 4-5:** MST algorithms, Union-Find (Lectures 7-8)
- **Day 6:** Huffman, line segments (Lecture 9)
- **Day 7:** Review and practice problems

### Week 3: Advanced Topics
- **Day 1:** Trees: BST, AVL (Lecture 10)
- **Day 2-3:** NP-completeness, reductions (Lectures 11, 15)
- **Day 4:** LIS, sweep line (Lecture 12)
- **Day 5-6:** Network flow, bipartite matching (Lectures 13-14, 16)
- **Day 7:** Review

### Week 4: Final Review
- **Day 1-2:** Advanced topics (Lectures 17-18)
- **Day 3-4:** Practice comprehensive problems
- **Day 5:** Focus on weak areas
- **Day 6:** Mock exam
- **Day 7:** Final review, key theorems

---

## ✅ Pre-Exam Checklist

### Must Know Cold

- [ ] QuickSort expected time proof
- [ ] Comparison sorting lower bound proof
- [ ] BFS and Dijkstra implementations
- [ ] Greedy interval scheduling correctness
- [ ] Weighted interval scheduling DP
- [ ] Kruskal's algorithm + Union-Find
- [ ] Prim's algorithm
- [ ] Graham's Scan for convex hull
- [ ] NP-completeness definitions
- [ ] TSP NP-hardness proof
- [ ] Max-flow min-cut theorem

### Can Explain

- [ ] Why randomization helps in algorithms
- [ ] When greedy works vs when DP needed
- [ ] Different graph representations
- [ ] Priority queue implementations
- [ ] Path compression in Union-Find
- [ ] Decision tree model for sorting
- [ ] Polynomial-time reductions
- [ ] Network flow applications

### Practice Problems Done

- [ ] At least 3 sorting algorithm traces
- [ ] At least 5 graph algorithm problems
- [ ] At least 3 DP problems
- [ ] At least 2 greedy algorithm proofs
- [ ] At least 2 NP-completeness reductions
- [ ] At least 1 geometric algorithm problem

---

## 🎯 Exam Tips

1. **Time Management**
   - Read all questions first
   - Do easier questions first
   - Allocate time proportionally

2. **Algorithm Analysis**
   - Always state assumptions
   - Show work for recurrences
   - Use Master Theorem when applicable

3. **Proofs**
   - Be rigorous but concise
   - Use proof techniques learned (induction, exchange, contradiction)
   - Draw diagrams when helpful

4. **Pseudocode**
   - Clear variable names
   - Proper indentation
   - Add comments for clarity

5. **NP-Completeness**
   - Remember reduction direction
   - Show both transformation and correctness
   - Verify polynomial time

---

## 📞 Quick Help

**Stuck on:**
- **Sorting?** → See Lectures 2, 3, 4
- **Graphs?** → See Lectures 5, 13, 14, 15
- **Greedy?** → See Lectures 6, 7, 8
- **DP?** → See Lectures 6, 12
- **NP-complete?** → See Lectures 11, 15, 17
- **Geometry?** → See Lectures 4, 9, 12

---

## 🌟 Good Luck!

**Remember:**
- Understand concepts, don't just memorize
- Practice is key to mastery
- Draw pictures and examples
- Verify your answers
- Stay calm and confident

**You've got this!** 🚀

---

**Last Updated:** November 24, 2025  
**Total Material:** 18 Lectures, 400+ pages of comprehensive coverage  
**Status:** Ready for Major Exam
