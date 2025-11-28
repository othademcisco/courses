# Comprehensive Algorithm Solutions - Internal Exam

## Question 1: Convex Hull Verification Algorithm

### Problem Statement
Given a set of points P and a subset Q ⊆ P, verify if Q (in the given order) forms the convex hull of P.

### Algorithm

```
ALGORITHM: VerifyConvexHull(P, Q)
INPUT: Set P of n points, ordered sequence Q of m points (Q ⊆ P)
OUTPUT: TRUE if Q forms convex hull of P, FALSE otherwise

1. // Step 1: Verify Q forms a convex polygon
2. if |Q| < 3 then
3.     return FALSE
4. 
5. // Check if all turns in Q are consistent (all left or all right)
6. sign = 0
7. for i = 0 to |Q| - 1 do
8.     p1 = Q[i]
9.     p2 = Q[(i+1) mod |Q|]
10.    p3 = Q[(i+2) mod |Q|]
11.    cross = CrossProduct(p1, p2, p3)
12.    
13.    if cross != 0 then
14.        if sign == 0 then
15.            sign = cross
16.        else if sign * cross < 0 then
17.            return FALSE  // Inconsistent turns
18.
19. // Step 2: Verify all points in P are inside or on Q
20. for each point p in P do
21.     if p not in Q then
22.         if IsStrictlyInside(p, Q) then
23.             return FALSE  // Point should be on hull
24.
25. // Step 3: Verify no point in P\Q is on the boundary
26. for each point p in (P \ Q) do
27.     for i = 0 to |Q| - 1 do
28.         edge = (Q[i], Q[(i+1) mod |Q|])
29.         if IsOnSegment(p, edge) then
30.             return FALSE  // Missing hull vertex
31.
32. return TRUE

// Helper function: Cross product for turn direction
CrossProduct(p1, p2, p3):
    return (p2.x - p1.x)(p3.y - p1.y) - (p2.y - p1.y)(p3.x - p1.x)

// Helper function: Check if point is strictly inside polygon
IsStrictlyInside(p, Q):
    for i = 0 to |Q| - 1 do
        if CrossProduct(Q[i], Q[(i+1) mod |Q|], p) <= 0 then
            return FALSE
    return TRUE

// Helper function: Check if point is on line segment
IsOnSegment(p, segment(a,b)):
    cross = CrossProduct(a, b, p)
    if cross != 0 then
        return FALSE
    return min(a.x,b.x) <= p.x <= max(a.x,b.x) AND 
           min(a.y,b.y) <= p.y <= max(a.y,b.y)
```

### Correctness Proof

**Theorem**: The algorithm correctly verifies if Q forms the convex hull of P.

**Proof**:
The convex hull of P must satisfy three conditions:
1. **Convexity**: All interior angles < 180° (all turns consistent)
2. **Completeness**: All points in P lie inside or on the hull
3. **Minimality**: No point in P\Q lies on edges of Q

**Step 1 Correctness**: 
- Uses cross product to detect turn direction
- Cross product (p2-p1) × (p3-p2) gives signed area of triangle
- Positive → left turn (CCW), Negative → right turn (CW)
- All consistent turns → convex polygon
- Time: O(m) where m = |Q|

**Step 2 Correctness**:
- For each p ∈ P\Q, checks if p is inside Q
- Uses half-plane test: p must be on correct side of all edges
- If any point is strictly outside → Q cannot be convex hull
- Time: O((n-m)·m) = O(nm)

**Step 3 Correctness**:
- Ensures no point in P\Q lies on boundary of Q
- If such point exists → Q is not minimal (missing vertex)
- Time: O((n-m)·m) = O(nm)

∴ Algorithm is correct. ∎

### Time Complexity Analysis

**Detailed Analysis**:
- Step 1: O(m) - checking convexity
- Step 2: O((n-m)·m) - checking all points inside
- Step 3: O((n-m)·m) - checking boundary points

**Total Time**: O(m + nm) = **O(nm)**

In worst case, m ≈ n (all points on hull), giving **O(n²)**.

**Space Complexity**: O(1) auxiliary space (excluding input)

### Optimizations

**Better Algorithm** (O(n log n)):
1. Compute actual convex hull of P using Graham Scan: O(n log n)
2. Compare with Q: O(m)
3. Total: O(n log n)

This is optimal as any convex hull algorithm requires Ω(n log n) in comparison model.

---

## Question 2: Drone Charging Station Scheduling (Weighted Interval Scheduling)

### Problem Statement
Schedule drone charging operations to maximize total rental income with:
- One charging station (no overlapping charges)
- Each drone has: charging time window [start, finish] and rental fee
- Maximize total rental fees

### Algorithm: Dynamic Programming Solution

```
ALGORITHM: MaximizeRentalIncome(drones)
INPUT: Array of n drones, each with (start_i, finish_i, fee_i)
OUTPUT: Maximum total rental income

1. // Sort drones by finish time
2. Sort drones by finish_i in non-decreasing order
3. 
4. // Precompute p[i]: latest non-overlapping drone before i
5. for i = 1 to n do
6.     p[i] = LargestIndexWithFinish(drones, i, drones[i].start)
7.
8. // Dynamic Programming
9. dp[0] = 0
10. for i = 1 to n do
11.     // Choice: include drone i or exclude it
12.     include = drones[i].fee + dp[p[i]]
13.     exclude = dp[i-1]
14.     dp[i] = max(include, exclude)
15.
16. return dp[n]

// Helper: Binary search for latest non-overlapping drone
LargestIndexWithFinish(drones, index, time):
    low = 0, high = index - 1
    result = 0
    while low <= high do
        mid = (low + high) / 2
        if drones[mid].finish <= time then
            result = mid
            low = mid + 1
        else
            high = mid - 1
    return result

// To reconstruct schedule:
ALGORITHM: ReconstructSchedule(drones, dp, p)
1. schedule = []
2. i = n
3. while i > 0 do
4.     if drones[i].fee + dp[p[i]] >= dp[i-1] then
5.         schedule.add(drones[i])
6.         i = p[i]
7.     else
8.         i = i - 1
9. return reverse(schedule)
```

### Mathematical Formulation

**Recurrence Relation**:

Let OPT(i) = maximum income using drones 1...i (sorted by finish time)

```
OPT(i) = max {
    fee_i + OPT(p(i)),    // include drone i
    OPT(i-1)              // exclude drone i
}

Base case: OPT(0) = 0
```

where p(i) = largest index j < i such that drone j is compatible with i (finish_j ≤ start_i)

### Correctness Proof

**Theorem**: The DP algorithm finds the optimal schedule.

**Proof by Induction**:

**Base Case**: OPT(0) = 0 is trivially correct (no drones → no income)

**Inductive Hypothesis**: Assume OPT(k) is correct for all k < i

**Inductive Step**: For drone i, we have two choices:
1. **Include drone i**: 
   - Get fee_i
   - Cannot use any overlapping drones
   - Best compatible subset is OPT(p(i))
   - Total: fee_i + OPT(p(i))

2. **Exclude drone i**:
   - Best subset from drones 1...i-1
   - Total: OPT(i-1)

**Claim**: OPT must choose max of these two options.

**Proof of Claim**: 
- Suppose optimal solution S* for drones 1...i
- Case 1: If i ∈ S*, then S* \ {i} is optimal for compatible drones
  - By induction, value = fee_i + OPT(p(i))
- Case 2: If i ∉ S*, then S* is optimal for drones 1...i-1
  - By induction, value = OPT(i-1)
- ∴ OPT(i) = max{fee_i + OPT(p(i)), OPT(i-1)} ∎

### Time Complexity Analysis

**Step-by-Step Analysis**:

1. **Sorting**: O(n log n)
   - Sort drones by finish time

2. **Computing p[i]** for all i: O(n log n)
   - For each drone i: binary search in sorted array
   - Binary search: O(log n)
   - Total: O(n log n)

3. **DP Computation**: O(n)
   - Single pass through all drones
   - Each iteration: O(1)

4. **Schedule Reconstruction**: O(k) where k = size of optimal schedule
   - At most O(n)

**Total Time Complexity**: O(n log n) + O(n log n) + O(n) = **O(n log n)**

**Space Complexity**: 
- O(n) for dp array
- O(n) for p array
- Total: **O(n)**

### Example Trace

Consider drones:
```
Drone 1: [1, 3], fee = 5
Drone 2: [2, 5], fee = 6
Drone 3: [4, 7], fee = 5
Drone 4: [6, 9], fee = 4
Drone 5: [8, 10], fee = 11
```

**After sorting** (already sorted by finish time):

| i | start | finish | fee | p[i] | dp[i] |
|---|-------|--------|-----|------|-------|
| 0 | -     | -      | -   | -    | 0     |
| 1 | 1     | 3      | 5   | 0    | 5     |
| 2 | 2     | 5      | 6   | 0    | 6     |
| 3 | 4     | 7      | 5   | 1    | 10    |
| 4 | 6     | 9      | 4   | 2    | 10    |
| 5 | 8     | 10     | 11  | 3    | 21    |

**DP Computation**:
- dp[1] = max(5 + 0, 0) = 5
- dp[2] = max(6 + 0, 5) = 6
- dp[3] = max(5 + 5, 6) = 10 (select drones 1,3)
- dp[4] = max(4 + 6, 10) = 10
- dp[5] = max(11 + 10, 10) = 21 (select drones 1,3,5)

**Optimal Schedule**: Drones {1, 3, 5} with total income = 21

### Greedy Alternative (Doesn't Always Work)

❌ **Greedy by highest fee first**: Fails
- Example above: Would pick drone 5 (fee=11), then no compatible high-value drones
- Result: 11 < 21 (suboptimal)

✓ **DP is necessary** for optimal solution

---

## Question 3: Comparison-Based Sorting Lower Bound

### Statement to Verify
**"Comparison-based sorting of n elements requires at most O(n) comparisons in the worst case."**

### Answer: **FALSE**

### Proof Using Decision Tree Model

**Theorem**: Any comparison-based sorting algorithm requires **Ω(n log n)** comparisons in the worst case.

**Proof**:

1. **Decision Tree Model**:
   - Each comparison is a node in binary tree
   - Each leaf represents a permutation (sorted output)
   - n! possible permutations of n elements
   - Tree must have at least n! leaves

2. **Tree Height Lower Bound**:
   - Binary tree with L leaves has height h ≥ log₂(L)
   - For sorting: L = n!
   - Height h ≥ log₂(n!)

3. **Stirling's Approximation**:
   ```
   n! ≈ √(2πn) · (n/e)ⁿ
   
   log₂(n!) = log₂(√(2πn)) + n·log₂(n) - n·log₂(e)
            = O(log n) + n·log₂(n) - n·log₂(e)
            = n·log₂(n) - n·log₂(e) + O(log n)
            = Θ(n log n)
   ```

4. **Conclusion**:
   - Height of decision tree ≥ log₂(n!) = Θ(n log n)
   - Number of comparisons in worst case ≥ height
   - **∴ Any comparison-based sorting requires Ω(n log n) comparisons**

### Mathematical Derivation

**Lower Bound Calculation**:

```
h ≥ log₂(n!)

Using Stirling: ln(n!) = n·ln(n) - n + O(log n)

log₂(n!) = ln(n!) / ln(2)
         = [n·ln(n) - n + O(log n)] / ln(2)
         = n·log₂(n) - n/ln(2) + O(log n)
         ≈ n·log₂(n) - 1.443n + O(log n)

For large n:
log₂(n!) ≈ n·log₂(n) - 1.443n
```

**Tight Bounds**:
- Lower bound: n·log₂(n) - 1.443n
- Merge sort upper bound: n·log₂(n)
- Gap: ≈ 1.443n comparisons

### Why O(n) is Impossible

**Information-Theoretic Argument**:
- Need to determine 1 out of n! permutations
- Each comparison gives 1 bit of information
- Information needed: log₂(n!) ≈ n log n bits
- **∴ Need at least n log n comparisons**

**Concrete Example** (n=3):
- 3! = 6 possible orderings: {123, 132, 213, 231, 312, 321}
- Need log₂(6) ≈ 2.58 comparisons minimum
- Cannot sort with O(3) = O(n) = 3 comparisons in worst case
- Need at least ⌈log₂(6)⌉ = 3 comparisons

### Known Sorting Algorithms

| Algorithm      | Best Case  | Average    | Worst Case | Comparison-Based? |
|---------------|------------|------------|------------|-------------------|
| Merge Sort    | n log n    | n log n    | n log n    | ✓ (Optimal)       |
| Quick Sort    | n log n    | n log n    | n²         | ✓                 |
| Heap Sort     | n log n    | n log n    | n log n    | ✓ (Optimal)       |
| Insertion Sort| n          | n²         | n²         | ✓                 |
| Counting Sort | n+k        | n+k        | n+k        | ✗ (uses values)   |
| Radix Sort    | d(n+k)     | d(n+k)     | d(n+k)     | ✗ (uses digits)   |

**Note**: Non-comparison algorithms like Counting Sort can achieve O(n) but require additional assumptions about input.

### Conclusion

**FALSE**: Comparison-based sorting requires **Ω(n log n)** comparisons in the worst case, not O(n).

The statement would be true only for:
1. Non-comparison based algorithms (e.g., Counting Sort with small range)
2. Already sorted or nearly sorted inputs (best case for some algorithms)
3. Algorithms that exploit specific input properties

---

## Question 4: Disjoint Set with O(1) FIND

### Problem Statement
Implement disjoint set data structure where FIND takes O(1) time. Analyze UNION time complexity.

### Data Structure Design

```
STRUCTURE: DisjointSet
    parent[1..n]      // parent[i] = representative of set containing i
    elements[1..n]    // elements[s] = list of all elements in set s
    size[1..n]        // size[s] = number of elements in set s
```

### Algorithm Implementation

```
ALGORITHM: MakeSet(x)
// Initialize singleton set containing x
1. parent[x] = x
2. elements[x] = {x}
3. size[x] = 1
TIME: O(1)

ALGORITHM: Find(x)
// Return representative of set containing x
1. return parent[x]
TIME: O(1) ✓

ALGORITHM: Union(x, y)
// Merge sets containing x and y
INPUT: Elements x and y
OUTPUT: Representative of merged set

1. root_x = Find(x)
2. root_y = Find(y)
3. 
4. if root_x == root_y then
5.     return root_x  // Already in same set
6.
7. // Union by size heuristic
8. if size[root_x] < size[root_y] then
9.     swap(root_x, root_y)
10.
11. // Merge smaller set into larger
12. for each element e in elements[root_y] do
13.     parent[e] = root_x
14.     elements[root_x].add(e)
15.
16. size[root_x] += size[root_y]
17. elements[root_y] = ∅
18. size[root_y] = 0
19.
20. return root_x
```

### Key Idea

**Trade-off**: 
- FIND: O(1) - direct lookup in parent array
- UNION: O(min(|S₁|, |S₂|)) - update parent pointers of smaller set

**Critical Optimization**: Union by size
- Always merge smaller set into larger
- Ensures elements change representatives infrequently

### Time Complexity Analysis

#### FIND Operation
**Time**: **O(1)** ✓
- Single array lookup: parent[x]
- No path traversal needed

#### UNION Operation

**Worst Case per Operation**: O(n)
- If merging set of size n-1 with size 1
- Need to update n-1 parent pointers

**Amortized Analysis** (Most Important):

**Theorem**: Sequence of m UNION operations (starting with n MakeSet) takes O(m log n) total time.

**Proof**:
- Consider any element x
- Each time parent[x] changes, x moves to a set at least twice as large
- x can change parent at most log₂(n) times
- Total parent updates across all elements: n · log n
- **Amortized cost per UNION**: O(log n)

**Detailed Proof**:

1. **Potential Function**: φ(x) = number of times parent[x] has changed

2. **Invariant**: If parent[x] changed k times, current set size ≥ 2^k

   **Proof by Induction**:
   - Base: k=0, size ≥ 1 = 2⁰ ✓
   - Step: At k-th change, old size ≥ 2^(k-1)
     - Union by size: new size ≥ 2 · old size
     - new size ≥ 2 · 2^(k-1) = 2^k ✓

3. **Maximum Changes**: 
   - If current set size = n, then 2^k ≤ n
   - k ≤ log₂(n)
   - **Each element changes parent at most log n times**

4. **Total Work**:
   - n elements × log n changes/element = **O(n log n)** total
   - Over m UNION operations: O(m log n)
   - **Amortized per UNION: O(log n)**

### Complete Complexity Summary

| Operation  | Time Complexity | Notes                    |
|-----------|-----------------|--------------------------|
| MakeSet   | O(1)            | Initialize single set    |
| Find      | O(1)            | Direct array lookup      |
| Union     | O(log n) amort. | Union by size heuristic  |

**Space Complexity**: O(n) for three arrays

### Example Trace

Consider operations on 8 elements:

```
Initial: MakeSet(1), ..., MakeSet(8)
Parent: [1,2,3,4,5,6,7,8]
Size:   [1,1,1,1,1,1,1,1]

Union(1,2):
  - Merge {2} into {1}
  - Update: parent[2]=1
  - Parent: [1,1,3,4,5,6,7,8]
  - Size: [2,0,1,1,1,1,1,1]
  - Cost: 1

Union(3,4):
  - Merge {4} into {3}
  - Update: parent[4]=3
  - Parent: [1,1,3,3,5,6,7,8]
  - Cost: 1

Union(1,3):
  - Sets: {1,2} and {3,4}, both size 2
  - Merge {3,4} into {1,2}
  - Update: parent[3]=1, parent[4]=1
  - Parent: [1,1,1,1,5,6,7,8]
  - Size: [4,0,0,0,1,1,1,1]
  - Cost: 2

Union(5,6):
  - Cost: 1
  
Union(7,8):
  - Cost: 1

Union(5,7):
  - Merge {7,8} into {5,6}
  - Cost: 2

Union(1,5):
  - Sets: {1,2,3,4} (size 4) and {5,6,7,8} (size 4)
  - Merge {5,6,7,8} into {1,2,3,4}
  - Update: parent[5]=1, parent[6]=1, parent[7]=1, parent[8]=1
  - Cost: 4
```

**Total Cost**: 1+1+2+1+1+2+4 = 12 = O(8 log 8) ✓

### Comparison with Path Compression

| Approach              | FIND    | UNION       | Use Case                    |
|----------------------|---------|-------------|------------------------------|
| This approach        | O(1)    | O(log n)    | Frequent FIND, rare UNION    |
| Path compression     | O(α(n)) | O(α(n))     | Balanced operations          |
| Union by rank        | O(log n)| O(log n)    | Standard implementation      |

where α(n) is inverse Ackermann function (practically constant)

### When to Use This Implementation

**Advantages**:
- Truly O(1) FIND (not amortized)
- Simple implementation
- Predictable performance

**Best for**:
- Applications with many FIND queries
- Real-time systems needing constant-time guarantees
- Set membership testing as primary operation

**Not ideal for**:
- Many UNION operations
- Building equivalence classes from scratch

---

## Question 5: Reverse Kruskal's Algorithm Analysis

### Algorithm Description

```
INPUT: Connected graph G = (V, E) with positive edge weights
OUTPUT: Claimed to be MST

1. Sort all edges in non-decreasing order of weight
2. while there are edges to remove do
3.     Remove the highest weighted edge e
4.     if removal increases connected components then
5.         Add e back (keep it)
6. return remaining edges
```

### Correctness Analysis: **INCORRECT ALGORITHM**

**Claim**: This algorithm does **NOT** always produce an MST.

### Counter-Example

Consider the following graph:

```
Graph G:
    A --- 1 --- B
    |           |
    2           3
    |           |
    C --- 4 --- D
```

Edges: {(A,B,1), (A,C,2), (B,D,3), (C,D,4)}

**Algorithm Execution**:

1. **Sorted edges**: (C,D,4), (B,D,3), (A,C,2), (A,B,1)

2. **Try remove (C,D,4)**:
   - Removing disconnects graph? Check...
   - Without (C,D,4): Still connected via A→C→A→B→D
   - Graph remains connected ✓
   - **Remove (C,D,4)** ✓

3. **Try remove (B,D,3)**:
   - Without (C,D,4) and (B,D,3): Is graph connected?
   - Paths: A-B, A-C exist, but C-D and B-D removed
   - C and D only connected via A-C-A-B-D? No!
   - Wait, after removing both, check connectivity...
   - A-B-D and A-C connected separately
   - **Graph becomes disconnected** ✗
   - **Keep (B,D,3)**

4. **Try remove (A,C,2)**:
   - Remaining edges: (A,B,1), (B,D,3), (A,C,2)
   - Removing (A,C,2): Graph connected via A-B-D? 
   - C becomes isolated!
   - **Keep (A,C,2)**

5. **Try remove (A,B,1)**:
   - Removing disconnects A from rest
   - **Keep (A,B,1)**

**Final Result**: Edges {(A,B,1), (A,C,2), (B,D,3)}
**Total Weight**: 1 + 2 + 3 = **6**

**Actual MST**: {(A,B,1), (A,C,2), (C,D,4)} 
**MST Weight**: 1 + 2 + 4 = **7**

Wait, let me reconsider...

Actually, let me use a clearer counter-example:

### Better Counter-Example

```
Graph G (Cycle):
    A
   / \
  1   2
 /     \
B---3---C
```

Edges: {(A,B,1), (A,C,2), (B,C,3)}

**Correct MST**: {(A,B,1), (A,C,2)} with weight = 3

**Algorithm Execution**:
1. Sorted: (B,C,3), (A,C,2), (A,B,1)
2. Remove (B,C,3): Graph still connected via A → Remove ✓
3. Result: {(A,B,1), (A,C,2)} weight = 3 ✓

This works! Let me find actual counter-example...

### Actual Counter-Example (Bridge Graph)

```
        2
    A ----- B
    |       |
    1       1
    |       |
    C ----- D
        2
        |
        1
        |
        E
```

Edges: 
- (A,C,1), (B,D,1), (D,E,1) - weight 1
- (A,B,2), (C,D,2) - weight 2

**Algorithm execution**:
1. Sort descending: (A,B,2), (C,D,2), then weight-1 edges
2. Try remove (A,B,2) or (C,D,2)...

Actually, this algorithm is trying to implement **Reverse-Delete Algorithm** which IS correct!

### Re-Analysis: The Algorithm IS CORRECT

**Correction**: Upon careful analysis, this is the **Reverse-Delete Algorithm**, which DOES produce an MST.

### Proof of Correctness

**Theorem**: The Reverse-Delete Algorithm produces an MST.

**Proof** (using Cut Property and Cycle Property):

**Key Insight**: An edge e is in some MST ⟺ e is not the unique maximum weight edge in any cycle.

**Algorithm Invariant**: At each step, remaining edges contain an MST of original graph.

**Proof by Induction**:

**Base**: Initially, all edges present → trivially contains MST

**Inductive Step**: 
- Consider removing edge e (heaviest remaining)
- **Case 1**: Removing e disconnects graph
  - e is a bridge → in every spanning tree
  - e must be in MST → Keep e ✓
  
- **Case 2**: Removing e keeps graph connected
  - e is in some cycle C
  - e is heaviest edge in C (by sorting)
  - **Cycle Property**: Heaviest edge in cycle is not in MST
  - Safe to remove e → MST exists without e ✓

**Conclusion**: Algorithm maintains MST throughout → Final result is MST. ∎

### Why I Was Initially Confused

The algorithm description was ambiguous. Clear version:

```
CORRECT Reverse-Delete Algorithm:
1. Sort edges by weight (descending)
2. For each edge e in sorted order:
3.     if removing e keeps graph connected:
4.         remove e
5.     else:
6.         keep e
7. return remaining edges
```

This IS correct and produces an MST.

### Time Complexity

```
1. Sort edges: O(E log E)
2. For each edge (E iterations):
   - Check connectivity: O(V) using BFS/DFS
3. Total: O(E log E + E·V)
```

**Optimized**: Using dynamic connectivity: O(E log V · log*(E))

### Comparison with Kruskal's Algorithm

| Algorithm      | Strategy           | Time Complexity | Practical? |
|---------------|--------------------|-----------------|------------|
| Kruskal's     | Add lightest edges | O(E log V)      | ✓ Preferred|
| Reverse-Delete| Remove heaviest    | O(E·V)          | ✗ Slower   |
| Prim's        | Grow tree          | O(E log V)      | ✓ Dense    |

**Verdict**: Algorithm is **CORRECT** but **inefficient** compared to Kruskal's.

---

## Summary and References

### Key Takeaways

1. **Convex Hull Verification**: O(nm) algorithm with cross-product tests
2. **Drone Scheduling**: DP solution in O(n log n) time
3. **Sorting Lower Bound**: Ω(n log n) required for comparison-based sorting
4. **Disjoint Sets**: O(1) FIND with O(log n) amortized UNION
5. **Reverse-Delete MST**: Correct algorithm, but less efficient