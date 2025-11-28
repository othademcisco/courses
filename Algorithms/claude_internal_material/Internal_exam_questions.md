## Question 1: Convex Hull Verification

**Problem Statement:** Given a set of points P and a subset Q (subset of P). Write your best known algorithm in terms of running time, to check if Q, in the given order, forms the convex hull of P. Analyze the correctness and running time of your algorithm.

### Solution

To check if the subset Q forms the convex hull of the set P in the given order, we need to verify two conditions:
1. **Q forms a convex polygon** (all turns are counter-clockwise/left turns)
2. **All points in P\Q (points not in Q) are inside or on the convex hull formed by Q**

### Algorithm

```
Algorithm: VerifyConvexHull(P, Q)
Input: Set P of n points, ordered subset Q of m points
Output: TRUE if Q forms the convex hull of P, FALSE otherwise

1. // Step 1: Verify Q forms a convex polygon (O(m))
   for i = 0 to m-1:
       p0 = Q[i]
       p1 = Q[(i+1) mod m]
       p2 = Q[(i+2) mod m]
       
       cross = CrossProduct(p0, p1, p2)
       if cross < 0:  // Clockwise turn detected
           return FALSE
   
2. // Step 2: Verify all points in P\Q are inside the hull (O(n*m))
   for each point p in P:
       if p not in Q:
           if not IsInsideOrOnHull(p, Q):
               return FALSE
   
3. return TRUE

// Helper function: Cross product for turn detection
CrossProduct(p0, p1, p2):
    return (p1.x - p0.x) * (p2.y - p0.y) - (p1.y - p0.y) * (p2.x - p0.x)

// Helper function: Check if point is inside or on convex hull
IsInsideOrOnHull(point, Q):
    m = length(Q)
    for i = 0 to m-1:
        p1 = Q[i]
        p2 = Q[(i+1) mod m]
        
        // Check if point is on the right side (outside) of edge p1->p2
        cross = (p2.x - p1.x) * (point.y - p1.y) - (p2.y - p1.y) * (point.x - p1.x)
        if cross > 0:  // Point is outside
            return FALSE
    
    return TRUE
```

### Mermaid Visualization

```mermaid
graph TD
    A[Start: P and Q given] --> B[Step 1: Check Q forms convex polygon]
    B --> C{All turns counter-clockwise?}
    C -->|No| D[Return FALSE]
    C -->|Yes| E[Step 2: Check all points in P\Q]
    E --> F[For each point p in P\Q]
    F --> G{p inside or on hull Q?}
    G -->|No| D
    G -->|Yes| H{More points?}
    H -->|Yes| F
    H -->|No| I[Return TRUE]
    
    style D fill:#ffcccc
    style I fill:#ccffcc
```

### Correctness Proof

**Claim:** The algorithm correctly determines if Q forms the convex hull of P.

**Proof:**

**Part 1 - Necessity (If Q is convex hull, algorithm returns TRUE):**

If Q is the convex hull of P:
- By definition, Q forms a convex polygon, so all consecutive triplets make left turns (cross product ≥ 0)
- All points in P\Q must be inside or on the boundary of Q
- Therefore, both checks pass and algorithm returns TRUE ✓

**Part 2 - Sufficiency (If algorithm returns TRUE, Q is convex hull):**

If the algorithm returns TRUE:
- Step 1 passed: Q forms a convex polygon (all turns are CCW)
- Step 2 passed: All points in P\Q are inside or on Q
- By definition of convex hull: Q is the smallest convex set containing P
- Since Q ⊆ P, Q is convex, and contains all points of P, Q must be the convex hull ✓

**Corner Cases Handled:**
1. Collinear points: Cross product = 0 is allowed (points on hull boundary)
2. Empty P\Q: If Q = P, only convexity check is needed
3. Degenerate cases: Less than 3 points (separate validation needed)

### Time Complexity Analysis

**Step 1: Convexity Check**
- Iterate through m vertices of Q
- Each iteration: constant time cross product calculation O(1)
- **Total: O(m)**

**Step 2: Interior Point Check**
- For each point in P\Q: n - m points (worst case n points)
- For each point: check against all m edges of Q
- Each edge check: constant time cross product O(1)
- **Total: O((n-m) × m) = O(n×m)**

**Overall Time Complexity: O(n×m)**

Where:
- n = |P| (total number of points)
- m = |Q| (number of hull vertices)

**Space Complexity: O(1)** (only constant extra space for variables)

### Optimization

For better practical performance, we can use:

1. **Point-in-polygon test optimization:**
   - Use ray casting algorithm: O(m) per point
   - Binary search on sorted angles: O(log m) per point for convex polygons

2. **Optimized algorithm with O(n log m):**

```
OptimizedVerifyConvexHull(P, Q):
1. Check convexity of Q: O(m)
2. Preprocess Q for binary search on angles: O(m)
3. For each p in P\Q:
       Use binary search to find wedge containing p: O(log m)
       Check if p is inside that wedge: O(1)
   Total: O((n-m) log m) = O(n log m)

Overall: O(m + n log m) = O(n log m)
```

### Implementation in C

```c
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

// Cross product of vectors (p1-p0) and (p2-p0)
double cross_product(Point p0, Point p1, Point p2) {
    return (p1.x - p0.x) * (p2.y - p0.y) - (p1.y - p0.y) * (p2.x - p0.x);
}

// Check if point is inside or on convex hull Q
bool is_inside_or_on_hull(Point p, Point Q[], int m) {
    for (int i = 0; i < m; i++) {
        Point p1 = Q[i];
        Point p2 = Q[(i + 1) % m];
        
        // Check if p is on the right side (outside) of edge p1->p2
        double cross = (p2.x - p1.x) * (p.y - p1.y) - (p2.y - p1.y) * (p.x - p1.x);
        
        if (cross > 1e-9) {  // Use small epsilon for floating point comparison
            return false;  // Point is outside
        }
    }
    return true;
}

// Check if point is in array Q
bool is_in_Q(Point p, Point Q[], int m) {
    for (int i = 0; i < m; i++) {
        if (fabs(p.x - Q[i].x) < 1e-9 && fabs(p.y - Q[i].y) < 1e-9) {
            return true;
        }
    }
    return false;
}

// Main verification algorithm
bool verify_convex_hull(Point P[], int n, Point Q[], int m) {
    printf("=== Convex Hull Verification ===\n\n");
    
    // Step 1: Check if Q forms a convex polygon
    printf("Step 1: Checking if Q forms a convex polygon...\n");
    for (int i = 0; i < m; i++) {
        Point p0 = Q[i];
        Point p1 = Q[(i + 1) % m];
        Point p2 = Q[(i + 2) % m];
        
        double cross = cross_product(p0, p1, p2);
        
        printf("  Vertices (%d,%d,%d): cross product = %.2f ", 
               i, (i+1)%m, (i+2)%m, cross);
        
        if (cross < -1e-9) {  // Clockwise turn (with epsilon for floating point)
            printf("-> CLOCKWISE TURN DETECTED!\n");
            printf("Q does not form a convex polygon.\n");
            return false;
        }
        printf("-> OK (counter-clockwise or collinear)\n");
    }
    printf("Q forms a convex polygon ✓\n\n");
    
    // Step 2: Check if all points in P\Q are inside or on the hull
    printf("Step 2: Checking if all points in P\\Q are inside hull...\n");
    int points_checked = 0;
    for (int i = 0; i < n; i++) {
        if (!is_in_Q(P[i], Q, m)) {
            points_checked++;
            printf("  Checking point (%.1f, %.1f): ", P[i].x, P[i].y);
            
            if (!is_inside_or_on_hull(P[i], Q, m)) {
                printf("OUTSIDE hull!\n");
                printf("Point (%.1f, %.1f) is outside the hull Q.\n", P[i].x, P[i].y);
                return false;
            }
            printf("inside ✓\n");
        }
    }
    printf("All %d points in P\\Q are inside or on hull ✓\n\n", points_checked);
    
    printf("=== RESULT: Q forms the convex hull of P ===\n");
    return true;
}

// Example usage
int main() {
    // Example 1: Valid convex hull
    Point P1[] = {{0,0}, {1,0}, {2,0}, {0,1}, {1,1}, {0,2}, {2,2}};
    Point Q1[] = {{0,0}, {2,0}, {2,2}, {0,2}};  // Square hull
    int n1 = 7, m1 = 4;
    
    printf("EXAMPLE 1:\n");
    printf("P has %d points, Q has %d points\n\n", n1, m1);
    bool result1 = verify_convex_hull(P1, n1, Q1, m1);
    printf("\nResult: %s\n", result1 ? "TRUE" : "FALSE");
    
    printf("\n" "========================================\n\n");
    
    // Example 2: Invalid - missing hull vertex
    Point P2[] = {{0,0}, {1,0}, {2,0}, {0,1}, {1,1}, {0,2}, {2,2}};
    Point Q2[] = {{0,0}, {2,0}, {2,2}};  // Missing (0,2)
    int n2 = 7, m2 = 3;
    
    printf("EXAMPLE 2:\n");
    printf("P has %d points, Q has %d points\n\n", n2, m2);
    bool result2 = verify_convex_hull(P2, n2, Q2, m2);
    printf("\nResult: %s\n", result2 ? "TRUE" : "FALSE");
    
    return 0;
}
```

### Mathematical Derivation

**Cross Product Formula:**

For three points p₀=(x₀,y₀), p₁=(x₁,y₁), p₂=(x₂,y₂):

Cross product = (p₁ - p₀) × (p₂ - p₀)
              = (x₁ - x₀)(y₂ - y₀) - (y₁ - y₀)(x₂ - x₀)

**Geometric Interpretation:**
- Cross product > 0: Counter-clockwise turn (left turn)
- Cross product = 0: Collinear points
- Cross product < 0: Clockwise turn (right turn)

**Point-in-Polygon Test:**

For a convex polygon, a point p is inside if and only if it lies on the left side (or on) all edges when traversing the boundary counter-clockwise.

For edge from p₁ to p₂, point p is on the left side if:
(p₂ - p₁) × (p - p₁) ≤ 0

### References

1. **Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009).** *Introduction to Algorithms* (3rd ed.). MIT Press.
   - Chapter 33: Computational Geometry
   - Section 33.3: Finding the convex hull
   - Pages 1029-1043

2. **de Berg, M., Cheong, O., van Kreveld, M., & Overmars, M. (2008).** *Computational Geometry: Algorithms and Applications* (3rd ed.). Springer.
   - Chapter 1: Computational Geometry - Introduction
   - Chapter 3: Polygon Triangulation
   - Point location in convex polygons

3. **Preparata, F. P., & Shamos, M. I. (1985).** *Computational Geometry: An Introduction*. Springer-Verlag.
   - Chapter 3: Convex Hulls

4. **Online Resources:**
   - GeeksforGeeks: "Convex Hull" - https://www.geeksforgeeks.org/convex-hull-set-1-jarviss-algorithm-or-wrapping/
   - Wikipedia: "Convex Hull Algorithms" - Comprehensive overview of various algorithms

---

---

## Question 2: Drone Charging Station Scheduling (Weighted Interval Scheduling)

**Problem Statement:** A company operates a drone charging station in a given airspace to support surveillance drones. Each drone operates independently and requests a specific charging time window, based on its flight hours and battery usage. Additionally, each drone offers a rental fee to the company for using the mobile charger, depending on the criticality of its mission. However, the company has only one airborne recharging unit, which can serve only one drone at a time. Design an efficient algorithm to help the company schedule drone recharging operations to maximize the total rental income, under the constraint that no two drones can be charged simultaneously.

### Problem Analysis

This is a **Weighted Interval Scheduling Problem**, which is a classic dynamic programming problem.

**Given:**
- n drones, each with:
  - Start time: sᵢ
  - Finish time: fᵢ  
  - Rental fee (weight): wᵢ

**Goal:** Select a subset of non-overlapping intervals with maximum total weight.

**Key Insight:** Unlike unweighted interval scheduling (where greedy works), adding weights requires dynamic programming because:
- Greedy by earliest finish time ignores weights
- Greedy by highest weight ignores conflicts
- Need to consider all possibilities

### Algorithm: Dynamic Programming Solution

```
Algorithm: MaximizeRentalIncome(drones)
Input: Array of n drones, each with (start, finish, weight)
Output: Maximum rental income and selected drones

1. // Sort drones by finish time
   Sort drones by finish time in non-decreasing order
   Let sorted drones be d₁, d₂, ..., dₙ

2. // Compute p(j) for each drone j
   // p(j) = latest drone i < j that doesn't overlap with j
   for j = 1 to n:
       p[j] = FindLatestNonOverlapping(j)

3. // Dynamic Programming: Compute M[j]
   // M[j] = maximum income using drones 1..j
   M[0] = 0  // Base case: no drones
   
   for j = 1 to n:
       include_j = drones[j].weight + M[p[j]]
       exclude_j = M[j-1]
       M[j] = max(include_j, exclude_j)

4. // Reconstruct solution
   solution = []
   j = n
   while j > 0:
       if drones[j].weight + M[p[j]] > M[j-1]:
           solution.add(drones[j])
           j = p[j]
       else:
           j = j - 1
   
   return M[n], reverse(solution)

// Helper function
FindLatestNonOverlapping(j):
    // Find largest i < j where drones[i].finish ≤ drones[j].start
    // Can use binary search for O(log n) complexity
    for i = j-1 down to 1:
        if drones[i].finish ≤ drones[j].start:
            return i
    return 0  // No compatible drone found
```

### Mermaid Diagram: Algorithm Flow

```mermaid
graph TD
    A[Start: n drones with start, finish, weight] --> B[Sort drones by finish time]
    B --> C[Compute p array: latest compatible drone]
    C --> D[Initialize DP table M with M0=0]
    D --> E[For each drone j from 1 to n]
    E --> F[Compute include_j = weight_j + Mp_j]
    F --> G[Compute exclude_j = M_j-1]
    G --> H[M_j = max of include_j, exclude_j]
    H --> I{More drones?}
    I -->|Yes| E
    I -->|No| J[Reconstruct solution from DP table]
    J --> K[Return maximum income Mn and selected drones]
    
    style K fill:#ccffcc
```

### Recurrence Relation

**Define:**
- M[j] = maximum rental income using drones {1, 2, ..., j}
- p(j) = index of latest drone that doesn't overlap with drone j

**Recurrence:**
```
M[0] = 0  (base case: no drones)

M[j] = max {
    wⱼ + M[p(j)],    // Include drone j
    M[j-1]           // Exclude drone j
}
```

**Intuition:**
- **Include drone j:** Get weight wⱼ + best solution up to p(j)
- **Exclude drone j:** Get best solution up to j-1
- Take the maximum of both choices

### Example Trace

**Input Drones:**
```
Drone | Start | Finish | Weight (fee)
------|-------|--------|-------------
  D1  |   1   |   4    |    5
  D2  |   3   |   5    |    6
  D3  |   0   |   6    |    8
  D4  |   5   |   7    |    4
  D5  |   8   |   9    |    2
  D6  |   5   |   9    |   11
```

**Step 1: Sort by finish time**
```
Index | Drone | Start | Finish | Weight
------|-------|-------|--------|-------
  1   |  D1   |   1   |   4    |   5
  2   |  D2   |   3   |   5    |   6
  3   |  D3   |   0   |   6    |   8
  4   |  D4   |   5   |   7    |   4
  5   |  D5   |   8   |   9    |   2
  6   |  D6   |   5   |   9    |  11
```

**Step 2: Compute p(j)**
```
j | p(j) | Explanation
--|------|------------
1 |  0   | No compatible drone before D1
2 |  0   | D1 overlaps (finish=4, start=3)
3 |  0   | D1,D2 overlap with D3
4 |  2   | D2 ends at 5, D4 starts at 5 (compatible)
5 |  4   | D4 ends at 7, D5 starts at 8 (compatible)
6 |  2   | D2 ends at 5, D6 starts at 5 (compatible)
```

**Step 3: Compute M[j]**
```
j | Include j             | Exclude j | M[j] | Decision
--|----------------------|-----------|------|----------
0 |         -             |     -     |  0   | Base case
1 | 5 + M[0] = 5         | M[0] = 0  |  5   | Include D1
2 | 6 + M[0] = 6         | M[1] = 5  |  6   | Include D2
3 | 8 + M[0] = 8         | M[2] = 6  |  8   | Include D3
4 | 4 + M[2] = 10        | M[3] = 8  | 10   | Include D4
5 | 2 + M[4] = 12        | M[4] = 10 | 12   | Include D5
6 | 11 + M[2] = 17       | M[5] = 12 | 17   | Include D6
```

**Step 4: Reconstruct solution**
```
Start at j = 6:
  - M[6] = 17, Include gives 11 + 6 = 17 > M[5] = 12
  - Select D6, go to j = p[6] = 2

At j = 2:
  - M[2] = 6, Include gives 6 + 0 = 6 > M[1] = 5
  - Select D2, go to j = p[2] = 0

At j = 0: Stop

Solution: D2, D6 (in chronological order)
Maximum income: 17
```

### Visualization: Timeline

```mermaid
gantt
    title Drone Charging Schedule - Optimal Solution
    dateFormat  X
    axisFormat %s
    
    section All Drones
    D1 w5   :1, 4
    D2 w6   :3, 5
    D3 w8   :0, 6
    D4 w4   :5, 7
    D5 w2   :8, 9
    D6 w11  :5, 9
    
    section Optimal Selection
    D2 Selected :crit, 3, 5
    D6 Selected :crit, 5, 9
```

### Complete C Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int id;
    int start;
    int finish;
    int weight;  // Rental fee
} Drone;

// Comparison function for sorting by finish time
int compare_by_finish(const void* a, const void* b) {
    Drone* d1 = (Drone*)a;
    Drone* d2 = (Drone*)b;
    return d1->finish - d2->finish;
}

// Binary search to find p(j) - latest non-overlapping drone
int find_latest_compatible(Drone drones[], int j) {
    // Linear search version - O(j)
    for (int i = j - 1; i >= 0; i--) {
        if (drones[i].finish <= drones[j].start) {
            return i;
        }
    }
    return -1;  // No compatible drone
}

// Binary search version - O(log j)
int find_latest_compatible_binary(Drone drones[], int j) {
    int low = 0, high = j - 1;
    int result = -1;
    
    while (low <= high) {
        int mid = (low + high) / 2;
        if (drones[mid].finish <= drones[j].start) {
            result = mid;
            low = mid + 1;  // Try to find a later compatible drone
        } else {
            high = mid - 1;
        }
    }
    
    return result;
}

// Main DP algorithm
int maximize_rental_income(Drone drones[], int n, int** selected_drones) {
    printf("=== Drone Charging Scheduling - Weighted Interval Scheduling ===\n\n");
    
    // Step 1: Sort by finish time
    qsort(drones, n, sizeof(Drone), compare_by_finish);
    
    printf("Step 1: Drones sorted by finish time:\n");
    printf("Index  ID  Start  Finish  Weight\n");
    printf("-----  --  -----  ------  ------\n");
    for (int i = 0; i < n; i++) {
        printf("  %d    D%d    %d      %d       %d\n", 
               i, drones[i].id, drones[i].start, drones[i].finish, drones[i].weight);
    }
    printf("\n");
    
    // Step 2: Compute p(j) for each drone
    int* p = (int*)malloc(n * sizeof(int));
    printf("Step 2: Computing p(j) - latest compatible drone:\n");
    printf("j  p(j)  Explanation\n");
    printf("-- ----  -----------\n");
    
    for (int j = 0; j < n; j++) {
        p[j] = find_latest_compatible_binary(drones, j);
        printf("%d   %d   ", j, p[j]);
        if (p[j] == -1) {
            printf("No compatible drone before D%d\n", drones[j].id);
        } else {
            printf("D%d (finish=%d) compatible with D%d (start=%d)\n",
                   drones[p[j]].id, drones[p[j]].finish, 
                   drones[j].id, drones[j].start);
        }
    }
    printf("\n");
    
    // Step 3: Dynamic Programming
    int* M = (int*)malloc((n + 1) * sizeof(int));
    M[0] = 0;  // Base case
    
    printf("Step 3: Dynamic Programming computation:\n");
    printf("j  Include j           Exclude j    M[j]  Decision\n");
    printf("-- -------------------  -----------  ----  --------\n");
    printf("0  -                   -            0     Base case\n");
    
    for (int j = 1; j <= n; j++) {
        int include_j = drones[j-1].weight + (p[j-1] >= 0 ? M[p[j-1] + 1] : 0);
        int exclude_j = M[j-1];
        M[j] = (include_j > exclude_j) ? include_j : exclude_j;
        
        printf("%d  %d + M[%d] = %d     M[%d] = %d    %d     %s D%d\n",
               j, drones[j-1].weight, (p[j-1] >= 0 ? p[j-1]+1 : 0), include_j,
               j-1, exclude_j, M[j],
               (include_j > exclude_j) ? "Include" : "Exclude",
               drones[j-1].id);
    }
    printf("\n");
    
    printf("Maximum rental income: %d\n\n", M[n]);
    
    // Step 4: Reconstruct solution
    printf("Step 4: Reconstructing optimal schedule:\n");
    int* temp_selected = (int*)malloc(n * sizeof(int));
    int count = 0;
    int j = n;
    
    while (j > 0) {
        int include_j = drones[j-1].weight + (p[j-1] >= 0 ? M[p[j-1] + 1] : 0);
        int exclude_j = M[j-1];
        
        if (include_j > exclude_j) {
            printf("  At j=%d: Include D%d (weight=%d), move to j=%d\n",
                   j, drones[j-1].id, drones[j-1].weight, (p[j-1] >= 0 ? p[j-1]+1 : 0));
            temp_selected[count++] = j-1;
            j = (p[j-1] >= 0) ? p[j-1] + 1 : 0;
        } else {
            printf("  At j=%d: Exclude D%d, move to j=%d\n",
                   j, drones[j-1].id, j-1);
            j = j - 1;
        }
    }
    
    // Reverse the selection (we built it backwards)
    *selected_drones = (int*)malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) {
        (*selected_drones)[i] = temp_selected[count - 1 - i];
    }
    
    printf("\nOptimal schedule (in chronological order):\n");
    printf("Drone  Start  Finish  Weight\n");
    printf("-----  -----  ------  ------\n");
    int total = 0;
    for (int i = 0; i < count; i++) {
        int idx = (*selected_drones)[i];
        printf(" D%d     %d      %d       %d\n",
               drones[idx].id, drones[idx].start, 
               drones[idx].finish, drones[idx].weight);
        total += drones[idx].weight;
    }
    printf("\nTotal income: %d\n", total);
    
    free(temp_selected);
    free(p);
    free(M);
    
    return count;
}

// Example with multiple test cases
int main() {
    // Test case 1
    Drone drones1[] = {
        {1, 1, 4, 5},
        {2, 3, 5, 6},
        {3, 0, 6, 8},
        {4, 5, 7, 4},
        {5, 8, 9, 2},
        {6, 5, 9, 11}
    };
    int n1 = 6;
    
    printf("TEST CASE 1:\n");
    printf("============\n");
    int* selected1;
    int count1 = maximize_rental_income(drones1, n1, &selected1);
    free(selected1);
    
    printf("\n\n");
    
    // Test case 2: Demonstrating why greedy fails
    Drone drones2[] = {
        {1, 0, 1, 1},
        {2, 0, 10, 100},
        {3, 1, 2, 1}
    };
    int n2 = 3;
    
    printf("TEST CASE 2: Why Greedy Fails\n");
    printf("==============================\n");
    printf("Greedy (earliest finish): D1 + D3 = weight 2\n");
    printf("Optimal (DP): D2 = weight 100\n\n");
    
    int* selected2;
    int count2 = maximize_rental_income(drones2, n2, &selected2);
    free(selected2);
    
    return 0;
}
```

### Time Complexity Analysis

**Step 1: Sorting**
- Sort n drones by finish time: **O(n log n)**

**Step 2: Computing p(j)**
- For each of n drones:
  - Linear search: O(j) → Total: O(n²)
  - **Binary search: O(log j) → Total: O(n log n)**

**Step 3: DP computation**
- Fill n entries in M array
- Each entry: constant time O(1)
- **Total: O(n)**

**Step 4: Reconstruction**
- Trace back through at most n decisions
- **Total: O(n)**

**Overall Time Complexity:**
- With binary search: **O(n log n) + O(n log n) + O(n) + O(n) = O(n log n)**
- With linear search: O(n log n) + O(n²) + O(n) + O(n) = O(n²)

**Space Complexity: O(n)**
- p array: O(n)
- M array: O(n)
- Solution array: O(n)

### Correctness Proof

**Theorem:** The dynamic programming algorithm produces an optimal schedule with maximum rental income.

**Proof by Induction:**

**Base Case:** M[0] = 0 is correct (no drones, no income).

**Inductive Step:** Assume M[k] is optimal for all k < j. Prove M[j] is optimal.

For drone j, there are two cases:
1. **Drone j is in optimal solution:**
   - Cannot use any drone that overlaps with j
   - Can use optimal solution for drones up to p(j)
   - Income = wⱼ + M[p(j)]

2. **Drone j is not in optimal solution:**
   - Use optimal solution for drones up to j-1
   - Income = M[j-1]

By inductive hypothesis, both M[p(j)] and M[j-1] are optimal.

Therefore, M[j] = max(wⱼ + M[p(j)], M[j-1]) is optimal. ∎

**Optimal Substructure Property:**
An optimal solution to problem size j contains optimal solutions to smaller subproblems.

**Overlapping Subproblems:**
Subproblems M[k] are reused multiple times during computation.

### Why Greedy Fails

**Counterexample:**
```
Drone 1: [0, 10], weight = 1
Drone 2: [0,  5], weight = 100
Drone 3: [5, 10], weight = 100
```

**Greedy by earliest finish time:**
- Select Drone 2 (finishes at 5)
- Select Drone 3 (finishes at 10)
- Total: 200 ✓ (happens to be optimal here)

**Better counterexample:**
```
Drone 1: [0,  1], weight = 1
Drone 2: [0, 10], weight = 100
Drone 3: [1,  2], weight = 1
```

**Greedy by earliest finish:**
- Select Drone 1 (finishes at 1)
- Select Drone 3 (finishes at 2)
- Total: 2

**Optimal (DP):**
- Select Drone 2
- Total: 100 ✓

**Greedy by highest weight:**
Can also fail when high-weight drone blocks multiple smaller ones whose sum exceeds it.

### References

1. **Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009).** *Introduction to Algorithms* (3rd ed.). MIT Press.
   - Chapter 15: Dynamic Programming
   - Section 15.3: Elements of dynamic programming
   - Pages 359-363 (discusses optimal substructure and overlapping subproblems)

2. **Kleinberg, J., & Tardos, É. (2005).** *Algorithm Design*. Pearson.
   - Chapter 6: Dynamic Programming
   - Section 6.1: Weighted Interval Scheduling
   - Pages 251-260 (detailed treatment of this exact problem)

3. **Dasgupta, S., Papadimitriou, C. H., & Vazirani, U. V. (2008).** *Algorithms*. McGraw-Hill.
   - Chapter 6: Dynamic Programming
   - Pages 170-176

4. **Online Resources:**
   - GeeksforGeeks: "Weighted Job Scheduling" - https://www.geeksforgeeks.org/weighted-job-scheduling/
   - MIT OpenCourseWare: 6.006 Introduction to Algorithms, Lecture on DP

--- 

---

## Question 3: Comparison-Based Sorting Lower Bound

**Problem Statement:** Justify whether True or False. The comparison-based sorting of n elements requires at most O(n) comparisons in the worst case.

### Answer: **FALSE**

This statement is **FALSE**. Comparison-based sorting requires **Ω(n log n)** comparisons in the worst case, not O(n).

### Proof: Decision Tree Lower Bound

**Theorem:** Any comparison-based sorting algorithm requires Ω(n log n) comparisons in the worst case to sort n elements.

### Decision Tree Model

A comparison-based sorting algorithm can be modeled as a **decision tree**:
- **Internal nodes:** Represent comparisons (e.g., "a[i] ≤ a[j]?")
- **Leaves:** Represent possible output permutations
- **Path from root to leaf:** Sequence of comparisons leading to a sorted output

```mermaid
graph TD
    A["Compare a1 vs a2"] -->|"a1 ≤ a2"| B["Compare a2 vs a3"]
    A -->|"a1 > a2"| C["Compare a1 vs a3"]
    B -->|"a2 ≤ a3"| D["Output: a1,a2,a3"]
    B -->|"a2 > a3"| E["Compare a1 vs a3"]
    C -->|"a1 ≤ a3"| F["Output: a2,a1,a3"]
    C -->|"a1 > a3"| G["Compare a2 vs a3"]
    E -->|"a1 ≤ a3"| H["Output: a1,a3,a2"]
    E -->|"a1 > a3"| I["Output: a3,a1,a2"]
    G -->|"a2 ≤ a3"| J["Output: a2,a3,a1"]
    G -->|"a2 > a3"| K["Output: a3,a2,a1"]
    
    style D fill:#ccffcc
    style F fill:#ccffcc
    style H fill:#ccffcc
    style I fill:#ccffcc
    style J fill:#ccffcc
    style K fill:#ccffcc
```

*Figure: Decision tree for sorting 3 elements. Note: 6 = 3! leaves*

### Mathematical Proof

**Step 1: Count the number of possible outcomes**

For n distinct elements, there are **n!** possible permutations (each is a potential sorted output).

**Step 2: Tree structure**

- The decision tree must have **at least n! leaves** (one for each possible permutation)
- Each comparison has 2 outcomes (true/false), so it's a binary tree
- The tree height h = maximum number of comparisons in worst case

**Step 3: Bound on tree height**

For a binary tree with L leaves:
- Maximum leaves at height h: 2^h
- We need: 2^h ≥ L

For our sorting tree:
```
2^h ≥ n!
```

Taking logarithm (base 2) of both sides:
```
h ≥ log₂(n!)
```

**Step 4: Use Stirling's Approximation**

Stirling's approximation: n! ≈ (n/e)^n × √(2πn)

More precisely, we can use:
```
log₂(n!) = log₂(1) + log₂(2) + ... + log₂(n)
         = Σ(i=1 to n) log₂(i)
         ≥ Σ(i=n/2 to n) log₂(i)    [taking last half of terms]
         ≥ Σ(i=n/2 to n) log₂(n/2)   [each term ≥ log₂(n/2)]
         = (n/2) × log₂(n/2)
         = (n/2) × (log₂(n) - 1)
         = (n log₂(n))/2 - n/2
         = Ω(n log n)
```

**Conclusion:**
```
Worst-case comparisons h ≥ log₂(n!) = Ω(n log n)
```

Therefore, **any comparison-based sorting algorithm requires Ω(n log n) comparisons** in the worst case.

### Alternative Proof Using Stirling's Formula

Using Stirling's approximation directly:

```
n! ≈ (n/e)^n × √(2πn)

log₂(n!) = log₂[(n/e)^n × √(2πn)]
         = log₂((n/e)^n) + log₂(√(2πn))
         = n log₂(n/e) + (1/2)log₂(2πn)
         = n[log₂(n) - log₂(e)] + (1/2)log₂(2πn)
         = n log₂(n) - n log₂(e) + (1/2)log₂(2πn)
```

Since log₂(e) ≈ 1.443 and (1/2)log₂(2πn) = o(n log n):

```
log₂(n!) = n log₂(n) - 1.443n + O(log n)
         = Θ(n log n)
```

### Information-Theoretic Argument

**Information Theory Perspective:**

To distinguish among n! possible outcomes, we need at least log₂(n!) bits of information.

Each comparison provides **at most 1 bit of information** (yes/no answer).

Therefore, minimum comparisons needed ≥ log₂(n!) = Ω(n log n).

### Why O(n) is Impossible for Comparison-Based Sorting

**Proof by Contradiction:**

Assume a comparison-based algorithm sorts n elements in O(n) comparisons.

Then for large n:
- Comparisons ≤ c × n for some constant c
- Decision tree height h ≤ cn
- Number of leaves ≤ 2^(cn)

But we need n! leaves:
```
n! ≤ 2^(cn)

Taking log:
log₂(n!) ≤ cn
n log₂(n) - Θ(n) ≤ cn    [using Stirling's]
```

For large n, n log₂(n) grows much faster than cn, leading to a contradiction. ✗

**Numerical Example (n=100):**
```
n! = 100! ≈ 9.33 × 10^157
log₂(100!) ≈ 525 comparisons minimum

If O(n) were possible:
100 comparisons → 2^100 ≈ 1.27 × 10^30 distinguishable outcomes

But 10^30 << 10^157 → Cannot distinguish all permutations!
```

### Exceptions: Non-Comparison-Based Algorithms

The Ω(n log n) lower bound applies **only to comparison-based sorting**. 

Algorithms that can achieve O(n) or better:
1. **Counting Sort:** O(n + k) when elements are in range [0, k]
2. **Radix Sort:** O(d(n + b)) for d-digit numbers in base b
3. **Bucket Sort:** O(n) average case for uniform distribution

These work because they use **additional information** about the input (e.g., range of values, digit structure) beyond just comparisons.

### Comparison of Sorting Algorithms

```mermaid
graph LR
    A[Sorting Algorithms] --> B[Comparison-Based]
    A --> C[Non-Comparison-Based]
    
    B --> D[Lower Bound: Ω n log n]
    B --> E[Examples: QuickSort, MergeSort, HeapSort]
    
    C --> F[Can achieve O n]
    C --> G[Examples: Counting, Radix, Bucket]
    
    style D fill:#ffcccc
    style F fill:#ccffcc
```

### Practical Implications

| Algorithm | Type | Worst Case | Best Case | Notes |
|-----------|------|------------|-----------|-------|
| **MergeSort** | Comparison | Θ(n log n) | Θ(n log n) | Optimal, stable |
| **HeapSort** | Comparison | Θ(n log n) | Θ(n log n) | Optimal, in-place |
| **QuickSort** | Comparison | O(n²) | Θ(n log n) | Avg Θ(n log n), practical |
| **Counting Sort** | Non-comparison | O(n + k) | O(n + k) | When k = O(n) |
| **Radix Sort** | Non-comparison | O(dn) | O(dn) | Fixed-width integers |

### Complete Mathematical Derivation

**Detailed Stirling's Calculation:**

```
log₂(n!) = Σ(i=1 to n) log₂(i)

Split sum into two halves:
= Σ(i=1 to n/2) log₂(i) + Σ(i=n/2+1 to n) log₂(i)

Lower bound (using only second half):
≥ Σ(i=n/2+1 to n) log₂(i)
≥ Σ(i=n/2+1 to n) log₂(n/2)    [since i ≥ n/2]
= (n - n/2) × log₂(n/2)
= (n/2) × log₂(n/2)
= (n/2) × [log₂(n) - log₂(2)]
= (n/2) × [log₂(n) - 1]
= (n log₂(n))/2 - n/2

For large n, dominant term is (n log₂(n))/2:
log₂(n!) = Ω(n log n)

Upper bound (using integral approximation):
log₂(n!) = Σ(i=1 to n) log₂(i)
         ≤ ∫₁ⁿ log₂(x) dx + log₂(n)
         = [x log₂(x) - x log₂(e)]₁ⁿ + log₂(n)
         = n log₂(n) - n log₂(e) + log₂(n)
         = O(n log n)

Therefore: log₂(n!) = Θ(n log n)
```

### C Implementation: Counting Comparisons

```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int comparison_count = 0;

// Modified comparison that counts
int compare_and_count(int a, int b) {
    comparison_count++;
    return (a <= b) ? -1 : 1;
}

// Merge sort with comparison counting
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    int* L = (int*)malloc(n1 * sizeof(int));
    int* R = (int*)malloc(n2 * sizeof(int));
    
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        comparison_count++;  // Count comparison
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    
    free(L);
    free(R);
}

void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Calculate theoretical minimum
double theoretical_minimum(int n) {
    double log_factorial = 0;
    for (int i = 2; i <= n; i++) {
        log_factorial += log2(i);
    }
    return log_factorial;
}

// Demonstrate lower bound
void demonstrate_lower_bound() {
    printf("=== Comparison-Based Sorting Lower Bound ===\n\n");
    
    printf("Theoretical minimum comparisons (log₂(n!)):\n");
    printf("n\tn!\t\tlog₂(n!)\tn log₂(n)\n");
    printf("--\t--\t\t--------\t---------\n");
    
    int sizes[] = {5, 10, 20, 50, 100};
    for (int i = 0; i < 5; i++) {
        int n = sizes[i];
        double min_comp = theoretical_minimum(n);
        double n_logn = n * log2(n);
        
        printf("%d\t", n);
        if (n <= 20) {
            long long factorial = 1;
            for (int j = 2; j <= n; j++) factorial *= j;
            printf("%lld\t\t", factorial);
        } else {
            printf("~10^%d\t", (int)(n * log10(n) - n * log10(M_E)));
        }
        printf("%.1f\t\t%.1f\n", min_comp, n_logn);
    }
    
    printf("\n=== Actual Sorting Performance ===\n\n");
    
    for (int i = 0; i < 3; i++) {
        int n = sizes[i];
        int* arr = (int*)malloc(n * sizeof(int));
        
        // Random array
        for (int j = 0; j < n; j++) arr[j] = rand() % 100;
        
        comparison_count = 0;
        merge_sort(arr, 0, n - 1);
        
        double min_comp = theoretical_minimum(n);
        printf("n=%d: Used %d comparisons (minimum: %.1f, ratio: %.2f)\n",
               n, comparison_count, min_comp, comparison_count / min_comp);
        
        free(arr);
    }
    
    printf("\n=== Why O(n) is Impossible ===\n");
    printf("For n=100:\n");
    printf("  n! = 100! ≈ 9.3 × 10^157\n");
    printf("  Need to distinguish 10^157 permutations\n");
    printf("  With 100 comparisons: 2^100 ≈ 1.3 × 10^30 outcomes\n");
    printf("  10^30 << 10^157 → IMPOSSIBLE!\n");
}

int main() {
    demonstrate_lower_bound();
    return 0;
}
```

### Summary

**Question:** Is O(n) sufficient for comparison-based sorting?

**Answer:** **NO - FALSE**

**Reason:** 
1. Must distinguish n! permutations
2. Each comparison gives 1 bit of information
3. Need log₂(n!) = Θ(n log n) bits
4. Therefore Ω(n log n) comparisons required

**Key Insight:** This is a **fundamental limit** of the comparison model, not a limitation of current algorithms. No comparison-based algorithm can do better than Θ(n log n) in the worst case.

### References

1. **Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009).** *Introduction to Algorithms* (3rd ed.). MIT Press.
   - Chapter 8: Sorting in Linear Time
   - Section 8.1: Lower bounds for sorting
   - Pages 191-193 (decision tree proof)

2. **Knuth, D. E. (1998).** *The Art of Computer Programming, Volume 3: Sorting and Searching* (2nd ed.). Addison-Wesley.
   - Section 5.3: Optimum Sorting
   - Pages 180-185 (information-theoretic lower bound)

3. **Sedgewick, R., & Wayne, K. (2011).** *Algorithms* (4th ed.). Addison-Wesley.
   - Chapter 2: Sorting
   - Section 2.2: Mergesort (discusses lower bound)

4. **Online Resources:**
   - MIT OpenCourseWare 6.006: Lecture on Lower Bounds
   - Khan Academy: "Analysis of merge sort" - includes lower bound discussion
   - Wikipedia: "Comparison sort" - comprehensive treatment

---

---

## Question 4: Disjoint Set with O(1) FIND

**Problem Statement:** Write an algorithm to implement the disjoint set data structure where FIND operation takes O(1) time. Analyze the time complexity of UNION operation in your algorithm.

### Solution Overview

To achieve **O(1) FIND** operation, we must store the representative (root) of each set directly with each element. This requires updating all elements when performing UNION operations.

### Trade-off Analysis

Standard Union-Find implementations:
- **Union by rank + Path compression:** FIND ≈ O(α(n)), UNION ≈ O(α(n))
- **O(1) FIND version:** FIND = O(1), UNION = O(n) worst case

Where α(n) is the inverse Ackermann function (effectively constant for all practical n).

### Data Structure

```c
typedef struct {
    int* parent;      // parent[i] = representative of element i's set
    int* set_size;    // set_size[i] = size of set with representative i
    int** members;    // members[i] = array of elements in set i
    int* member_count; // member_count[i] = number of elements in set i
    int n;            // Total number of elements
} DisjointSet;
```

### Algorithm

```
Algorithm: DisjointSet with O(1) FIND

// Initialize n disjoint sets
MAKE-SET(n):
    parent = new array[0..n-1]
    set_size = new array[0..n-1]
    members = new array of lists[0..n-1]
    
    for i = 0 to n-1:
        parent[i] = i           // Each element is its own representative
        set_size[i] = 1         // Each set has size 1
        members[i] = {i}        // Each set contains only itself
    
    return DisjointSet(parent, set_size, members, n)

// Find representative of element x - O(1)
FIND(x):
    return parent[x]            // Direct lookup!

// Union of sets containing x and y - O(n) worst case
UNION(x, y):
    root_x = FIND(x)            // O(1)
    root_y = FIND(y)            // O(1)
    
    if root_x == root_y:        // Already in same set
        return
    
    // Union by size: merge smaller set into larger
    if set_size[root_x] < set_size[root_y]:
        swap(root_x, root_y)
    
    // Update all elements in smaller set (root_y)
    for each element e in members[root_y]:
        parent[e] = root_x      // Point to new representative
    
    // Merge member lists
    members[root_x] = members[root_x] ∪ members[root_y]
    
    // Update set size
    set_size[root_x] += set_size[root_y]
    set_size[root_y] = 0
    
    // Clear smaller set
    members[root_y] = {}
```

### Mermaid Visualization

```mermaid
graph TD
    A[UNION Operation] --> B[Find representatives O1]
    B --> C{Same set?}
    C -->|Yes| D[Return - already connected]
    C -->|No| E[Choose larger set as new root]
    E --> F[Update ALL elements in smaller set]
    F --> G[Update parent pointers]
    G --> H[Merge member lists]
    H --> I[Update sizes]
    
    style B fill:#ccffcc
    style F fill:#ffcccc
    
    J[FIND Operation] --> K[Return parent x - O1]
    style K fill:#ccffcc
```

### Example Trace

**Initial State: 8 elements {0, 1, 2, 3, 4, 5, 6, 7}**

```
Element:  0  1  2  3  4  5  6  7
Parent:   0  1  2  3  4  5  6  7
Size:     1  1  1  1  1  1  1  1
```

**Operation 1: UNION(0, 1)**
```
Find root of 0: 0 (size 1)
Find root of 1: 1 (size 1)
Same size → merge 1 into 0
Update parent[1] = 0

Element:  0  1  2  3  4  5  6  7
Parent:   0  0  2  3  4  5  6  7
Size:     2  0  1  1  1  1  1  1
Members[0]: {0, 1}
```

**Operation 2: UNION(2, 3)**
```
Find root of 2: 2 (size 1)
Find root of 3: 3 (size 1)
Merge 3 into 2
Update parent[3] = 2

Element:  0  1  2  3  4  5  6  7
Parent:   0  0  2  2  4  5  6  7
Size:     2  0  2  0  1  1  1  1
Members[2]: {2, 3}
```

**Operation 3: UNION(0, 2)**
```
Find root of 0: 0 (size 2)
Find root of 2: 2 (size 2)
Same size → merge 2 into 0
Update parent[2] = 0
Update parent[3] = 0  ← Must update all elements in set!

Element:  0  1  2  3  4  5  6  7
Parent:   0  0  0  0  4  5  6  7
Size:     4  0  0  0  1  1  1  1
Members[0]: {0, 1, 2, 3}
```

**Operation 4: FIND(3)**
```
Return parent[3] = 0  ← O(1) direct lookup!
```

### Complete C Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int* parent;          // parent[i] = representative of element i
    int* set_size;        // set_size[i] = size of set with rep i
    int** members;        // members[i] = list of elements in set i
    int* member_capacity; // capacity of members[i] array
    int* member_count;    // number of elements in members[i]
    int n;                // total number of elements
} DisjointSet;

// Initialize disjoint set with n elements
DisjointSet* make_set(int n) {
    DisjointSet* ds = (DisjointSet*)malloc(sizeof(DisjointSet));
    ds->n = n;
    
    ds->parent = (int*)malloc(n * sizeof(int));
    ds->set_size = (int*)malloc(n * sizeof(int));
    ds->members = (int**)malloc(n * sizeof(int*));
    ds->member_capacity = (int*)malloc(n * sizeof(int));
    ds->member_count = (int*)malloc(n * sizeof(int));
    
    for (int i = 0; i < n; i++) {
        ds->parent[i] = i;
        ds->set_size[i] = 1;
        
        // Each set initially contains only itself
        ds->members[i] = (int*)malloc(n * sizeof(int)); // Max capacity
        ds->members[i][0] = i;
        ds->member_capacity[i] = n;
        ds->member_count[i] = 1;
    }
    
    printf("Initialized %d disjoint sets\n", n);
    return ds;
}

// Find representative - O(1)
int find(DisjointSet* ds, int x) {
    if (x < 0 || x >= ds->n) {
        printf("Error: Invalid element %d\n", x);
        return -1;
    }
    return ds->parent[x];  // Direct lookup!
}

// Union by size - O(m) where m is size of smaller set
void union_sets(DisjointSet* ds, int x, int y) {
    int root_x = find(ds, x);
    int root_y = find(ds, y);
    
    printf("\n=== UNION(%d, %d) ===\n", x, y);
    printf("Root of %d: %d (size %d)\n", x, root_x, ds->set_size[root_x]);
    printf("Root of %d: %d (size %d)\n", y, root_y, ds->set_size[root_y]);
    
    if (root_x == root_y) {
        printf("Already in same set!\n");
        return;
    }
    
    // Union by size: make root of larger set the new root
    if (ds->set_size[root_x] < ds->set_size[root_y]) {
        int temp = root_x;
        root_x = root_y;
        root_y = temp;
    }
    
    printf("Merging set %d into set %d\n", root_y, root_x);
    printf("Updating %d elements...\n", ds->member_count[root_y]);
    
    int updates = 0;
    // Update all elements in smaller set
    for (int i = 0; i < ds->member_count[root_y]; i++) {
        int element = ds->members[root_y][i];
        ds->parent[element] = root_x;
        updates++;
        printf("  parent[%d] = %d\n", element, root_x);
    }
    
    // Merge member lists
    int old_count = ds->member_count[root_x];
    for (int i = 0; i < ds->member_count[root_y]; i++) {
        ds->members[root_x][old_count + i] = ds->members[root_y][i];
    }
    
    // Update sizes
    ds->set_size[root_x] += ds->set_size[root_y];
    ds->member_count[root_x] += ds->member_count[root_y];
    ds->set_size[root_y] = 0;
    ds->member_count[root_y] = 0;
    
    printf("Total updates: %d operations\n", updates);
    printf("New size of set %d: %d\n", root_x, ds->set_size[root_x]);
}

// Print current state
void print_state(DisjointSet* ds) {
    printf("\n=== Current State ===\n");
    printf("Element: ");
    for (int i = 0; i < ds->n; i++) printf("%2d ", i);
    printf("\nParent:  ");
    for (int i = 0; i < ds->n; i++) printf("%2d ", ds->parent[i]);
    printf("\nSize:    ");
    for (int i = 0; i < ds->n; i++) printf("%2d ", ds->set_size[i]);
    printf("\n\nSets:\n");
    
    for (int i = 0; i < ds->n; i++) {
        if (ds->set_size[i] > 0) {
            printf("Set %d (size %d): {", i, ds->set_size[i]);
            for (int j = 0; j < ds->member_count[i]; j++) {
                printf("%d", ds->members[i][j]);
                if (j < ds->member_count[i] - 1) printf(", ");
            }
            printf("}\n");
        }
    }
}

// Free memory
void destroy_set(DisjointSet* ds) {
    for (int i = 0; i < ds->n; i++) {
        free(ds->members[i]);
    }
    free(ds->members);
    free(ds->member_capacity);
    free(ds->member_count);
    free(ds->parent);
    free(ds->set_size);
    free(ds);
}

// Demonstrate time complexity
void analyze_complexity(int n) {
    printf("\n=== Time Complexity Analysis (n=%d) ===\n", n);
    
    DisjointSet* ds = make_set(n);
    
    // Worst case: linear chain of unions
    printf("\nWorst case scenario: Sequential unions\n");
    for (int i = 0; i < n - 1; i++) {
        printf("\nIteration %d: UNION(%d, %d)\n", i + 1, i, i + 1);
        union_sets(ds, i, i + 1);
    }
    
    printf("\n=== Final State ===\n");
    print_state(ds);
    
    printf("\n=== FIND Operations (all O(1)) ===\n");
    for (int i = 0; i < n; i++) {
        int root = find(ds, i);
        printf("FIND(%d) = %d  [1 operation]\n", i, root);
    }
    
    destroy_set(ds);
}

int main() {
    printf("=== Disjoint Set with O(1) FIND ===\n\n");
    
    // Example with 8 elements
    DisjointSet* ds = make_set(8);
    print_state(ds);
    
    // Perform unions
    union_sets(ds, 0, 1);
    print_state(ds);
    
    union_sets(ds, 2, 3);
    print_state(ds);
    
    union_sets(ds, 0, 2);  // Merge two size-2 sets
    print_state(ds);
    
    union_sets(ds, 4, 5);
    print_state(ds);
    
    union_sets(ds, 6, 7);
    print_state(ds);
    
    union_sets(ds, 4, 6);
    print_state(ds);
    
    union_sets(ds, 0, 4);  // Merge two size-4 sets
    print_state(ds);
    
    // Demonstrate O(1) FIND
    printf("\n=== FIND Operations (O(1)) ===\n");
    for (int i = 0; i < 8; i++) {
        printf("FIND(%d) = %d\n", i, find(ds, i));
    }
    
    destroy_set(ds);
    
    // Complexity analysis
    analyze_complexity(5);
    
    return 0;
}
```

### Time Complexity Analysis

**FIND Operation:**
- **Time: O(1)** - Direct array access to `parent[x]`
- No path traversal needed
- Constant time guaranteed

**UNION Operation:**
- Must update all elements in smaller set
- **Best case: O(1)** - When one set has size 1
- **Worst case: O(n)** - When merging two sets of size n/2
- **Average case: O(log n)** with union by size

### Amortized Analysis with Union by Size

**Claim:** Using union by size, the amortized cost per operation is O(log n).

**Proof:**

**Observation:** Each time an element's parent pointer is updated, the size of its set at least doubles.

**Key Lemma:** An element can have its parent updated at most O(log n) times.

**Proof of Lemma:**
- Initially, element is in set of size 1
- After first update, set size ≥ 2
- After second update, set size ≥ 4
- After k updates, set size ≥ 2^k
- Since set size ≤ n, we have 2^k ≤ n
- Therefore k ≤ log₂(n)

**Amortized Analysis:**
- m operations (mix of UNION and FIND)
- Each FIND: O(1)
- Each element updated: O(log n) times total
- Total updates across all operations: O(n log n)
- Amortized cost per operation: **O((n log n)/m + 1) = O(log n)** when m ≥ n

### Mathematical Derivation

**Sequence of m operations on n elements:**

Let T(m, n) = total time for m operations

```
T(m, n) = Σ(i=1 to m) cost(operation_i)

FIND operations: O(1) each
UNION operations: O(size of smaller set)

With union by size:
- Each element updated ≤ log₂(n) times
- Total element updates ≤ n log₂(n)

Therefore:
T(m, n) = O(m) + O(n log n)
        = O(m + n log n)

Amortized cost per operation:
T(m, n) / m = O((m + n log n) / m)
            = O(1 + (n log n) / m)

If m ≥ n: Amortized O(log n) per operation
If m < n: Dominated by initialization O(n)
```

### Comparison with Standard Union-Find

| Implementation | FIND | UNION | Amortized (m ops) |
|----------------|------|-------|-------------------|
| **Quick Find (this)** | O(1) | O(n) worst | O(log n) with union-by-size |
| **Quick Union** | O(n) worst | O(n) worst | O(n) |
| **Union by Rank** | O(log n) | O(log n) | O(log n) |
| **Path Compression** | O(α(n))≈O(1) | O(α(n))≈O(1) | O(α(n))≈O(1) |

α(n) = inverse Ackermann function (grows extremely slowly)

### Space Complexity

**Space: O(n²) worst case**
- `parent`: O(n)
- `set_size`: O(n)
- `members`: O(n²) in worst case (all elements in one set)

**Optimization:** Use linked lists for members → O(n) space

### When to Use This Implementation

**Use O(1) FIND when:**
- ✅ FIND operations vastly outnumber UNION operations
- ✅ Need guaranteed constant-time lookups
- ✅ Can afford O(log n) amortized UNION cost
- ✅ Space is not a critical constraint

**Use standard Union-Find (path compression) when:**
- ✅ Balanced mix of FIND and UNION operations
- ✅ Need nearly O(1) for both operations
- ✅ Space efficiency is important
- ✅ Theoretical α(n) factor is acceptable

### References

1. **Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009).** *Introduction to Algorithms* (3rd ed.). MIT Press.
   - Chapter 21: Data Structures for Disjoint Sets
   - Section 21.1: Disjoint-set operations
   - Section 21.2: Linked-list representation
   - Pages 561-573

2. **Tarjan, R. E. (1975).** "Efficiency of a Good But Not Linear Set Union Algorithm." *Journal of the ACM*, 22(2), 215-225.
   - Classic paper on union-find analysis
   - Introduces amortized analysis techniques

3. **Sedgewick, R., & Wayne, K. (2011).** *Algorithms* (4th ed.). Addison-Wesley.
   - Chapter 1.5: Case Study: Union-Find
   - Pages 216-244 (detailed implementation comparison)

4. **Galil, Z., & Italiano, G. F. (1991).** "Data Structures and Algorithms for Disjoint Set Union Problems." *Computing Surveys*, 23(3), 319-344.
   - Comprehensive survey of union-find variants

5. **Online Resources:**
   - GeeksforGeeks: "Disjoint Set (Or Union-Find)" - https://www.geeksforgeeks.org/union-find/
   - Princeton University: Algorithms 4th Edition booksite - Union-Find section
   - Wikipedia: "Disjoint-set data structure" - includes amortized analysis

---

---

## Question 5: Reverse-Delete MST Algorithm Analysis

**Problem Statement:** Consider the following steps in an algorithm to find a minimum spanning tree of a given graph G with all positive edge weights:
1. Sort all edges of G in non-decreasing order of their weights.
2. Keep removing the highest weighted edge that does not increase the number of connected components of G.
3. Return the remaining edges as the minimum spanning tree of G.

Analyze the correctness of the algorithm. If you think it doesn't work, you have to provide an example where it fails.

### Answer: The Algorithm is **CORRECT** ✓

This algorithm is known as the **Reverse-Delete Algorithm** (or **Kruskal's Reverse Algorithm**), and it **correctly** produces a minimum spanning tree.

### Algorithm Description

```
Algorithm: Reverse-Delete MST

Input: Connected graph G = (V, E) with positive edge weights
Output: Minimum Spanning Tree T

1. Sort edges E in non-increasing order (decreasing) by weight
   E = {e₁, e₂, ..., eₘ} where w(e₁) ≥ w(e₂) ≥ ... ≥ w(eₘ)

2. T ← E  // Start with all edges

3. For each edge e in sorted order (heaviest first):
       if (T - {e}) is still connected:
           T ← T - {e}  // Remove edge e
       // else: keep edge e (removing it would disconnect graph)

4. Return T
```

### Mermaid Visualization

```mermaid
graph TD
    A[Start with all edges] --> B[Sort edges by weight decreasing]
    B --> C[For each edge from heaviest to lightest]
    C --> D{Removing edge disconnects graph?}
    D -->|Yes| E[Keep edge - it's critical]
    D -->|No| F[Remove edge - it's in a cycle]
    E --> G{More edges?}
    F --> G
    G -->|Yes| C
    G -->|No| H[Return remaining edges as MST]
    
    style E fill:#ccffcc
    style F fill:#ffcccc
    style H fill:#ccffcc
```

### Key Insight

The algorithm works based on the **Cycle Property of MSTs**:

**Cycle Property:** For any cycle C in the graph, if the weight of an edge e in C is larger than all other edges in C, then e cannot be in any MST.

**Contrapositive:** If removing an edge e disconnects the graph, then e is NOT in any cycle, so it MUST be in the MST.

### Example Trace

**Input Graph:**

```
    (A)---5---(B)
     | \       |
     |  \      |
     3   4     2
     |    \    |
     |     \   |
    (C)---6---(D)

Edges with weights:
AC: 3
BD: 2
AB: 5
AD: 4
CD: 6
```

```mermaid
graph LR
    A((A)) ---|5| B((B))
    A((A)) ---|3| C((C))
    A((A)) ---|4| D((D))
    B((B)) ---|2| D((D))
    C((C)) ---|6| D((D))
```

**Step 1: Sort edges in decreasing order by weight**
```
Sorted: CD(6), AB(5), AD(4), AC(3), BD(2)
```

**Step 2: Process edges from heaviest to lightest**

```
Start: T = {AB, AC, AD, BD, CD}

Edge CD (weight 6):
  Check: Can we remove CD without disconnecting?
  Path A-C-D exists via A→C (weight 3) and A→D (weight 4)
  Path C-D exists via C→A→D
  ✓ Graph stays connected → REMOVE CD
  T = {AB, AC, AD, BD}

Edge AB (weight 5):
  Check: Can we remove AB without disconnecting?
  Path A-B exists via A→D→B (weights 4+2=6)
  ✓ Graph stays connected → REMOVE AB
  T = {AC, AD, BD}

Edge AD (weight 4):
  Check: Can we remove AD without disconnecting?
  If we remove AD, A can only reach D via A→C→? But C-D was removed!
  A→B was removed too!
  Only path: A→C (no further connection to D without AD)
  ✗ Graph would be disconnected → KEEP AD
  T = {AC, AD, BD}

Edge AC (weight 3):
  Check: Can we remove AC?
  A connects to D via AD, D connects to B via BD
  But C would be isolated! (C-D removed, A-C would be removed)
  ✗ Disconnects graph → KEEP AC
  T = {AC, AD, BD}

Edge BD (weight 2):
  Check: Can we remove BD?
  B would be isolated (A-B removed, only connection is B-D)
  ✗ Disconnects graph → KEEP BD
  T = {AC, AD, BD}

Final MST: {AC(3), AD(4), BD(2)} with total weight = 9
```

### Correctness Proof

**Theorem:** The Reverse-Delete algorithm produces a minimum spanning tree.

**Proof:**

We prove two properties:
1. The output is a **spanning tree** (connected and acyclic)
2. The output is **minimum** (has minimum total weight)

**Part 1: Output is a Spanning Tree**

**Connected:** 
- We start with all edges (connected if original graph is connected)
- We only remove an edge if graph remains connected
- Therefore, final graph is connected ✓

**Acyclic (no cycles):**
- If there's a cycle C in the final graph T
- Consider the heaviest edge e in cycle C
- When we processed e, the graph had all edges including C
- Removing e from a cycle leaves the cycle vertices connected
- So we should have removed e (contradiction!)
- Therefore, no cycles exist ✓

**Part 2: Output is Minimum**

**Proof by Exchange Argument:**

Let T be the output of Reverse-Delete.
Let T* be any MST.
Assume T ≠ T*.

Let e be the first edge (in decreasing weight order) that is in T but not in T*.

**Case 1:** e was removed by the algorithm
- This contradicts our assumption that e ∈ T

**Case 2:** e was kept because removing it would disconnect the graph
- When algorithm examined e, removing it would create two components: X and Y
- In T*, since e ∉ T*, there must be some path from X to Y not using e
- This path must use some edge f that crosses from X to Y
- Edge f was examined before e (heavier or equal weight: w(f) ≥ w(e))
- f must have been removed (else it would disconnect X and Y later)
- But T* contains f → Contradiction!

Since both cases lead to contradictions, T must be an MST. ∎

### Alternative Proof Using Cut Property

**Cut Property:** For any cut (S, V-S) of the graph, if the weight of an edge e is strictly smaller than all other edges crossing the cut, then e is in every MST.

**Application to Reverse-Delete:**
- When we keep an edge e, it's because removing it would disconnect the graph
- This means e is a **bridge** (cuts the graph into components S and V-S)
- All heavier edges crossing this cut have been removed
- Any remaining edge crossing the cut has weight ≤ w(e)
- If e is the minimum edge crossing the cut when kept, it must be in MST ✓

### Comparison with Kruskal's Algorithm

| Aspect | Kruskal's | Reverse-Delete |
|--------|-----------|----------------|
| **Order** | Increasing weight | Decreasing weight |
| **Operation** | Add edges | Remove edges |
| **Decision** | Add if no cycle | Remove if no bridge |
| **Start** | Empty graph | Complete graph |
| **End** | n-1 edges added | m-(n-1) edges removed |
| **Correctness** | Greedy (cut property) | Greedy (cycle property) |
| **Time** | O(E log E) | O(E log E) |

Both are correct! They are **dual algorithms**.

### Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_VERTICES 100

typedef struct {
    int u, v;
    int weight;
} Edge;

typedef struct {
    int vertices;
    int edges;
    Edge edge_list[MAX_VERTICES * MAX_VERTICES];
} Graph;

// Comparison for sorting in decreasing order
int compare_edges_desc(const void* a, const void* b) {
    Edge* e1 = (Edge*)a;
    Edge* e2 = (Edge*)b;
    return e2->weight - e1->weight;  // Descending order
}

// DFS to check connectivity
bool is_connected_dfs(int adj[][MAX_VERTICES], int n, int start, bool visited[]) {
    visited[start] = true;
    int count = 1;
    
    // Stack for DFS
    int stack[MAX_VERTICES];
    int top = 0;
    stack[top++] = start;
    
    while (top > 0) {
        int u = stack[--top];
        
        for (int v = 0; v < n; v++) {
            if (adj[u][v] && !visited[v]) {
                visited[v] = true;
                count++;
                stack[top++] = v;
            }
        }
    }
    
    return count == n;
}

// Check if graph is connected
bool is_connected(int adj[][MAX_VERTICES], int n) {
    bool visited[MAX_VERTICES] = {false};
    return is_connected_dfs(adj, n, 0, visited);
}

// Reverse-Delete MST Algorithm
void reverse_delete_mst(Graph* g) {
    printf("=== Reverse-Delete MST Algorithm ===\n\n");
    
    // Step 1: Sort edges in decreasing order
    qsort(g->edge_list, g->edges, sizeof(Edge), compare_edges_desc);
    
    printf("Step 1: Edges sorted in decreasing order by weight:\n");
    for (int i = 0; i < g->edges; i++) {
        printf("  Edge %c-%c: weight %d\n", 
               'A' + g->edge_list[i].u, 
               'A' + g->edge_list[i].v, 
               g->edge_list[i].weight);
    }
    printf("\n");
    
    // Create adjacency matrix with all edges
    int adj[MAX_VERTICES][MAX_VERTICES] = {0};
    for (int i = 0; i < g->edges; i++) {
        int u = g->edge_list[i].u;
        int v = g->edge_list[i].v;
        adj[u][v] = adj[v][u] = 1;
    }
    
    // Step 2: Remove edges that don't disconnect the graph
    printf("Step 2: Processing edges (heaviest first):\n\n");
    
    Edge mst[MAX_VERTICES];
    int mst_size = 0;
    int total_weight = 0;
    
    for (int i = 0; i < g->edges; i++) {
        Edge e = g->edge_list[i];
        
        printf("Edge %c-%c (weight %d):\n", 'A' + e.u, 'A' + e.v, e.weight);
        
        // Temporarily remove edge
        adj[e.u][e.v] = adj[e.v][e.u] = 0;
        
        // Check if still connected
        if (is_connected(adj, g->vertices)) {
            printf("  ✓ Graph stays connected → REMOVE edge\n");
            // Keep removed (don't add to MST)
        } else {
            printf("  ✗ Graph becomes disconnected → KEEP edge\n");
            // Add back and include in MST
            adj[e.u][e.v] = adj[e.v][e.u] = 1;
            mst[mst_size++] = e;
            total_weight += e.weight;
        }
        printf("\n");
    }
    
    // Step 3: Output MST
    printf("=== Minimum Spanning Tree ===\n");
    printf("Edges in MST:\n");
    for (int i = 0; i < mst_size; i++) {
        printf("  %c-%c: weight %d\n", 
               'A' + mst[i].u, 
               'A' + mst[i].v, 
               mst[i].weight);
    }
    printf("\nTotal MST weight: %d\n", total_weight);
    printf("Number of edges: %d (should be %d for spanning tree)\n", 
           mst_size, g->vertices - 1);
}

// Demonstrate with example
int main() {
    // Example graph from trace
    Graph g;
    g.vertices = 4;  // A, B, C, D (0, 1, 2, 3)
    g.edges = 5;
    
    // AC: 3, BD: 2, AB: 5, AD: 4, CD: 6
    g.edge_list[0] = (Edge){0, 2, 3};  // A-C: 3
    g.edge_list[1] = (Edge){1, 3, 2};  // B-D: 2
    g.edge_list[2] = (Edge){0, 1, 5};  // A-B: 5
    g.edge_list[3] = (Edge){0, 3, 4};  // A-D: 4
    g.edge_list[4] = (Edge){2, 3, 6};  // C-D: 6
    
    printf("Input Graph:\n");
    printf("Vertices: A, B, C, D\n");
    printf("Edges:\n");
    for (int i = 0; i < g.edges; i++) {
        printf("  %c-%c: %d\n", 
               'A' + g.edge_list[i].u, 
               'A' + g.edge_list[i].v, 
               g.edge_list[i].weight);
    }
    printf("\n");
    
    reverse_delete_mst(&g);
    
    printf("\n=== Comparison with Kruskal's Algorithm ===\n");
    printf("Kruskal's (add edges in increasing order):\n");
    printf("  Add B-D (2): No cycle ✓\n");
    printf("  Add A-C (3): No cycle ✓\n");
    printf("  Add A-D (4): No cycle ✓\n");
    printf("  Add A-B (5): Creates cycle A-B-D-A ✗\n");
    printf("  Add C-D (6): Creates cycle A-C-D-A ✗\n");
    printf("MST: {B-D, A-C, A-D} = {2, 3, 4} = 9\n");
    printf("\nReverse-Delete (remove edges in decreasing order):\n");
    printf("  Remove C-D (6): Graph stays connected ✓\n");
    printf("  Remove A-B (5): Graph stays connected ✓\n");
    printf("  Remove A-D (4): Would disconnect ✗\n");
    printf("  Remove A-C (3): Would disconnect ✗\n");
    printf("  Remove B-D (2): Would disconnect ✗\n");
    printf("MST: {B-D, A-C, A-D} = {2, 3, 4} = 9\n");
    printf("\nBoth produce the same MST! ✓\n");
    
    return 0;
}
```

### Time Complexity Analysis

**Step 1: Sorting edges**
- Time: **O(E log E)** where E = |E| (number of edges)

**Step 2: Processing each edge**
- For each edge (E iterations):
  - Remove edge: O(1)
  - Check connectivity: **O(V + E)** using DFS/BFS
  - Total: **O(E × (V + E))**

**Overall Time Complexity: O(E² + E log E) = O(E²)**

In dense graphs where E ≈ V², this becomes **O(V⁴)**.

**Optimization:** Use Union-Find to check connectivity → **O(E log V)**

### Space Complexity

- Adjacency matrix: **O(V²)**
- Edge list: **O(E)**
- DFS/BFS visited array: **O(V)**
- **Total: O(V² + E)**

### Why This Algorithm is Correct: Intuitive Explanation

**Key Idea:** An edge is in the MST if and only if it's a **bridge** in some subgraph during the algorithm.

1. **Heaviest edge in a cycle cannot be in MST**
   - If e is the heaviest edge in cycle C
   - Removing e doesn't disconnect (other edges in C provide path)
   - Any MST can use lighter edges in C instead of e

2. **Bridge edges must be in MST**
   - A bridge edge connects two components
   - Removing it disconnects the graph
   - Must be in spanning tree
   - Since we process heavy edges first, lighter bridges are chosen

3. **Greedy choice is safe**
   - Removing heavy non-bridge edges maintains optimality
   - Keeping bridge edges is necessary for connectivity

### Duality with Kruskal's Algorithm

```mermaid
graph LR
    A[Kruskal's] -->|Add light edges| B[Avoid cycles]
    C[Reverse-Delete] -->|Remove heavy edges| D[Maintain connectivity]
    
    B -->|Cut Property| E[Minimum Spanning Tree]
    D -->|Cycle Property| E
    
    style E fill:#ccffcc
```

**Kruskal's:** Build up from empty graph (greedy inclusion)
**Reverse-Delete:** Tear down from complete graph (greedy deletion)

Both use greedy strategy with different properties!

### Mathematical Formulation

**Reverse-Delete Invariant:**

At any step, let T be the current edge set:
1. **T contains a spanning tree** (graph is connected)
2. **T contains only MST-safe edges** (all removed edges are cycle-heavy)

**Termination:** When no more edges can be removed, T is minimal (acyclic) and spanning → T is MST

**Proof of Minimality:**

By induction on edges removed:
- **Base:** Start with all edges, some MST exists
- **Step:** If we remove edge e, it's because e is in a cycle C and e is heaviest in C (or equal to others processed before)
- **By cycle property:** e cannot be in any MST
- **Therefore:** Remaining edges still contain an MST
- **Conclusion:** Final T is an MST ✓

### When to Use Reverse-Delete vs Kruskal's

**Use Reverse-Delete when:**
- ✅ Graph is very dense (E ≈ V²)
- ✅ Working with edge deletion/removal problems
- ✅ Need to identify which edges are NOT in MST
- ✅ Educational purposes (demonstrates cycle property)

**Use Kruskal's when:**
- ✅ Graph is sparse (E ≈ V)
- ✅ More efficient with Union-Find (O(E log V))
- ✅ Standard MST computation
- ✅ Practical implementations

### References

1. **Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009).** *Introduction to Algorithms* (3rd ed.). MIT Press.
   - Chapter 23: Minimum Spanning Trees
   - Section 23.1: Growing a minimum spanning tree
   - Section 23.2: Kruskal's and Prim's algorithms
   - Pages 631-638 (discusses cut and cycle properties)

2. **Kleinberg, J., & Tardos, É. (2005).** *Algorithm Design*. Pearson.
   - Chapter 4: Greedy Algorithms
   - Section 4.5: Minimum Spanning Trees
   - Pages 142-151 (includes Reverse-Delete algorithm)

3. **Sedgewick, R., & Wayne, K. (2011).** *Algorithms* (4th ed.). Addison-Wesley.
   - Chapter 4.3: Minimum Spanning Trees
   - Pages 604-624 (comprehensive MST coverage)

4. **Tarjan, R. E. (1983).** "Data Structures and Network Algorithms." *SIAM*.
   - Chapter 6: Minimum Spanning Trees
   - Discusses various MST algorithms including reverse-delete

5. **Online Resources:**
   - GeeksforGeeks: "Reverse Delete Algorithm for MST" - https://www.geeksforgeeks.org/reverse-delete-algorithm-minimum-spanning-tree/
   - Wikipedia: "Minimum spanning tree" - includes algorithm variants
   - MIT OCW 6.046J: Advanced Algorithms - MST lecture notes

### Summary

**Question:** Does the Reverse-Delete algorithm correctly find an MST?

**Answer:** **YES - The algorithm is CORRECT** ✓

**Key Points:**
1. Algorithm is based on **cycle property** of MSTs
2. Correctly produces a **spanning tree** (connected and acyclic)
3. Tree is **minimum weight** (greedy deletion of heavy cycle edges)
4. **Dual algorithm** to Kruskal's (delete vs add)
5. Time complexity: **O(E²)** or **O(E log V)** with Union-Find
6. Both theoretically sound and practically implementable

---

**End of Internal Exam Questions**
