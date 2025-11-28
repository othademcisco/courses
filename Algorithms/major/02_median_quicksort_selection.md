# Lecture 2: Median Finding, Selection Sort, and QuickSort

**Date:** 02/09/2025  
**Reference:** [B1, Ch. 13.3]

---

## 📚 Overview

This lecture covers selection algorithms (finding the k-th smallest element), selection sort, and the foundational QuickSort algorithm with its randomized variant. We explore the powerful partitioning technique and analyze expected running times using probability theory.

---

## 🎯 Learning Objectives

- Understand the selection problem and its applications
- Master the partitioning technique
- Analyze Selection Sort
- Understand QuickSort algorithm and its randomized version
- Apply expectation of random variables to algorithm analysis

---

## 1. The Selection Problem

### 1.1 Problem Statement

**Input:** An array $A$ of $n$ elements and an integer $k$ where $1 \leq k \leq n$  
**Output:** The $k$-th smallest element in $A$

**Special Cases:**
- $k = 1$: Find minimum
- $k = n$: Find maximum  
- $k = \lceil n/2 \rceil$: Find median

### 1.2 Applications

- Statistics: Finding percentiles, quartiles
- Data analysis: Outlier detection
- Resource allocation: Fair division
- Network routing: Median latency selection

---

## 2. Selection Sort

### 2.1 Algorithm Description

Selection sort repeatedly finds the minimum element from the unsorted portion and places it at the beginning.

### 2.2 Algorithm Steps

```text
SelectionSort(A[1...n]):
    for i = 1 to n-1:
        min_index = i
        for j = i+1 to n:
            if A[j] < A[min_index]:
                min_index = j
        swap A[i] with A[min_index]
```

### 2.3 Algorithm Flowchart

```mermaid
flowchart TD
    A[Start: Array A of size n] --> B[i = 1]
    B --> C{i < n?}
    C -->|No| D[Done: Array sorted]
    C -->|Yes| E[min_index = i]
    E --> F[j = i + 1]
    F --> G{j <= n?}
    G -->|No| H[Swap A i and A min_index]
    G -->|Yes| I{A j < A min_index?}
    I -->|Yes| J[min_index = j]
    I -->|No| K[j = j + 1]
    J --> K
    K --> G
    H --> L[i = i + 1]
    L --> C
```

### 2.4 Example Trace

**Input:** `[64, 25, 12, 22, 11]`

| Pass | Array State | Min Found | Swap |
|------|-------------|-----------|------|
| 0 | `[64, 25, 12, 22, 11]` | 11 | 64 ↔ 11 |
| 1 | `[11, 25, 12, 22, 64]` | 12 | 25 ↔ 12 |
| 2 | `[11, 12, 25, 22, 64]` | 22 | 25 ↔ 22 |
| 3 | `[11, 12, 22, 25, 64]` | 25 | No swap |
| 4 | `[11, 12, 22, 25, 64]` | - | Done |

### 2.5 Time Complexity Analysis

**Outer loop:** $n-1$ iterations  
**Inner loop (pass $i$):** $n-i$ comparisons

Total comparisons:
$$\sum_{i=1}^{n-1} (n-i) = \sum_{j=1}^{n-1} j = \frac{(n-1)n}{2} = \frac{n^2 - n}{2}$$

**Time Complexity:** $\Theta(n^2)$ (best, average, worst case)  
**Space Complexity:** $\Theta(1)$ (in-place)

### 2.6 Characteristics

✅ **Advantages:**
- Simple to understand and implement
- In-place sorting (minimal memory)
- Performs well on small arrays

❌ **Disadvantages:**
- $O(n^2)$ time complexity
- Not adaptive (doesn't benefit from partially sorted data)
- Not stable (equal elements may change relative order)

---

## 3. The Partitioning Technique

### 3.1 Concept

Partitioning is the key operation in QuickSort. Given a **pivot** element, rearrange the array so that:
- All elements ≤ pivot are to the left
- All elements > pivot are to the right

### 3.2 Partition Algorithm

```python
def partition(A, left, right):
    """
    Partition array A[left...right] around pivot A[right]
    
    Returns: Final position of pivot
    """
    pivot = A[right]
    i = left - 1  # Index of smaller element
    
    for j in range(left, right):
        if A[j] <= pivot:
            i += 1
            A[i], A[j] = A[j], A[i]  # Swap
    
    A[i + 1], A[right] = A[right], A[i + 1]  # Place pivot
    return i + 1
```

### 3.3 Partition Example

**Input:** `[10, 80, 30, 90, 40, 50, 70]`, pivot = 70

| Step | Array State | i | j | Action |
|------|-------------|---|---|--------|
| 0 | `[10, 80, 30, 90, 40, 50, 70]` | -1 | 0 | 10 ≤ 70, i++, swap |
| 1 | `[10, 80, 30, 90, 40, 50, 70]` | 0 | 1 | 80 > 70, skip |
| 2 | `[10, 80, 30, 90, 40, 50, 70]` | 0 | 2 | 30 ≤ 70, i++, swap |
| 3 | `[10, 30, 80, 90, 40, 50, 70]` | 1 | 3 | 90 > 70, skip |
| 4 | `[10, 30, 80, 90, 40, 50, 70]` | 1 | 4 | 40 ≤ 70, i++, swap |
| 5 | `[10, 30, 40, 90, 80, 50, 70]` | 2 | 5 | 50 ≤ 70, i++, swap |
| Final | `[10, 30, 40, 50, 80, 90, 70]` → `[10, 30, 40, 50, 70, 90, 80]` | 3 | - | Place pivot at i+1 |

**Result:** Pivot 70 at index 4, elements ≤70 on left, elements >70 on right

### 3.4 Partition Visualization

```
Before: [10, 80, 30, 90, 40, 50, 70]
                              pivot

After:  [10, 30, 40, 50, 70, 90, 80]
         ≤ pivot      |  pivot  > pivot
```

### 3.5 Partition Properties

- **Time:** $O(n)$ - single pass through array
- **Space:** $O(1)$ - in-place
- **Invariant:** After partitioning around index $p$:
  - $A[i] \leq A[p]$ for all $i < p$
  - $A[i] > A[p]$ for all $i > p$

---

## 4. QuickSort Algorithm

### 4.1 Algorithm Description

QuickSort uses divide-and-conquer with partitioning:

1. **Divide:** Partition array around a pivot
2. **Conquer:** Recursively sort sub-arrays
3. **Combine:** No work needed (in-place sorting)

### 4.2 QuickSort Pseudocode

```python
def quicksort(A, left, right):
    """
    Sort array A[left...right] using QuickSort
    """
    if left < right:
        # Partition and get pivot position
        pivot_index = partition(A, left, right)
        
        # Recursively sort left and right sub-arrays
        quicksort(A, left, pivot_index - 1)
        quicksort(A, pivot_index + 1, right)
```

### 4.3 QuickSort Flowchart

```mermaid
flowchart TD
    A[QuickSort A, left, right] --> B{left < right?}
    B -->|No| C[Return: base case]
    B -->|Yes| D[pivot_index = partition A, left, right]
    D --> E[QuickSort A, left, pivot_index - 1]
    E --> F[QuickSort A, pivot_index + 1, right]
    F --> G[Return]
```

### 4.4 QuickSort Example

**Input:** `[38, 27, 43, 3, 9, 82, 10]`

```
Level 0: [38, 27, 43, 3, 9, 82, 10]  pivot=10
         Partition → [3, 9, 10, 38, 27, 43, 82]
                           ↓
         [3, 9]  |  10  |  [38, 27, 43, 82]

Level 1: [3, 9] pivot=9              [38, 27, 43, 82] pivot=82
         [3] | 9                      [38, 27, 43] | 82

Level 2:                             [38, 27, 43] pivot=43
                                     [27, 38] | 43

Level 3:                             [27, 38] pivot=38
                                     [27] | 38

Final: [3, 9, 10, 27, 38, 43, 82]
```

---

## 5. Time Complexity Analysis of QuickSort

### 5.1 Best Case: $O(n \log n)$

Occurs when partition always divides array in half.

**Recurrence:**
$$T(n) = 2T(n/2) + \Theta(n)$$

By Master Theorem: $T(n) = \Theta(n \log n)$

### 5.2 Worst Case: $O(n^2)$

Occurs when pivot is always smallest or largest element.

**Recurrence:**
$$T(n) = T(n-1) + \Theta(n)$$

$$T(n) = \sum_{i=1}^{n} i = \Theta(n^2)$$

**Example worst case:** Already sorted array with last element as pivot

### 5.3 Recursion Tree Analysis

**Best Case (balanced):**
```
                    n                     → n work
                 /     \
              n/2       n/2               → n work
             /  \       /  \
           n/4  n/4   n/4  n/4            → n work
           ...
         Height = log n
         Total = n log n
```

**Worst Case (unbalanced):**
```
                    n                     → n
                   /
                 n-1                      → n-1
                 /
               n-2                        → n-2
               ...
         Height = n
         Total = n²
```

### 5.4 Average Case Analysis (Preview)

Will be covered in detail in Lecture 3.

**Result:** $E[T(n)] = \Theta(n \log n)$

---

## 6. Randomized QuickSort

### 6.1 Motivation

Deterministic QuickSort has $O(n^2)$ worst case. Can we avoid this?

**Idea:** Choose pivot randomly!

### 6.2 Randomized Partition

```python
import random

def randomized_partition(A, left, right):
    """
    Randomly choose pivot and partition
    """
    # Choose random pivot index
    random_index = random.randint(left, right)
    
    # Swap random pivot with last element
    A[random_index], A[right] = A[right], A[random_index]
    
    # Standard partition
    return partition(A, left, right)
```

### 6.3 Randomized QuickSort

```python
def randomized_quicksort(A, left, right):
    """
    QuickSort with random pivot selection
    """
    if left < right:
        pivot_index = randomized_partition(A, left, right)
        randomized_quicksort(A, left, pivot_index - 1)
        randomized_quicksort(A, pivot_index + 1, right)
```

### 6.4 Why Randomization Helps

✅ **No consistent worst case input**
- Adversary can't design bad input
- Performance independent of input order

✅ **Expected $O(n \log n)$ on ANY input**
- Worst case still $O(n^2)$ but highly unlikely
- Probability of worst case: $< \frac{1}{n!}$

### 6.5 Comparison: Deterministic vs Randomized

| Aspect | Deterministic | Randomized |
|--------|---------------|------------|
| Best Case | $O(n \log n)$ | $O(n \log n)$ |
| Worst Case | $O(n^2)$ | $O(n^2)$ |
| Average Case | $O(n \log n)$ | - |
| **Expected Case** | - | **$O(n \log n)$** |
| Depends on | Input distribution | Random choices |
| Predictable? | Yes (vulnerable) | No (robust) |

---

## 7. Expected Value of Random Variables

### 7.1 Definition

For discrete random variable $X$:
$$E[X] = \sum_{i} x_i \cdot P(X = x_i)$$

### 7.2 Linearity of Expectation

**Most important property:**
$$E[X + Y] = E[X] + E[Y]$$

✅ Holds even if $X$ and $Y$ are **dependent**!

**Example:**
```
Let X = outcome of first die roll
Let Y = outcome of second die roll
E[X + Y] = E[X] + E[Y] = 3.5 + 3.5 = 7
```

### 7.3 Indicator Random Variables

**Definition:** $I_A = 1$ if event $A$ occurs, 0 otherwise

**Key property:** $E[I_A] = P(A)$

**Proof:**
$$E[I_A] = 1 \cdot P(I_A = 1) + 0 \cdot P(I_A = 0) = P(A)$$

This technique is crucial for analyzing randomized algorithms!

### 7.4 Example: Expected Comparisons

**Problem:** If we compare each pair of elements exactly once, how many comparisons?

**Solution using indicators:**
- Let $X_{ij} = 1$ if elements $i$ and $j$ are compared, 0 otherwise
- Total comparisons: $X = \sum_{i<j} X_{ij}$
- By linearity: $E[X] = \sum_{i<j} E[X_{ij}] = \sum_{i<j} P(i, j \text{ compared})$

---

## 8. Memory Map: QuickSort Structure

```
┌─────────────────────────────────────────────┐
│              QUICKSORT                      │
├─────────────────────────────────────────────┤
│                                             │
│  ┌──────────────────────────────────────┐  │
│  │     PARTITION (Key Operation)        │  │
│  │  - Choose pivot                      │  │
│  │  - Rearrange: ≤pivot | pivot | >pivot│  │
│  │  - Time: O(n)                        │  │
│  │  - Space: O(1)                       │  │
│  └──────────────────────────────────────┘  │
│               ↓                             │
│  ┌──────────────────────────────────────┐  │
│  │     DIVIDE & CONQUER                 │  │
│  │  - Recursively sort left             │  │
│  │  - Recursively sort right            │  │
│  │  - No combine step needed            │  │
│  └──────────────────────────────────────┘  │
│               ↓                             │
│  ┌──────────────────────────────────────┐  │
│  │     RANDOMIZATION                    │  │
│  │  - Random pivot selection            │  │
│  │  - Expected O(n log n)               │  │
│  │  - Robust against adversary          │  │
│  └──────────────────────────────────────┘  │
└─────────────────────────────────────────────┘
```

---

## 9. Knowledge Checkpoints

### ✅ Checkpoint 1: Selection Sort

**Q:** What is the number of comparisons in Selection Sort for an array of size $n$?

**A:** $\frac{n(n-1)}{2} = \Theta(n^2)$ comparisons, regardless of input.

### ✅ Checkpoint 2: Partitioning

**Q:** After partitioning `[3, 7, 2, 9, 5]` with pivot 5, what could be a valid result?

**A:** `[3, 2, 5, 9, 7]` or `[2, 3, 5, 7, 9]` (elements ≤5 on left, >5 on right)

### ✅ Checkpoint 3: QuickSort Worst Case

**Q:** What input pattern causes worst case for QuickSort with last element as pivot?

**A:** Sorted or reverse-sorted array (pivot is always min/max).

### ✅ Checkpoint 4: Expected Value

**Q:** Two dice are rolled. What is $E[\text{sum}]$?

**A:** $E[\text{die}_1] + E[\text{die}_2] = 3.5 + 3.5 = 7$ (by linearity)

### ✅ Checkpoint 5: Randomized QuickSort

**Q:** Why does randomization help QuickSort?

**A:** It makes performance independent of input order; expected $O(n \log n)$ on ANY input.

---

## 10. Practice Problems

### Problem 1: Partition Trace

Given array `[12, 7, 14, 9, 10, 11]` with pivot = 10, trace the partition algorithm step by step.

### Problem 2: QuickSort Analysis

For QuickSort on `[1, 2, 3, 4, 5]` with last element as pivot:
- (a) Draw the recursion tree
- (b) Count total comparisons
- (c) Verify it's worst case

### Problem 3: Expected Value

A random variable $X$ represents the number of coin flips until first heads.
- (a) What is $P(X = k)$?
- (b) Calculate $E[X]$

### Problem 4: Randomized Analysis

If we choose pivot uniformly at random from $n$ elements:
- (a) What's probability pivot is in middle half?
- (b) Expected depth of recursion in this case?

---

## 11. Implementation: Complete Code

```python
import random

def selection_sort(A):
    """Selection Sort implementation"""
    n = len(A)
    for i in range(n - 1):
        min_idx = i
        for j in range(i + 1, n):
            if A[j] < A[min_idx]:
                min_idx = j
        A[i], A[min_idx] = A[min_idx], A[i]
    return A

def partition(A, left, right):
    """Partition around pivot A[right]"""
    pivot = A[right]
    i = left - 1
    
    for j in range(left, right):
        if A[j] <= pivot:
            i += 1
            A[i], A[j] = A[j], A[i]
    
    A[i + 1], A[right] = A[right], A[i + 1]
    return i + 1

def quicksort(A, left, right):
    """Deterministic QuickSort"""
    if left < right:
        pivot_idx = partition(A, left, right)
        quicksort(A, left, pivot_idx - 1)
        quicksort(A, pivot_idx + 1, right)

def randomized_partition(A, left, right):
    """Partition with random pivot"""
    random_idx = random.randint(left, right)
    A[random_idx], A[right] = A[right], A[random_idx]
    return partition(A, left, right)

def randomized_quicksort(A, left, right):
    """Randomized QuickSort"""
    if left < right:
        pivot_idx = randomized_partition(A, left, right)
        randomized_quicksort(A, left, pivot_idx - 1)
        randomized_quicksort(A, pivot_idx + 1, right)

# Example usage
if __name__ == "__main__":
    arr = [64, 25, 12, 22, 11]
    print(f"Original: {arr}")
    
    # Selection Sort
    arr1 = arr.copy()
    selection_sort(arr1)
    print(f"Selection Sort: {arr1}")
    
    # QuickSort
    arr2 = arr.copy()
    quicksort(arr2, 0, len(arr2) - 1)
    print(f"QuickSort: {arr2}")
    
    # Randomized QuickSort
    arr3 = arr.copy()
    randomized_quicksort(arr3, 0, len(arr3) - 1)
    print(f"Randomized QuickSort: {arr3}")
```

---

## 12. Complexity Comparison Table

| Algorithm | Best Case | Average Case | Worst Case | Space | Stable? | In-place? |
|-----------|-----------|--------------|------------|-------|---------|-----------|
| Selection Sort | $\Theta(n^2)$ | $\Theta(n^2)$ | $\Theta(n^2)$ | $O(1)$ | No | Yes |
| QuickSort | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ | No | Yes |
| Randomized QS | $O(n \log n)$ | - | $O(n^2)$ | $O(\log n)$ | No | Yes |
| **Expected (Rand QS)** | **$O(n \log n)$** | - | **$O(n \log n)$** | **$O(\log n)$** | No | Yes |

**Note:** Space complexity includes recursion stack.

---

## 13. Key Takeaways

1. 🎯 **Partitioning is the core operation** - $O(n)$ time, in-place
2. 📊 **QuickSort average case: $O(n \log n)$** but worst case $O(n^2)$
3. 🎲 **Randomization eliminates worst-case inputs** - expected $O(n \log n)$ always
4. ⚡ **Linearity of expectation** - powerful tool for analysis
5. 🔧 **Indicator random variables** - simplify probability calculations
6. 📈 **Selection sort** - simple but inefficient $\Theta(n^2)$

---

## 14. References for Further Exploration

### Primary References
- **[B1] Kleinberg & Tardos, Chapter 13.3** - Randomized QuickSort
- **[B3] CLRS, Chapter 7** - QuickSort detailed analysis
- **[B3] CLRS, Chapter 6** - Selection algorithms

### Additional Resources
- "Randomized Algorithms" by Motwani & Raghavan
- "Introduction to Algorithms" CLRS - Chapter on Order Statistics
- Knuth: "The Art of Computer Programming, Vol 3" - Sorting and Searching

### Video Lectures
- MIT OCW 6.006: QuickSort analysis
- Stanford CS161: Randomized algorithms

---

## 15. Connection to Future Topics

This lecture provides foundation for:
- **Lecture 3:** Detailed analysis of randomized median finding and QuickSort expected time
- **Lecture 3:** Deterministic linear-time median finding
- **Lecture 3:** Lower bounds for comparison-based sorting

Understanding partitioning and randomization is essential for advanced algorithm design.

---

**Next Lecture:** Analysis of Randomized Algorithms and Sorting Lower Bounds
