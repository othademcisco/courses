# Lecture 4: Radix Sort, Bucket Sort & Convex Hull

**Date:** 12/09/2025  
**References:** [B3, Ch. 8], [B4, Ch. 1]

---

## 📚 Overview

This lecture covers two additional linear-time sorting algorithms (Radix Sort and Bucket Sort) that work on specific data types, and introduces computational geometry with Graham's Scan algorithm for computing convex hulls.

---

## 🎯 Learning Objectives

- Understand Radix Sort for multi-digit numbers
- Learn Bucket Sort for uniformly distributed data
- Master Graham's Scan for convex hull computation
- Apply geometric algorithms to solve practical problems

---

## PART A: RADIX SORT

### 1.1 Motivation

**Problem:** Sort $n$ $d$-digit numbers (e.g., social security numbers, credit cards)

**Naive approach:** Use comparison-based sort → $O(n \log n)$

**Better idea:** Use digit-by-digit sorting → $O(dn)$ when $d$ is small

### 1.2 Radix Sort Algorithm

**Key idea:** Sort numbers digit by digit, from **least significant to most significant** digit (LSD-first).

**Requirements:** Use a **stable** sorting algorithm for each digit.

### 1.3 Algorithm Steps

```python
def radix_sort(A, d):
    """
    Sort array A of d-digit numbers using Radix Sort
    
    Args:
        A: Array of integers
        d: Number of digits
    
    Returns:
        Sorted array
    """
    for digit_position in range(d):
        # Sort by digit at position digit_position
        # using a stable sort (like counting sort)
        counting_sort_by_digit(A, digit_position)
    
    return A

def counting_sort_by_digit(A, digit_pos):
    """
    Stable sort by specific digit position
    digit_pos: 0 = least significant, increases left
    """
    n = len(A)
    output = [0] * n
    count = [0] * 10  # 0-9 digits
    
    # Count occurrences of each digit
    for num in A:
        digit = (num // (10 ** digit_pos)) % 10
        count[digit] += 1
    
    # Cumulative count
    for i in range(1, 10):
        count[i] += count[i - 1]
    
    # Build output (backwards for stability)
    for i in range(n - 1, -1, -1):
        digit = (A[i] // (10 ** digit_pos)) % 10
        output[count[digit] - 1] = A[i]
        count[digit] -= 1
    
    # Copy back
    for i in range(n):
        A[i] = output[i]
```

### 1.4 Example: Radix Sort Execution

**Input:** `[170, 045, 075, 090, 002, 024, 802, 066]` (3 digits)

**Pass 1 (Ones place):**
```
170  → 0
002  → 2
802  → 2
024  → 4
045  → 5
075  → 5
066  → 6
090  → 0

Result: [170, 090, 002, 802, 024, 045, 075, 066]
```

**Pass 2 (Tens place):**
```
002  → 0
802  → 0
024  → 2
045  → 4
066  → 6
170  → 7
075  → 7
090  → 9

Result: [002, 802, 024, 045, 066, 170, 075, 090]
```

**Pass 3 (Hundreds place):**
```
002  → 0
024  → 0
045  → 0
066  → 0
075  → 0
090  → 0
170  → 1
802  → 8

Result: [002, 024, 045, 066, 075, 090, 170, 802]
```

**Final sorted array:** `[002, 024, 045, 066, 075, 090, 170, 802]` ✓

### 1.5 Why LSD (Least Significant Digit First)?

**Critical:** Must use **stable** sort and process from right to left.

**Example showing why:**
```
Numbers: 432, 123

LSD-first (correct):
  Pass 1 (ones): 432, 123  (2 before 3)
  Pass 2 (tens): 123, 432  (2 before 3)
  Pass 3 (hundreds): 123, 432 ✓

MSD-first (without stability):
  Would need recursion on sub-groups!
```

### 1.6 Radix Sort Flowchart

```mermaid
flowchart TD
    A[Start: Array A with d-digit numbers] --> B[digit_pos = 0]
    B --> C{digit_pos < d?}
    C -->|No| D[Done: Array sorted]
    C -->|Yes| E[Counting Sort by digit at digit_pos]
    E --> F[digit_pos = digit_pos + 1]
    F --> C
```

### 1.7 Time Complexity Analysis

**Per digit:** Counting sort takes $\Theta(n + k)$ where $k = 10$ (or base $b$)

**Total for $d$ digits:** $\Theta(d(n + k))$

For base-10: $\Theta(dn)$

**When is this efficient?**
- When $d$ is constant or $d = O(\log n)$
- Example: 32-bit integers → $d = 32/8 = 4$ bytes → $\Theta(4n) = \Theta(n)$

### 1.8 Space Complexity

$\Theta(n + k)$ for the counting sort auxiliary arrays

### 1.9 Optimizations

**Variable base:** Can use base $b = n$ to get $\Theta(\frac{d}{\log n} \cdot n)$

For $b$-bit numbers with base $2^r$:
- Number of passes: $d = \lceil b/r \rceil$
- Time per pass: $\Theta(n + 2^r)$
- Choose $r = \log n$ → $\Theta(\frac{b}{\log n} \cdot n)$

---

## PART B: BUCKET SORT

### 2.1 Problem Setup

**Input:** $n$ numbers uniformly distributed over $[0, 1)$

**Idea:** Distribute numbers into $n$ buckets, sort each bucket, concatenate

### 2.2 Bucket Sort Algorithm

```python
import math

def bucket_sort(A):
    """
    Sort array A of floats in range [0, 1)
    
    Args:
        A: Array of floats in [0, 1)
    
    Returns:
        Sorted array
    """
    n = len(A)
    
    # Create n empty buckets
    buckets = [[] for _ in range(n)]
    
    # Distribute elements into buckets
    for num in A:
        bucket_index = int(n * num)
        buckets[bucket_index].append(num)
    
    # Sort individual buckets (using insertion sort)
    for i in range(n):
        buckets[i].sort()  # Or use insertion sort
    
    # Concatenate all buckets
    result = []
    for bucket in buckets:
        result.extend(bucket)
    
    return result
```

### 2.3 Example

**Input:** `A = [0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68]`, $n = 10$

**Bucket Distribution:**
```
Bucket 0: []
Bucket 1: [0.17, 0.12]
Bucket 2: [0.26, 0.21, 0.23]
Bucket 3: [0.39]
Bucket 4: []
Bucket 5: []
Bucket 6: [0.68]
Bucket 7: [0.78, 0.72]
Bucket 8: []
Bucket 9: [0.94]
```

**After sorting each bucket:**
```
Bucket 0: []
Bucket 1: [0.12, 0.17]
Bucket 2: [0.21, 0.23, 0.26]
Bucket 3: [0.39]
Bucket 4: []
Bucket 5: []
Bucket 6: [0.68]
Bucket 7: [0.72, 0.78]
Bucket 8: []
Bucket 9: [0.94]
```

**Final result:** `[0.12, 0.17, 0.21, 0.23, 0.26, 0.39, 0.68, 0.72, 0.78, 0.94]` ✓

### 2.4 Expected Time Analysis

**Assumptions:** Input uniformly distributed over $[0, 1)$

Let $n_i$ = number of elements in bucket $i$

**Expected bucket size:** $E[n_i] = 1$

**Expected time:**
- Distributing: $\Theta(n)$
- Sorting buckets: $\sum_{i=0}^{n-1} O(n_i^2)$
- Concatenating: $\Theta(n)$

**Key analysis:** Expected sorting time

$$E\left[\sum_{i=0}^{n-1} n_i^2\right] = \sum_{i=0}^{n-1} E[n_i^2]$$

Using indicator random variables:
Let $X_{ij} = 1$ if element $j$ falls in bucket $i$

Then $n_i = \sum_{j=1}^{n} X_{ij}$

$$E[n_i^2] = E[n_i] + E[n_i(n_i - 1)] = 1 + 1 \cdot (1 - \frac{1}{n}) = 2 - \frac{1}{n}$$

**Total expected time:**
$$\Theta(n) + n \cdot (2 - \frac{1}{n}) + \Theta(n) = \Theta(n)$$

**Result:** Expected time is $\Theta(n)$ for uniformly distributed input!

### 2.5 When to Use Each Sort

| Sorting Algorithm | Best For | Time | Key Requirement |
|-------------------|----------|------|-----------------|
| Counting Sort | Small integer range | $\Theta(n+k)$ | $k = O(n)$ |
| Radix Sort | Fixed-length keys | $\Theta(d(n+k))$ | Stable sub-sort |
| Bucket Sort | Uniform distribution | $\Theta(n)$ expected | Distribution known |
| QuickSort | General purpose | $O(n \log n)$ expected | None |
| MergeSort | Stable, worst-case guarantee | $O(n \log n)$ worst | Extra space OK |

---

## PART C: CONVEX HULL - GRAHAM'S SCAN

### 3.1 Problem Statement

**Input:** Set $P$ of $n$ points in the plane  
**Output:** Convex hull of $P$ (smallest convex polygon containing all points)

**Applications:**
- Computer graphics (rendering)
- Pattern recognition
- Geographic information systems
- Collision detection in games

### 3.2 Convex Hull Definition

A set $S$ is **convex** if for any two points $p, q \in S$, the line segment $\overline{pq}$ is entirely in $S$.

The **convex hull** $CH(P)$ is the smallest convex set containing $P$.

**Visualize:** Rubber band stretched around nails

### 3.3 Graham's Scan Algorithm

**High-level idea:**
1. Find starting point (lowest y-coordinate, ties broken by x)
2. Sort points by polar angle with respect to starting point
3. Process points in order, maintaining convex hull

### 3.4 Detailed Algorithm Steps

```python
import math

def graham_scan(points):
    """
    Compute convex hull using Graham's Scan
    
    Args:
        points: List of (x, y) tuples
    
    Returns:
        List of points on convex hull in counter-clockwise order
    """
    # Step 1: Find point with lowest y-coordinate (ties: leftmost)
    start = min(points, key=lambda p: (p[1], p[0]))
    
    # Step 2: Sort by polar angle with respect to start
    def polar_angle(p):
        dx = p[0] - start[0]
        dy = p[1] - start[1]
        return math.atan2(dy, dx)
    
    sorted_points = sorted([p for p in points if p != start], 
                          key=polar_angle)
    
    # Step 3: Build hull using stack
    hull = [start, sorted_points[0]]
    
    for p in sorted_points[1:]:
        # Remove points that make right turn
        while len(hull) > 1 and ccw(hull[-2], hull[-1], p) <= 0:
            hull.pop()
        hull.append(p)
    
    return hull

def ccw(p1, p2, p3):
    """
    Counter-clockwise test using cross product
    Returns: > 0 if counter-clockwise
             = 0 if collinear
             < 0 if clockwise
    """
    return (p2[0] - p1[0]) * (p3[1] - p1[1]) - \
           (p2[1] - p1[1]) * (p3[0] - p1[0])
```

### 3.5 Cross Product for Orientation

Given three points $p_1 = (x_1, y_1)$, $p_2 = (x_2, y_2)$, $p_3 = (x_3, y_3)$:

**Cross product:**
$$\text{CCW}(p_1, p_2, p_3) = (x_2 - x_1)(y_3 - y_1) - (y_2 - y_1)(x_3 - x_1)$$

**Interpretation:**
- $> 0$: Counter-clockwise turn (left turn)
- $= 0$: Collinear
- $< 0$: Clockwise turn (right turn)

**Geometric meaning:** Twice the signed area of triangle $p_1p_2p_3$

### 3.6 Graham's Scan Flowchart

```mermaid
flowchart TD
    A[Input: Set P of n points] --> B[Find starting point p0]
    B --> C[Sort points by polar angle from p0]
    C --> D[Initialize stack with p0, p1]
    D --> E[For each remaining point p]
    E --> F{Stack size > 1?}
    F -->|No| H[Push p onto stack]
    F -->|Yes| G{CCW stack -2, stack -1, p > 0?}
    G -->|No| I[Pop from stack]
    I --> F
    G -->|Yes| H
    H --> J{More points?}
    J -->|Yes| E
    J -->|No| K[Return stack as hull]
```

### 3.7 Example Execution

**Points:** `[(0,3), (2,2), (1,1), (2,1), (3,0), (0,0), (3,3)]`

**Step 1:** Find lowest point → $(0, 0)$

**Step 2:** Sort by polar angle:
```
Point    Angle (approx)
(3,0)    0°
(2,1)    26.6°
(3,3)    45°
(2,2)    45°
(1,1)    45°
(0,3)    90°
```

Sorted order: `[(0,0), (3,0), (2,1), (3,3), (2,2), (1,1), (0,3)]`

**Step 3:** Build hull

| Step | Stack | Next Point | CCW Test | Action |
|------|-------|------------|----------|--------|
| 1 | `[(0,0), (3,0)]` | (2,1) | CCW > 0 | Push |
| 2 | `[(0,0), (3,0), (2,1)]` | (3,3) | CCW > 0 | Push |
| 3 | `[(0,0), (3,0), (2,1), (3,3)]` | (2,2) | CCW < 0 | Pop (3,3) |
| 3b | `[(0,0), (3,0), (2,1)]` | (2,2) | CCW < 0 | Pop (2,1) |
| 3c | `[(0,0), (3,0)]` | (2,2) | CCW > 0 | Push |
| 4 | `[(0,0), (3,0), (2,2)]` | (1,1) | CCW < 0 | Pop (2,2) |
| 4b | `[(0,0), (3,0)]` | (1,1) | CCW > 0 | Push |
| 5 | `[(0,0), (3,0), (1,1)]` | (0,3) | CCW > 0 | Push |

**Convex Hull:** `[(0,0), (3,0), (3,3), (0,3)]`

### 3.8 Time Complexity

**Step 1:** Find starting point → $O(n)$  
**Step 2:** Sort by polar angle → $O(n \log n)$  
**Step 3:** Build hull → $O(n)$ (each point pushed/popped at most once)

**Total:** $O(n \log n)$ (dominated by sorting)

**Space:** $O(n)$

### 3.9 Correctness Proof (Sketch)

**Invariant:** Stack always contains valid partial convex hull

**Key property:** 
- Points are processed in angular order
- Any right turn means middle point is interior → can be removed
- All left turns preserved → exterior points

**Result:** Final stack contains exactly the convex hull vertices

### 3.10 Visual Example

```
    (0,3) *----------* (3,3)
          |          |
          |    *     |  Points inside
          |  (2,2)   |
          |          |
    (0,0) *----------* (3,0)
    
    Hull vertices: (0,0), (3,0), (3,3), (0,3)
```

---

## Knowledge Checkpoints

### ✅ Checkpoint 1: Radix Sort

**Q:** Why must we sort from LSD to MSD in Radix Sort?

**A:** To maintain correct ordering. Stability ensures earlier (less significant) sorts are preserved.

### ✅ Checkpoint 2: Bucket Sort

**Q:** What's the expected time for Bucket Sort on uniformly distributed data?

**A:** $\Theta(n)$ - each bucket has expected constant size.

### ✅ Checkpoint 3: Convex Hull

**Q:** How do we determine if three points make a left turn?

**A:** Use cross product: CCW$(p_1, p_2, p_3) > 0$

### ✅ Checkpoint 4: Graham's Scan Complexity

**Q:** What operation dominates Graham's Scan time complexity?

**A:** Sorting by polar angle - $O(n \log n)$

---

## Practice Problems

### Problem 1: Radix Sort
Sort `[329, 457, 657, 839, 436, 720, 355]` using Radix Sort. Show each pass.

### Problem 2: Bucket Sort Analysis
If input is NOT uniformly distributed, what happens to bucket sort performance?

### Problem 3: Convex Hull
Given points `[(0,0), (1,1), (2,0), (1,2)]`, compute convex hull using Graham's Scan.

### Problem 4: Optimization
Can you modify Radix Sort to handle negative numbers?

---

## Key Takeaways

1. 📊 **Radix Sort: $\Theta(d(n+k))$** for $d$-digit numbers
2. 🎯 **Bucket Sort: $\Theta(n)$ expected** for uniform distribution
3. 🔺 **Graham's Scan: $O(n \log n)$** for convex hull
4. ⚡ **Cross product** determines point orientation
5. 📐 **Computational geometry** uses algorithmic techniques

---

## References

- **[B3] CLRS, Chapter 8.3** - Radix Sort
- **[B3] CLRS, Chapter 8.4** - Bucket Sort
- **[B4] de Berg et al., Chapter 1** - Convex Hull algorithms
- Preparata & Shamos: "Computational Geometry"

---

**Next Lecture:** Graph Algorithms - BFS, Dijkstra's Algorithm
