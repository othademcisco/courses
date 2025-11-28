# Lecture 6: Greedy vs Dynamic Programming - Interval Scheduling

**Date:** 23/09/2025  
**References:** [B1, Ch. 4.1, 6.1]

---

## 📚 Overview

This lecture contrasts greedy and dynamic programming approaches through interval scheduling problems. We examine when greedy algorithms work and when dynamic programming is necessary.

---

## 🎯 Learning Objectives

- Understand greedy algorithm paradigm
- Learn dynamic programming fundamentals
- Solve unweighted interval scheduling (greedy)
- Solve weighted interval scheduling (dynamic programming)
- Identify when to use each approach

---

## 1. Interval Scheduling (Unweighted)

### 1.1 Problem Statement

**Input:** Set of $n$ requests/intervals, each with start time $s_i$ and finish time $f_i$

**Goal:** Select maximum number of non-overlapping intervals

**Example:** Conference room scheduling, task scheduling

### 1.2 Greedy Strategy

**Key insight:** Greedily select the interval that finishes earliest!

**Algorithm:**
```python
def interval_scheduling(intervals):
    """
    Select maximum number of non-overlapping intervals
    
    Args:
        intervals: List of (start, finish) tuples
    
    Returns:
        List of selected intervals
    """
    # Sort by finish time
    sorted_intervals = sorted(intervals, key=lambda x: x[1])
    
    selected = []
    last_finish = float('-inf')
    
    for start, finish in sorted_intervals:
        if start >= last_finish:
            selected.append((start, finish))
            last_finish = finish
    
    return selected
```

### 1.3 Why Earliest Finish Time Works

**Theorem:** Greedy algorithm (earliest finish time) gives optimal solution.

**Proof (Exchange argument):**
- Let $G = \{g_1, g_2, \ldots, g_k\}$ be greedy solution
- Let $O = \{o_1, o_2, \ldots, o_m\}$ be any optimal solution
- Both sorted by finish time

**Claim:** $f(g_i) \leq f(o_i)$ for all $i$

**By induction:**
- Base: $g_1$ finishes earliest (by algorithm)
- Induction: If $f(g_i) \leq f(o_i)$, then $g_{i+1}$ can start after $g_i$ ends
  - Since $o_{i+1}$ starts after $o_i$ ends and $f(g_i) \leq f(o_i)$
  - Therefore $g_{i+1}$ is available and finishes no later than $o_{i+1}$

**Conclusion:** $k = m$ (greedy selects as many as optimal)

### 1.4 Time Complexity

- Sorting: $O(n \log n)$
- Selection: $O(n)$
- **Total: $O(n \log n)$**

---

## 2. Weighted Interval Scheduling

### 2.1 Problem Statement

**Input:** $n$ intervals, each with start $s_i$, finish $f_i$, and weight $w_i$

**Goal:** Select non-overlapping subset with maximum total weight

**Why greedy fails:** Selecting earliest finish might skip high-weight intervals

### 2.2 Dynamic Programming Approach

**Key idea:** Define subproblems and build solution bottom-up

**Define:**
- $p(j)$ = largest index $i < j$ such that interval $i$ is compatible with $j$
- $OPT(j)$ = maximum weight using intervals $\{1, 2, \ldots, j\}$

**Recurrence:**
$$OPT(j) = \max \begin{cases} w_j + OPT(p(j)) & \text{(include interval } j\text{)} \\ OPT(j-1) & \text{(exclude interval } j\text{)} \end{cases}$$

### 2.3 Algorithm

```python
def weighted_interval_scheduling(intervals):
    """
    Select non-overlapping intervals with maximum total weight
    
    Args:
        intervals: List of (start, finish, weight) tuples
    
    Returns:
        Maximum weight and selected intervals
    """
    # Sort by finish time
    intervals = sorted(intervals, key=lambda x: x[1])
    n = len(intervals)
    
    # Compute p(j) for each interval j
    def compute_p():
        p = [0] * n
        for j in range(n):
            # Find latest interval i that doesn't overlap with j
            for i in range(j - 1, -1, -1):
                if intervals[i][1] <= intervals[j][0]:
                    p[j] = i + 1  # +1 because we use 1-indexing in DP
                    break
        return p
    
    p = compute_p()
    
    # DP table
    dp = [0] * (n + 1)
    
    # Fill DP table
    for j in range(1, n + 1):
        include = intervals[j-1][2] + dp[p[j-1]]
        exclude = dp[j-1]
        dp[j] = max(include, exclude)
    
    # Reconstruct solution
    def find_solution(j, selected):
        if j == 0:
            return selected
        if intervals[j-1][2] + dp[p[j-1]] >= dp[j-1]:
            return find_solution(p[j-1], [intervals[j-1]] + selected)
        else:
            return find_solution(j-1, selected)
    
    selected = find_solution(n, [])
    return dp[n], selected
```

### 2.4 Example

**Intervals:**
```
1: [0, 3, weight=5]
2: [1, 4, weight=6]
3: [3, 5, weight=5]
4: [4, 6, weight=4]
```

**Sorted by finish time:** Same order

**Compute p(j):**
- $p(1) = 0$ (no compatible)
- $p(2) = 0$ (interval 1 overlaps)
- $p(3) = 1$ (interval 1 compatible)
- $p(4) = 2$ (interval 2 compatible)

**DP table:**
```
j=0: OPT(0) = 0
j=1: OPT(1) = max(5 + 0, 0) = 5
j=2: OPT(2) = max(6 + 0, 5) = 6
j=3: OPT(3) = max(5 + 5, 6) = 10
j=4: OPT(4) = max(4 + 6, 10) = 10
```

**Optimal solution:** Intervals 1 and 3, total weight = 10

### 2.5 Time Complexity

- Sorting: $O(n \log n)$
- Computing $p(j)$: $O(n^2)$ naive, $O(n \log n)$ with binary search
- DP: $O(n)$
- **Total: $O(n \log n)$ with optimization, $O(n^2)$ naive**

---

## 3. Greedy vs Dynamic Programming

### 3.1 When to Use Greedy

**Greedy works when:**
1. **Greedy choice property:** Local optimal choices lead to global optimum
2. **Optimal substructure:** Optimal solution contains optimal solutions to subproblems
3. Can prove correctness (exchange argument, induction)

**Examples:**
- Interval scheduling (unweighted)
- Minimum spanning tree (Kruskal, Prim)
- Huffman coding
- Dijkstra's algorithm

### 3.2 When to Use Dynamic Programming

**DP needed when:**
1. **Overlapping subproblems:** Same subproblems solved multiple times
2. **Optimal substructure:** Present
3. Greedy doesn't work (need to consider multiple choices)

**Examples:**
- Interval scheduling (weighted)
- Longest common subsequence
- Knapsack problem
- Shortest paths with negative weights (Bellman-Ford)

### 3.3 Comparison Table

| Aspect | Greedy | Dynamic Programming |
|--------|--------|---------------------|
| Approach | Make locally optimal choice | Consider all choices, build up |
| Efficiency | Usually faster | Can be slower |
| Correctness | Needs proof | Follows from recurrence |
| Memory | Often $O(1)$ or $O(n)$ | $O(n)$ to $O(n^2)$ typically |
| Examples | MST, Huffman, Dijkstra | LCS, Knapsack, Weighted Interval |

---

## 4. Dynamic Programming Principles

### 4.1 Steps to Design DP Algorithm

1. **Characterize optimal solution structure**
2. **Define recurrence relation**
3. **Compute value bottom-up** (or top-down with memoization)
4. **Reconstruct solution** from computed values

### 4.2 Example: Fibonacci Numbers

**Naive recursion:** $T(n) = T(n-1) + T(n-2) = O(2^n)$

**DP approach:** $O(n)$

```python
def fibonacci_dp(n):
    if n <= 1:
        return n
    
    dp = [0] * (n + 1)
    dp[0], dp[1] = 0, 1
    
    for i in range(2, n + 1):
        dp[i] = dp[i-1] + dp[i-2]
    
    return dp[n]
```

---

## Knowledge Checkpoints

### ✅ Checkpoint 1

**Q:** Why does greedy work for unweighted interval scheduling?

**A:** Earliest finish time leaves maximum room for future intervals.

### ✅ Checkpoint 2

**Q:** Why doesn't greedy work for weighted intervals?

**A:** Selecting earliest finish might skip a high-weight interval that starts earlier.

### ✅ Checkpoint 3

**Q:** What are the two key properties needed for DP?

**A:** Optimal substructure and overlapping subproblems.

---

## Key Takeaways

1. 🎯 **Greedy algorithms** make locally optimal choices
2. 💡 **Exchange argument** proves greedy correctness
3. 🔄 **Dynamic programming** considers all choices systematically
4. 📊 **Weighted interval scheduling** requires DP: $O(n \log n)$
5. ⚡ **Unweighted interval scheduling** solved by greedy: $O(n \log n)$

---

## References

- **[B1] Kleinberg & Tardos, Ch. 4.1** - Interval scheduling
- **[B1] Kleinberg & Tardos, Ch. 6.1** - Weighted intervals
- **[B3] CLRS, Ch. 15** - Dynamic programming

---

**Next Lecture:** Greedy Algorithms - MST and Kruskal's Algorithm
