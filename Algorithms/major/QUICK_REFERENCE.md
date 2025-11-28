# Quick Reference: Formulas & Key Facts

**Algorithms Major Exam - One-Page Cheat Sheet**

---

## 📊 Time Complexity Quick Reference

### Sorting Algorithms
```
Selection Sort:        Θ(n²)      - all cases
QuickSort (Random):    O(n log n) - expected
MergeSort:            O(n log n) - worst case
Counting Sort:        O(n + k)   - when k = O(n)
Radix Sort:           O(d(n+k))  - d digits
Bucket Sort:          O(n)       - expected, uniform dist
```

### Graph Algorithms
```
BFS:                  O(V + E)
DFS:                  O(V + E)
Dijkstra (heap):      O(E log V)
Dijkstra (array):     O(V²)
Kruskal:              O(E log V)
Prim (heap):          O(E log V)
Ford-Fulkerson:       O(E · fₘₐₓ)
Edmonds-Karp:         O(VE²)
```

### Other Key Algorithms
```
QuickSelect:          O(n)       - expected
Median of Medians:    O(n)       - worst case
Graham's Scan:        O(n log n)
Union-Find:           O(α(n))    - amortized
Huffman Coding:       O(n log n)
LIS (DP):            O(n²)
LIS (optimized):     O(n log n)
Closest Pair:        O(n log n)
```

---

## 📐 Key Mathematical Formulas

### Probability & Expected Value
```
E[X] = Σ xᵢ · P(X = xᵢ)
E[X + Y] = E[X] + E[Y]  (linearity - even if dependent!)
E[aX] = a·E[X]

For indicator variable Iₐ:
E[Iₐ] = P(A)

Geometric distribution (success prob p):
E[trials until success] = 1/p
```

### Summations
```
Σᵢ₌₁ⁿ i = n(n+1)/2 = Θ(n²)
Σᵢ₌₁ⁿ i² = n(n+1)(2n+1)/6 = Θ(n³)
Σᵢ₌₁ⁿ 2ⁱ = 2ⁿ⁺¹ - 1 = Θ(2ⁿ)

Harmonic series:
Hₙ = Σᵢ₌₁ⁿ 1/i = Θ(log n)
```

### Logarithms
```
log(ab) = log a + log b
log(aᵇ) = b log a
log(a/b) = log a - log b
logᵦ a = (log a)/(log b)
log n! = Θ(n log n)  (Stirling)
```

### Master Theorem
For T(n) = aT(n/b) + f(n):

1. If f(n) = O(n^(log_b a - ε)) → T(n) = Θ(n^(log_b a))
2. If f(n) = Θ(n^(log_b a)) → T(n) = Θ(n^(log_b a) log n)
3. If f(n) = Ω(n^(log_b a + ε)) + regularity → T(n) = Θ(f(n))

---

## 🎯 Algorithm Design Paradigms

### Greedy
```
✓ Use when: Local optimal → Global optimal
✓ Prove: Exchange argument, staying ahead
✓ Examples: Interval scheduling, MST, Huffman, Dijkstra
```

### Dynamic Programming
```
✓ Use when: Optimal substructure + Overlapping subproblems
✓ Steps: 1) Characterize 2) Recurrence 3) Compute 4) Reconstruct
✓ Examples: Weighted intervals, LIS, Knapsack
```

### Divide & Conquer
```
✓ Use when: Independent subproblems, efficient combine
✓ Analyze: Master Theorem
✓ Examples: MergeSort, QuickSort, Closest Pair
```

### Network Flow
```
✓ Use when: Matching, assignment, flow problems
✓ Model: Source, sink, capacities
✓ Examples: Bipartite matching, min-cut
```

---

## 🔑 Key Theorems

### Sorting Lower Bound
```
Any comparison-based sorting: Ω(n log n) comparisons
Proof: Decision tree has ≥ n! leaves, height ≥ log(n!) = Θ(n log n)
```

### QuickSort Expected Time
```
E[comparisons] = Σᵢ Σⱼ>ᵢ P(zᵢ, zⱼ compared)
              = Σᵢ Σⱼ>ᵢ 2/(j-i+1)
              = O(n log n)
```

### MST Cut Property
```
For any cut (S, V-S), minimum weight edge crossing cut is in some MST
```

### Max-Flow Min-Cut
```
max |f| = min c(S, V-S)
(Maximum flow value equals minimum cut capacity)
```

### Hall's Marriage Theorem
```
Bipartite graph G = (X ∪ Y, E) has perfect matching iff:
|N(S)| ≥ |S| for all S ⊆ X
```

---

## 📝 NP-Completeness

### Complexity Classes
```
P: Solvable in polynomial time
NP: Verifiable in polynomial time
NP-Complete: Hardest problems in NP

P ⊆ NP
P = NP? → Open problem!
```

### Proving NP-Completeness
```
To prove L is NP-complete:
1. Show L ∈ NP (poly-time verifier)
2. Choose known NP-complete problem L'
3. Show L' ≤ₚ L (poly-time reduction)
```

### Classic NP-Complete Problems
```
- SAT (Cook-Levin: first NP-complete)
- 3-SAT
- Independent Set
- Vertex Cover
- Hamiltonian Cycle
- TSP (decision version)
- 3D-Matching
- Subset Sum
- Graph Coloring
```

### Reduction Direction
```
Known Hard ≤ₚ New Problem

If A ≤ₚ B:
- If B ∈ P, then A ∈ P
- If A ∉ P, then B ∉ P (contrapositive)
```

---

## 🛠️ Data Structures

### Binary Heap
```
Operations:    Insert, Extract-Min: O(log n)
               Build-Heap: O(n)
Array index:   Parent: ⌊(i-1)/2⌋
               Left: 2i+1, Right: 2i+2
```

### Union-Find
```
With union-by-rank + path compression:
Find, Union: O(α(n)) amortized
α(n) ≤ 4 for all practical n (inverse Ackermann)
```

### AVL Tree
```
All operations: O(log n) guaranteed
Height: ≤ 1.44 log n
Balance factor: |height(left) - height(right)| ≤ 1
```

### Hash Table
```
Expected time: O(1) per operation
Load factor: α = n/m
Universal hashing: P(collision) ≤ 1/m
```

---

## 🎨 Geometric Algorithms

### Cross Product (Orientation)
```
CCW(p₁, p₂, p₃) = (x₂-x₁)(y₃-y₁) - (y₂-y₁)(x₃-x₁)

> 0: Counter-clockwise (left turn)
= 0: Collinear
< 0: Clockwise (right turn)
```

### Graham's Scan
```
1. Find lowest point p₀
2. Sort by polar angle from p₀
3. Maintain stack, pop on right turns
Time: O(n log n)
```

---

## 💡 Quick Problem-Solving Tips

### When you see...
```
"Maximum/Minimum selection" → Greedy or DP
"Shortest path" → BFS (unweighted) or Dijkstra
"All pairs" → Floyd-Warshall or Johnson's
"Matching" → Network flow
"Prove NP-hard" → Reduction from known NP-complete
"Expected time" → Use linearity of expectation
"Geometric" → Cross product, sweep line
"Divide problem" → Divide & conquer
```

### Common Mistakes to Avoid
```
✗ Forgetting to sort first (greedy algorithms)
✗ Wrong reduction direction (NP-completeness)
✗ Not considering all cases in DP recurrence
✗ Confusing expected vs worst case
✗ Off-by-one errors in loops
✗ Forgetting base cases in recursion
```

---

## 🎯 Exam Strategy

### Time Allocation
```
1. Read all questions: 5 min
2. Easy questions first: 40%
3. Medium questions: 40%
4. Hard questions: 15%
5. Review: 5%
```

### Show Your Work
```
✓ State assumptions clearly
✓ Draw diagrams for graphs/trees
✓ Show intermediate steps in calculations
✓ Write clear pseudocode with comments
✓ Explain your reasoning
```

### Key Phrases to Use
```
"By linearity of expectation..."
"Using the Master Theorem..."
"We prove by induction on n..."
"Consider the exchange argument..."
"The recurrence relation is..."
"By the cut property of MST..."
```

---

## 📌 Last-Minute Reminders

```
✓ QuickSort expected: O(n log n) - use indicators
✓ Comparison sorting lower bound: Ω(n log n)
✓ Dijkstra needs non-negative weights
✓ Union-Find: O(α(n)) with both optimizations
✓ Greedy: Prove correctness!
✓ DP: Define recurrence carefully
✓ NP-complete: Reduction FROM known problem TO new
✓ Max-flow = Min-cut
✓ BFS finds shortest paths in unweighted graphs
✓ Graham's Scan: Sort by angle, pop on right turns
```

---

**GOOD LUCK! 🚀**
