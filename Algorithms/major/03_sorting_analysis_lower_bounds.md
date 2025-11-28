# Lecture 3: Analysis of Randomized Algorithms & Sorting Lower Bounds

**Date:** 09/09/2025  
**References:** [B1, Ch. 13.5], [B3, Ch. 8.1, 8.2, 9.3]

---

## 📚 Overview

This lecture provides detailed analysis of randomized QuickSort and median finding, establishes the theoretical lower bound for comparison-based sorting ($\Omega(n \log n)$), and introduces deterministic linear-time median finding and counting sort.

---

## 🎯 Learning Objectives

- Analyze expected running time of randomized QuickSort
- Prove the $\Omega(n \log n)$ lower bound for comparison-based sorting
- Understand deterministic linear-time selection (Median of Medians)
- Learn Counting Sort for integer sorting

---

## 1. Expected Running Time of Randomized QuickSort

### 1.1 Analysis Setup

**Key Insight:** Use indicator random variables to count comparisons.

Let input array be $A = [a_1, a_2, \ldots, a_n]$ after sorting.

Define $z_i = i$-th smallest element (so sorted array is $[z_1, z_2, \ldots, z_n]$).

### 1.2 When Are Elements Compared?

**Important observation:** Each pair of elements is compared **at most once** during the entire execution.

Elements $z_i$ and $z_j$ (where $i < j$) are compared if and only if one of them is chosen as pivot before any element $z_k$ where $i < k < j$ is chosen as pivot.

### 1.3 Indicator Random Variables

Define:
$$X_{ij} = \begin{cases} 1 & \text{if } z_i \text{ and } z_j \text{ are compared} \\ 0 & \text{otherwise} \end{cases}$$

Total comparisons:
$$X = \sum_{i=1}^{n-1} \sum_{j=i+1}^{n} X_{ij}$$

Expected comparisons:
$$E[X] = E\left[\sum_{i=1}^{n-1} \sum_{j=i+1}^{n} X_{ij}\right] = \sum_{i=1}^{n-1} \sum_{j=i+1}^{n} E[X_{ij}]$$

(by linearity of expectation)

### 1.4 Probability of Comparison

**Question:** What is $P(z_i \text{ and } z_j \text{ compared})$?

Consider the set $S_{ij} = \{z_i, z_{i+1}, \ldots, z_j\}$ of elements between and including $z_i$ and $z_j$.

$z_i$ and $z_j$ are compared ⟺ first pivot chosen from $S_{ij}$ is either $z_i$ or $z_j$.

**Probability:**
$$P(X_{ij} = 1) = P(\text{first pivot from } S_{ij} \text{ is } z_i \text{ or } z_j)$$

Since pivot is chosen uniformly at random:
$$P(X_{ij} = 1) = \frac{2}{j - i + 1}$$

**Explanation:** $|S_{ij}| = j - i + 1$, and exactly 2 favorable outcomes ($z_i$ or $z_j$).

### 1.5 Expected Number of Comparisons

$$E[X] = \sum_{i=1}^{n-1} \sum_{j=i+1}^{n} \frac{2}{j-i+1}$$

Substitute $k = j - i$:
$$E[X] = \sum_{i=1}^{n-1} \sum_{k=1}^{n-i} \frac{2}{k+1}$$

$$= \sum_{i=1}^{n-1} 2\sum_{k=1}^{n-i} \frac{1}{k+1}$$

$$= 2 \sum_{i=1}^{n-1} \sum_{\ell=2}^{n-i+1} \frac{1}{\ell}$$

Each term $\frac{1}{\ell}$ appears in the sum for $\ell = 2, 3, \ldots, n$, and it appears $(n - \ell + 1)$ times.

$$E[X] < 2\sum_{i=1}^{n-1} \sum_{k=1}^{n} \frac{1}{k} = 2(n-1) H_n$$

where $H_n = \sum_{k=1}^{n} \frac{1}{k}$ is the $n$-th harmonic number.

Since $H_n = \Theta(\log n)$:
$$E[X] = O(n \log n)$$

### 1.6 Complete Analysis

**Expected running time of randomized QuickSort: $\Theta(n \log n)$**

This holds for **any input**, since randomness comes from algorithm, not input distribution.

---

## 2. Randomized Median Finding

### 2.1 The Selection Problem Revisited

**Input:** Array $A$ of $n$ elements, integer $k$ where $1 \leq k \leq n$  
**Output:** The $k$-th smallest element

### 2.2 QuickSelect Algorithm

Similar to QuickSort but only recurse on one side:

```python
def quickselect(A, left, right, k):
    """
    Find k-th smallest element in A[left...right]
    k is 1-indexed (k=1 means smallest)
    """
    if left == right:
        return A[left]
    
    # Randomly partition
    pivot_index = randomized_partition(A, left, right)
    
    # Position of pivot in sorted order (1-indexed)
    pivot_rank = pivot_index - left + 1
    
    if k == pivot_rank:
        return A[pivot_index]
    elif k < pivot_rank:
        return quickselect(A, left, pivot_index - 1, k)
    else:
        return quickselect(A, pivot_index + 1, right, k - pivot_rank)
```

### 2.3 QuickSelect Flowchart

```mermaid
flowchart TD
    A[QuickSelect A, left, right, k] --> B{left == right?}
    B -->|Yes| C[Return A left]
    B -->|No| D[pivot_index = randomized_partition A, left, right]
    D --> E[pivot_rank = pivot_index - left + 1]
    E --> F{k == pivot_rank?}
    F -->|Yes| G[Return A pivot_index: FOUND!]
    F -->|No| H{k < pivot_rank?}
    H -->|Yes| I[QuickSelect A, left, pivot_index-1, k]
    H -->|No| J[QuickSelect A, pivot_index+1, right, k-pivot_rank]
    I --> K[Return result]
    J --> K
```

### 2.4 Expected Time Analysis

**Best case:** Pivot always in middle → $T(n) = T(n/2) + O(n) = O(n)$

**Expected case analysis:**
- Each partition takes $O(n)$ time
- Expected size of subproblem: $\leq \frac{3n}{4}$ with probability $\geq \frac{1}{2}$

**Recurrence (expected):**
$$E[T(n)] \leq E[T(3n/4)] + O(n)$$

**Solution:** $E[T(n)] = O(n)$

**Key result:** Expected linear time for finding median or any order statistic!

---

## 3. Lower Bound for Comparison-Based Sorting

### 3.1 Decision Tree Model

Any comparison-based sorting algorithm can be represented as a **decision tree**:

- **Internal nodes:** Comparisons $(a_i : a_j)$
- **Leaves:** Permutations of input
- **Path:** Sequence of comparisons leading to answer

### 3.2 Example Decision Tree (n=3)

```mermaid
graph TD
    A["a₁ : a₂"] -->|"≤"| B["a₂ : a₃"]
    A -->|">"| C["a₁ : a₃"]
    B -->|"≤"| D["a₁ ≤ a₂ ≤ a₃"]
    B -->|">"| E["a₁ : a₃"]
    C -->|"≤"| F["a₂ ≤ a₁ ≤ a₃"]
    C -->|">"| G["a₂ : a₃"]
    E -->|"≤"| H["a₁ ≤ a₃ ≤ a₂"]
    E -->|">"| I["a₃ ≤ a₁ ≤ a₂"]
    G -->|"≤"| J["a₂ ≤ a₃ ≤ a₁"]
    G -->|">"| K["a₃ ≤ a₂ ≤ a₁"]
```

### 3.3 Key Observations

1. **Number of leaves:** Must be $\geq n!$ (all possible permutations)
2. **Height of tree:** Worst-case number of comparisons
3. **Binary tree:** Each comparison has 2 outcomes

### 3.4 Lower Bound Theorem

**Theorem:** Any comparison-based sorting algorithm requires $\Omega(n \log n)$ comparisons in the worst case.

**Proof:**

Let $h$ = height of decision tree.

A binary tree of height $h$ has $\leq 2^h$ leaves.

For correct sorting, we need $\geq n!$ leaves (one for each permutation).

Therefore:
$$2^h \geq n!$$

Taking logarithms:
$$h \geq \log_2(n!)$$

By Stirling's approximation:
$$\log_2(n!) = \sum_{i=1}^{n} \log_2 i \geq \int_{1}^{n} \log_2 x \, dx$$

$$= \left[\frac{x \log_2 x}{\ln 2} - \frac{x}{\ln 2}\right]_1^n = \frac{n \log_2 n - n}{\ln 2} + \frac{1}{\ln 2}$$

$$= \Theta(n \log n)$$

Therefore: $h = \Omega(n \log n)$

**Conclusion:** MergeSort and (randomized) QuickSort are **asymptotically optimal** for comparison-based sorting!

### 3.5 Implications

✅ **No comparison-based algorithm can do better than $O(n \log n)$**  
✅ **MergeSort achieves this bound in worst case**  
✅ **QuickSort achieves this in expected case**  
❌ **Can we do better?** Only with additional assumptions (e.g., integer keys)

---

## 4. Counting Sort (Integer Sorting)

### 4.1 Problem Setup

**Input:** Array $A$ of $n$ integers where each integer is in range $[0, k]$  
**Output:** Sorted array

**Key idea:** Don't compare! Count occurrences of each value.

### 4.2 Counting Sort Algorithm

```python
def counting_sort(A, k):
    """
    Sort array A where elements are in range [0, k]
    
    Args:
        A: Input array of integers
        k: Maximum value in array
    
    Returns:
        Sorted array
    """
    n = len(A)
    
    # Count occurrences
    count = [0] * (k + 1)
    for num in A:
        count[num] += 1
    
    # Cumulative count (positions)
    for i in range(1, k + 1):
        count[i] += count[i - 1]
    
    # Build output array
    output = [0] * n
    for i in range(n - 1, -1, -1):  # Traverse backwards for stability
        output[count[A[i]] - 1] = A[i]
        count[A[i]] -= 1
    
    return output
```

### 4.3 Counting Sort Example

**Input:** $A = [2, 5, 3, 0, 2, 3, 0, 3]$, $k = 5$

**Step 1: Count occurrences**
```
Value:  0  1  2  3  4  5
Count:  2  0  2  3  0  1
```

**Step 2: Cumulative count**
```
Value:  0  1  2  3  4  5
Cumul:  2  2  4  7  7  8
```
(Cumul[i] = number of elements ≤ i)

**Step 3: Place elements (backwards for stability)**

| Iteration | Element | Position | Output | Updated Count |
|-----------|---------|----------|--------|---------------|
| 1 | 3 | 7-1=6 | `[_, _, _, _, _, _, 3, _]` | count[3]=6 |
| 2 | 0 | 2-1=1 | `[_, 0, _, _, _, _, 3, _]` | count[0]=1 |
| 3 | 3 | 6-1=5 | `[_, 0, _, _, _, 3, 3, _]` | count[3]=5 |
| 4 | 2 | 4-1=3 | `[_, 0, _, 2, _, 3, 3, _]` | count[2]=3 |
| 5 | 0 | 1-1=0 | `[0, 0, _, 2, _, 3, 3, _]` | count[0]=0 |
| 6 | 3 | 5-1=4 | `[0, 0, _, 2, 3, 3, 3, _]` | count[3]=4 |
| 7 | 5 | 8-1=7 | `[0, 0, _, 2, 3, 3, 3, 5]` | count[5]=7 |
| 8 | 2 | 3-1=2 | `[0, 0, 2, 2, 3, 3, 3, 5]` | count[2]=2 |

**Output:** $[0, 0, 2, 2, 3, 3, 3, 5]$

### 4.4 Counting Sort Flowchart

```mermaid
flowchart TD
    A[Input: A n and k] --> B[Initialize count array size k+1]
    B --> C[Scan A, count each value]
    C --> D[Convert count to cumulative count]
    D --> E[Create output array size n]
    E --> F[Iterate A backwards]
    F --> G[Place A i at position count A i -1]
    G --> H[Decrement count A i]
    H --> I{More elements?}
    I -->|Yes| F
    I -->|No| J[Return output array]
```

### 4.5 Time and Space Complexity

**Time Complexity:**
- Count occurrences: $O(n)$
- Cumulative count: $O(k)$
- Build output: $O(n)$
- **Total: $\Theta(n + k)$**

**Space Complexity:** $\Theta(n + k)$ (output array + count array)

**When is it efficient?**
- When $k = O(n)$, time is $\Theta(n)$ — **linear!**
- When $k >> n$, counting sort is inefficient

### 4.6 Stability

Counting sort is **stable:** Equal elements maintain their relative order.

This is achieved by traversing the input array **backwards** when building output.

---

## 5. Deterministic Linear-Time Selection (Median of Medians)

### 5.1 Motivation

QuickSelect has expected $O(n)$ time, but worst case is $O(n^2)$.

**Question:** Can we guarantee $O(n)$ worst-case time?

**Answer:** Yes! Using the Median of Medians algorithm.

### 5.2 Median of Medians Algorithm

**High-level idea:**
1. Find a "good" pivot deterministically (guaranteed close to median)
2. Use it for partitioning
3. Recurse on one side

**"Good" means:** Guarantees at least $\frac{3n}{10}$ elements on each side.

### 5.3 Algorithm Steps

```text
SELECT(A, k):
    1. Divide n elements into ⌊n/5⌋ groups of 5 elements each
    2. Find median of each group (using any method)
    3. Recursively find median M of the ⌊n/5⌋ medians
    4. Partition A around M
    5. If k equals position of M, return M
    6. Else recurse on appropriate subarray
```

### 5.4 Detailed Pseudocode

```python
def select(A, k):
    """
    Find k-th smallest element in A in O(n) worst-case time
    k is 1-indexed
    """
    n = len(A)
    
    # Base case
    if n <= 5:
        return sorted(A)[k - 1]
    
    # Step 1-2: Divide into groups of 5 and find medians
    medians = []
    for i in range(0, n, 5):
        group = A[i:i + 5]
        medians.append(sorted(group)[len(group) // 2])
    
    # Step 3: Find median of medians
    mom = select(medians, len(medians) // 2 + 1)
    
    # Step 4: Partition around median of medians
    low = [x for x in A if x < mom]
    high = [x for x in A if x > mom]
    equal = [x for x in A if x == mom]
    
    # Step 5-6: Recurse or return
    if k <= len(low):
        return select(low, k)
    elif k <= len(low) + len(equal):
        return mom
    else:
        return select(high, k - len(low) - len(equal))
```

### 5.5 Why Groups of 5?

**Key insight:** After choosing median of medians as pivot:
- At least $\frac{3n}{10}$ elements are ≤ pivot
- At least $\frac{3n}{10}$ elements are ≥ pivot

**Proof sketch:**
- $\lceil n/5 \rceil$ groups, half have median ≥ M
- Each such group contributes 3 elements ≥ M
- Total: $3 \cdot \frac{1}{2} \cdot \frac{n}{5} = \frac{3n}{10}$ elements

Therefore, maximum subproblem size: $n - \frac{3n}{10} = \frac{7n}{10}$

### 5.6 Time Complexity Analysis

**Recurrence:**
$$T(n) \leq T(\lceil n/5 \rceil) + T(7n/10) + O(n)$$

- $T(\lceil n/5 \rceil)$: Finding median of medians
- $T(7n/10)$: Recursive call on one partition
- $O(n)$: Partitioning and finding group medians

**Solving the recurrence:**

Guess $T(n) \leq cn$ for some constant $c$.

$$T(n) \leq c \cdot \frac{n}{5} + c \cdot \frac{7n}{10} + an$$

$$= cn(\frac{1}{5} + \frac{7}{10}) + an = cn \cdot \frac{9}{10} + an$$

Choose $c \geq 10a$:
$$T(n) \leq \frac{9cn}{10} + an \leq \frac{9cn}{10} + \frac{cn}{10} = cn$$

**Result:** $T(n) = O(n)$ worst-case time!

### 5.7 Comparison: QuickSelect vs Median of Medians

| Aspect | QuickSelect | Median of Medians |
|--------|-------------|-------------------|
| Pivot Selection | Random | Median of medians |
| Expected Time | $O(n)$ | - |
| Worst Case | $O(n^2)$ | $O(n)$ |
| Practical Performance | **Fast** | Slower (high constants) |
| Use Case | General purpose | Theoretical guarantee |

**In practice:** QuickSelect is preferred due to simplicity and low constants.

---

## 6. Memory Map: Sorting Landscape

```
┌──────────────────────────────────────────────┐
│          SORTING ALGORITHMS                  │
├──────────────────────────────────────────────┤
│                                              │
│  ┌────────────────────────────────────────┐ │
│  │  COMPARISON-BASED                      │ │
│  │  - Lower bound: Ω(n log n)             │ │
│  │  - MergeSort: O(n log n) worst         │ │
│  │  - QuickSort: O(n log n) expected      │ │
│  │  - HeapSort: O(n log n) worst          │ │
│  └────────────────────────────────────────┘ │
│                                              │
│  ┌────────────────────────────────────────┐ │
│  │  INTEGER/LINEAR-TIME                   │ │
│  │  - Counting Sort: O(n+k)               │ │
│  │  - Radix Sort: O(d(n+k))               │ │
│  │  - Bucket Sort: O(n) expected          │ │
│  │  - No comparison needed!               │ │
│  └────────────────────────────────────────┘ │
│                                              │
│  ┌────────────────────────────────────────┐ │
│  │  SELECTION                             │ │
│  │  - QuickSelect: O(n) expected          │ │
│  │  - Median of Medians: O(n) worst       │ │
│  └────────────────────────────────────────┘ │
└──────────────────────────────────────────────┘
```

---

## 7. Knowledge Checkpoints

### ✅ Checkpoint 1: QuickSort Analysis

**Q:** In randomized QuickSort, what is the probability that elements $z_3$ and $z_7$ are compared?

**A:** $P = \frac{2}{7-3+1} = \frac{2}{5} = 0.4$

### ✅ Checkpoint 2: Lower Bound

**Q:** Why can't comparison-based sorting be faster than $O(n \log n)$?

**A:** Decision tree must have $\geq n!$ leaves, requiring height $\geq \log(n!) = \Theta(n \log n)$.

### ✅ Checkpoint 3: Counting Sort

**Q:** What is the time complexity of Counting Sort for $n$ elements in range $[0, n^2]$?

**A:** $O(n + k) = O(n + n^2) = O(n^2)$ — not efficient here!

### ✅ Checkpoint 4: Median of Medians

**Q:** Why use groups of 5 in Median of Medians?

**A:** Guarantees $\geq 30\%$ elements eliminated, giving recurrence $T(n) = T(n/5) + T(7n/10) + O(n) = O(n)$.

### ✅ Checkpoint 5: Selection Complexity

**Q:** What's better for finding median: sorting then selecting middle, or QuickSelect?

**A:** QuickSelect: $O(n)$ expected vs Sorting: $O(n \log n)$ — QuickSelect is faster!

---

## 8. Practice Problems

### Problem 1: QuickSort Comparisons

Calculate the exact expected number of comparisons for randomized QuickSort on $n = 4$ elements.

### Problem 2: Decision Tree

Draw the complete decision tree for sorting 4 elements. How many leaves? What's the height?

### Problem 3: Counting Sort Trace

Trace Counting Sort on $A = [4, 2, 2, 8, 3, 3, 1]$ with $k = 8$. Show count array at each step.

### Problem 4: Median of Medians

For $n = 30$ elements, trace the first level of Median of Medians:
- (a) How many groups?
- (b) How many elements guaranteed ≥ pivot?

### Problem 5: Lower Bound Application

Prove that finding both minimum and maximum requires at least $\lceil 3n/2 \rceil - 2$ comparisons.

---

## 9. Comparison Table: All Sorting Algorithms Covered

| Algorithm | Best | Average | Worst | Space | Stable | Method |
|-----------|------|---------|-------|-------|--------|--------|
| Selection Sort | $\Theta(n^2)$ | $\Theta(n^2)$ | $\Theta(n^2)$ | $O(1)$ | No | Comparison |
| QuickSort | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ | No | Comparison |
| **Rand. QS** | $O(n \log n)$ | **$O(n \log n)$** | $O(n^2)$ | $O(\log n)$ | No | Comparison |
| MergeSort | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ | Yes | Comparison |
| **Counting** | **$O(n+k)$** | **$O(n+k)$** | **$O(n+k)$** | $O(n+k)$ | **Yes** | **Integer** |

---

## 10. Key Takeaways

1. 🎯 **Randomized QuickSort expected time: $\Theta(n \log n)$** using indicator variables
2. 📊 **Comparison-based sorting lower bound: $\Omega(n \log n)$** via decision trees
3. ⚡ **Counting Sort achieves $O(n)$ for integer keys** when $k = O(n)$
4. 🔧 **Median of Medians guarantees $O(n)$ selection** in worst case
5. 📈 **QuickSelect expected $O(n)$** for finding order statistics
6. 🎲 **Indicator random variables** simplify expected value calculations

---

## 11. References for Further Exploration

### Primary References

- **[B1] Kleinberg & Tardos, Chapter 13.5** - Randomized QuickSort analysis
- **[B3] CLRS, Chapter 8.1** - Lower bounds for sorting
- **[B3] CLRS, Chapter 8.2** - Counting sort
- **[B3] CLRS, Chapter 9.3** - Median of medians algorithm

### Additional Resources

- "Introduction to Algorithms" CLRS - Chapters 7, 8, 9
- Sedgewick & Wayne: "Algorithms" - Sorting and Selection
- Knuth TAOCP Vol 3: Comprehensive sorting coverage

---

**Next Lecture:** Radix Sort, Bucket Sort, and Convex Hull (Graham's Scan)
