# Chapter 5: Greedy vs Dynamic Programming

## 🎯 Learning Objectives
- Distinguish between greedy and dynamic programming paradigms
- Master interval scheduling (unweighted and weighted cases)
- Understand when greedy algorithms work and when they fail
- Implement both approaches with detailed analysis
- Prove correctness of greedy algorithms using exchange arguments

---

## 5.1 Algorithmic Paradigms Overview

### 📚 **Paradigm Comparison**

```mermaid
graph TD
    A[Problem] --> B{Can make greedy choice?}
    B -->|Yes| C[Greedy Algorithm]
    B -->|No| D{Overlapping subproblems?}
    D -->|Yes| E[Dynamic Programming]
    D -->|No| F[Divide & Conquer]
    
    C --> G["O(n log n) typically"]
    E --> H["O(n^2) or higher typically"]
    F --> I["O(n log n) typically"]
    
    subgraph "Decision Criteria"
    J["Greedy Choice Property:<br/>Local optimum leads to Global optimum"]
    K["Optimal Substructure:<br/>Problem contains optimal solutions to subproblems"]
    L["Overlapping Subproblems:<br/>Same subproblems solved repeatedly"]
    end
```

### 🔍 **Key Differences**

| Aspect | Greedy | Dynamic Programming |
|--------|--------|-------------------|
| **Strategy** | Make locally optimal choice | Try all possibilities |
| **Subproblems** | Disjoint | Overlapping |
| **Choices** | Irrevocable | Reconsider all options |
| **Complexity** | Usually O(n log n) | Usually O(n²) or higher |
| **Space** | Usually O(1) or O(n) | Usually O(n) or O(n²) |
| **Proof Method** | Exchange argument | Optimal substructure |

---

## 5.2 Interval Scheduling (Unweighted)

### 📚 **Problem Definition**
**Input:** Set of n activities, each with start time s_i and finish time f_i
**Goal:** Select maximum number of non-overlapping activities

```mermaid
gantt
    title Interval Scheduling Example
    dateFormat  X
    axisFormat %s
    
    section Activities
    A1 (1,4)    :1, 4
    A2 (3,5)    :3, 5  
    A3 (0,6)    :0, 6
    A4 (5,7)    :5, 7
    A5 (8,9)    :8, 9
    A6 (5,9)    :5, 9
    
    section Greedy Solution
    Selected A1 :crit, 1, 4
    Selected A4 :crit, 5, 7  
    Selected A5 :crit, 8, 9
```

### 🔧 **Greedy Algorithm: Earliest Finish Time**

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int id;
    int start;
    int finish;
} Activity;

// Comparison function to sort by finish time
int compare_by_finish_time(const void* a, const void* b) {
    Activity* act1 = (Activity*)a;
    Activity* act2 = (Activity*)b;
    return act1->finish - act2->finish;
}

int greedy_interval_scheduling(Activity activities[], int n) {
    // Sort activities by finish time
    qsort(activities, n, sizeof(Activity), compare_by_finish_time);
    
    printf("=== Greedy Interval Scheduling ===\n");
    printf("Sorted activities by finish time:\n");
    printf("ID\tStart\tFinish\n");
    printf("--\t-----\t------\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\n", activities[i].id, activities[i].start, activities[i].finish);
    }
    printf("\n");
    
    int selected_count = 0;
    int last_finish_time = -1;
    int selected[n];
    
    printf("Selection process:\n");
    printf("Step\tActivity\tStart\tFinish\tDecision\tReason\n");
    printf("----\t--------\t-----\t------\t--------\t------\n");
    
    for (int i = 0; i < n; i++) {
        if (activities[i].start >= last_finish_time) {
            // Activity is compatible
            selected[selected_count] = activities[i].id;
            last_finish_time = activities[i].finish;
            selected_count++;
            
            printf("%d\t%d\t\t%d\t%d\tSELECT\t\tCompatible\n", 
                   i+1, activities[i].id, activities[i].start, activities[i].finish);
        } else {
            printf("%d\t%d\t\t%d\t%d\tREJECT\t\tOverlaps (start=%d < last_finish=%d)\n", 
                   i+1, activities[i].id, activities[i].start, activities[i].finish,
                   activities[i].start, last_finish_time);
        }
    }
    
    printf("\nSelected activities: ");
    for (int i = 0; i < selected_count; i++) {
        printf("A%d", selected[i]);
        if (i < selected_count - 1) printf(", ");
    }
    printf("\nTotal selected: %d\n", selected_count);
    
    return selected_count;
}

// Demonstrate why other greedy choices fail
void demonstrate_failed_greedy_strategies(Activity activities[], int n) {
    printf("\n=== Why Other Greedy Strategies Fail ===\n");
    
    // Strategy 1: Shortest duration first
    printf("\n1. Shortest Duration First:\n");
    Activity temp[n];
    for (int i = 0; i < n; i++) temp[i] = activities[i];
    
    // Sort by duration
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            int duration_i = temp[i].finish - temp[i].start;
            int duration_j = temp[j].finish - temp[j].start;
            if (duration_i > duration_j) {
                Activity swap = temp[i];
                temp[i] = temp[j];
                temp[j] = swap;
            }
        }
    }
    
    printf("Sorted by duration: ");
    for (int i = 0; i < n; i++) {
        printf("A%d(%d) ", temp[i].id, temp[i].finish - temp[i].start);
    }
    
    // Example where this fails
    printf("\nExample where shortest-first fails:\n");
    printf("A1: [0,1]  A2: [0.5,2.5]  A3: [2,3]\n");
    printf("Shortest-first picks A1, A2 → 2 activities\n");
    printf("Optimal picks A1, A3 → 2 activities (same)\n");
    printf("But consider: A1:[0,10], A2:[1,2], A3:[3,4], A4:[5,6]\n");
    printf("Shortest-first: A2,A3,A4 → 3 activities\n");
    printf("Earliest-finish: A2,A3,A4 → 3 activities (same here)\n");
    
    // Strategy 2: Fewest conflicts first
    printf("\n2. Fewest Conflicts First:\n");
    printf("Count overlaps for each activity, select activity with fewest\n");
    printf("Example where this fails:\n");
    printf("A1:[0,2] conflicts with A2,A3\n");
    printf("A2:[1,3] conflicts with A1,A4  \n");
    printf("A3:[1,3] conflicts with A1,A4\n");
    printf("A4:[2,4] conflicts with A2,A3\n");
    printf("All have 2 conflicts → arbitrary choice → suboptimal\n");
}
```

### 📊 **Correctness Proof: Exchange Argument**

**Theorem:** The greedy algorithm (earliest finish time) produces an optimal solution.

**Proof by Exchange Argument:**

```c
void prove_greedy_correctness() {
    printf("\n=== Correctness Proof ===\n");
    printf("Theorem: Greedy algorithm selecting earliest finish time is optimal\n\n");
    
    printf("Proof by Exchange Argument:\n");
    printf("1. Let A = {a₁, a₂, ..., aₖ} be greedy solution (sorted by finish time)\n");
    printf("2. Let O = {o₁, o₂, ..., oₘ} be any optimal solution\n");
    printf("3. We'll show |A| = |O| by transforming O into A without losing activities\n\n");
    
    printf("Exchange Process:\n");
    printf("• If A = O, we're done\n");
    printf("• Otherwise, let i be first position where aᵢ ≠ oᵢ\n");
    printf("• Since both solutions are sorted by start time in their selection order,\n");
    printf("  and greedy picks earliest available finish time:\n");
    printf("  finish(aᵢ) ≤ finish(oᵢ)\n\n");
    
    printf("• Replace oᵢ with aᵢ in solution O:\n");
    printf("  - aᵢ doesn't overlap with o₁, ..., oᵢ₋₁ (same as before)\n");
    printf("  - aᵢ doesn't overlap with oᵢ₊₁, ..., oₘ because:\n");
    printf("    finish(aᵢ) ≤ finish(oᵢ) ≤ start(oᵢ₊₁)\n\n");
    
    printf("• New solution O' = {o₁, ..., oᵢ₋₁, aᵢ, oᵢ₊₁, ..., oₘ} is feasible\n");
    printf("• |O'| = |O| and O' agrees with A in one more position\n");
    printf("• Repeat until O becomes A\n");
    printf("• Therefore |A| = |O|, so greedy is optimal ∎\n");
}
```

---

## 5.3 Weighted Interval Scheduling (Dynamic Programming)

### 📚 **Problem Definition**
**Input:** n activities with start time s_i, finish time f_i, and weight w_i
**Goal:** Select non-overlapping activities with maximum total weight

```mermaid
gantt
    title Weighted Interval Scheduling
    dateFormat  X
    axisFormat %s
    
    section Activities (weight)
    A1 (w=5)  :1, 3
    A2 (w=6)  :2, 5
    A3 (w=5)  :4, 6
    A4 (w=4)  :6, 7
    A5 (w=11) :5, 8
    A6 (w=2)  :7, 9
    
    section DP Solution
    Selected A1 :crit, 1, 3
    Selected A5 :crit, 5, 8
    Selected A6 :crit, 7, 9
```

### 🔧 **Dynamic Programming Solution**

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    int start;
    int finish;
    int weight;
} WeightedActivity;

// Sort by finish time
int compare_weighted_by_finish(const void* a, const void* b) {
    WeightedActivity* act1 = (WeightedActivity*)a;
    WeightedActivity* act2 = (WeightedActivity*)b;
    return act1->finish - act2->finish;
}

// Find latest non-overlapping activity
int find_latest_non_overlapping(WeightedActivity activities[], int i) {
    // Find latest activity j such that activities[j] doesn't overlap with activities[i]
    for (int j = i - 1; j >= 0; j--) {
        if (activities[j].finish <= activities[i].start) {
            return j;
        }
    }
    return -1; // No non-overlapping activity found
}

int weighted_interval_scheduling_dp(WeightedActivity activities[], int n) {
    // Sort activities by finish time
    qsort(activities, n, sizeof(WeightedActivity), compare_weighted_by_finish);
    
    printf("=== Weighted Interval Scheduling (DP) ===\n");
    printf("Sorted activities:\n");
    printf("Index\tID\tStart\tFinish\tWeight\tp(j)\n");
    printf("-----\t--\t-----\t------\t------\t----\n");
    
    // Compute p(j) for each activity j
    int p[n];
    for (int i = 0; i < n; i++) {
        p[i] = find_latest_non_overlapping(activities, i);
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", 
               i, activities[i].id, activities[i].start, 
               activities[i].finish, activities[i].weight, p[i]);
    }
    printf("\n");
    
    // DP table: M[j] = maximum weight using activities 0..j
    int M[n + 1];
    M[0] = 0; // Base case: no activities
    
    printf("DP Computation:\n");
    printf("j\tInclude j\tExclude j\tM[j]\tDecision\n");
    printf("-\t---------\t---------\t----\t--------\n");
    printf("0\t-\t\t-\t\t0\tBase case\n");
    
    for (int j = 1; j <= n; j++) {
        int include_j = activities[j-1].weight + (p[j-1] >= 0 ? M[p[j-1] + 1] : 0);
        int exclude_j = M[j-1];
        
        M[j] = (include_j > exclude_j) ? include_j : exclude_j;
        
        printf("%d\t%d\t\t%d\t\t%d\t%s\n", 
               j, include_j, exclude_j, M[j],
               (include_j > exclude_j) ? "Include" : "Exclude");
    }
    
    printf("\nMaximum weight: %d\n", M[n]);
    
    // Reconstruct solution
    printf("\nSolution reconstruction:\n");
    int j = n;
    printf("Selected activities: ");
    while (j > 0) {
        int include_j = activities[j-1].weight + (p[j-1] >= 0 ? M[p[j-1] + 1] : 0);
        int exclude_j = M[j-1];
        
        if (include_j > exclude_j) {
            printf("A%d ", activities[j-1].id);
            j = (p[j-1] >= 0) ? p[j-1] + 1 : 0;
        } else {
            j = j - 1;
        }
    }
    printf("\n");
    
    return M[n];
}

// Memoized recursive version
int memo[1000];
bool computed[1000];

int weighted_dp_recursive(WeightedActivity activities[], int j, int p[]) {
    if (j < 0) return 0;
    
    if (computed[j]) return memo[j];
    
    int include_j = activities[j].weight + weighted_dp_recursive(activities, p[j], p);
    int exclude_j = weighted_dp_recursive(activities, j-1, p);
    
    memo[j] = (include_j > exclude_j) ? include_j : exclude_j;
    computed[j] = true;
    
    printf("Computed M[%d] = max(%d, %d) = %d\n", 
           j, include_j, exclude_j, memo[j]);
    
    return memo[j];
}

int weighted_interval_scheduling_memo(WeightedActivity activities[], int n) {
    qsort(activities, n, sizeof(WeightedActivity), compare_weighted_by_finish);
    
    // Compute p array
    int p[n];
    for (int i = 0; i < n; i++) {
        p[i] = find_latest_non_overlapping(activities, i);
    }
    
    // Initialize memoization
    memset(computed, false, sizeof(computed));
    
    printf("=== Memoized Recursive Solution ===\n");
    return weighted_dp_recursive(activities, n-1, p);
}
```

### 📊 **DP Recurrence Relation**

**Definition:**
```
M[j] = maximum weight achievable using activities {1, 2, ..., j}
p(j) = latest activity i < j such that activity i doesn't overlap with j
```

**Recurrence:**
```
M[0] = 0                                    (base case)
M[j] = max(w[j] + M[p(j)], M[j-1])         (include or exclude activity j)
       ↑                    ↑
   include j            exclude j
```

**Time Complexity:** O(n log n) for sorting + O(n²) for computing p + O(n) for DP = **O(n²)**

**Optimized p(j) computation:** Use binary search → O(n log n) total

---

## 5.4 Why Greedy Fails for Weighted Intervals

### 🚫 **Greedy Strategies That Don't Work**

```c
void demonstrate_greedy_failures_weighted() {
    printf("=== Why Greedy Fails for Weighted Intervals ===\n\n");
    
    // Example 1: Highest weight first
    printf("Example 1 - Highest Weight First:\n");
    printf("Activities: A1[0,2,w=1], A2[1,3,w=10], A3[2,4,w=1]\n");
    printf("Greedy (highest weight): Select A2 → weight = 10\n");
    printf("Optimal: Select A1, A3 → weight = 2\n");
    printf("Greedy fails because high-weight activity blocks two others\n\n");
    
    // Example 2: Earliest finish time (unweighted greedy)
    printf("Example 2 - Earliest Finish Time:\n");
    printf("Activities: A1[0,1,w=1], A2[0,10,w=100], A3[1,2,w=1]\n");
    printf("Greedy (earliest finish): A1, A3 → weight = 2\n");
    printf("Optimal: A2 → weight = 100\n");
    printf("Ignoring weights leads to suboptimal solution\n\n");
    
    // Example 3: Weight/duration ratio
    printf("Example 3 - Highest Weight/Duration Ratio:\n");
    printf("Activities: A1[0,1,w=2,r=2], A2[0,2,w=3,r=1.5], A3[1,3,w=2,r=1]\n");
    printf("Greedy (highest ratio): A1, A3 → weight = 4\n");
    printf("Optimal: A2 → weight = 3\n");
    printf("Wait, greedy won here! But try:\n");
    printf("A1[0,5,w=10,r=2], A2[0,1,w=3,r=3], A3[1,2,w=3,r=3], A4[2,3,w=3,r=3]\n");
    printf("Greedy picks A2,A3,A4 → weight = 9\n");
    printf("Optimal picks A1 → weight = 10\n");
    printf("No simple greedy strategy always works!\n");
}

// Complete comparison example
void compare_greedy_vs_dp_example() {
    WeightedActivity activities[] = {
        {1, 1, 4, 5},   // A1: [1,4], weight=5
        {2, 3, 5, 6},   // A2: [3,5], weight=6  
        {3, 0, 6, 8},   // A3: [0,6], weight=8
        {4, 5, 7, 4},   // A4: [5,7], weight=4
        {5, 8, 9, 2},   // A5: [8,9], weight=2
        {6, 5, 9, 11}   // A6: [5,9], weight=11
    };
    int n = 6;
    
    printf("\n=== Complete Comparison: Greedy vs DP ===\n");
    
    // Try different greedy strategies
    printf("\nGreedy Strategy 1: Earliest Finish Time (ignoring weights)\n");
    // Would select based on finish time: A1, A4, A5
    printf("Selection: A1(w=5), A4(w=4), A5(w=2) → Total weight = 11\n");
    
    printf("\nGreedy Strategy 2: Highest Weight First\n");
    printf("Sorted by weight: A6(11), A3(8), A2(6), A1(5), A4(4), A5(2)\n");
    printf("A6[5,9] selected, conflicts with A1,A2,A4,A5\n");
    printf("A3[0,6] selected, conflicts with A1,A2\n");  
    printf("Selection: A6(w=11), A3(w=8) → Total weight = 19\n");
    
    printf("\nDynamic Programming Solution:\n");
    int dp_result = weighted_interval_scheduling_dp(activities, n);
    
    printf("\nComparison:\n");
    printf("Greedy (earliest finish): 11\n");
    printf("Greedy (highest weight): 19\n");
    printf("Dynamic Programming: %d\n", dp_result);
}
```

---

## 5.5 When to Use Greedy vs Dynamic Programming

### 🎯 **Decision Framework**

```c
void algorithm_selection_guide() {
    printf("=== Algorithm Selection Guide ===\n\n");
    
    printf("Use GREEDY when:\n");
    printf("✓ Greedy choice property holds\n");
    printf("✓ Optimal substructure exists\n");
    printf("✓ Local decisions don't affect future choices\n");
    printf("✓ Can prove correctness with exchange argument\n");
    printf("Examples: Activity selection, MST, Huffman coding\n\n");
    
    printf("Use DYNAMIC PROGRAMMING when:\n");
    printf("✓ Optimal substructure exists\n");
    printf("✓ Overlapping subproblems\n");
    printf("✓ Greedy choice property doesn't hold\n");
    printf("✓ Need to consider all possibilities\n");
    printf("Examples: Weighted intervals, knapsack, LCS\n\n");
    
    printf("Red flags for GREEDY:\n");
    printf("⚠ Problem involves weights/values\n");
    printf("⚠ Local optimal ≠ global optimal\n");
    printf("⚠ Future choices depend on current choice\n");
    printf("⚠ Multiple conflicting objectives\n\n");
}
```

### 📊 **Complexity Comparison**

| Problem Variant | Greedy Possible? | Greedy Time | DP Time | Space |
|------------------|------------------|-------------|---------|-------|
| **Unweighted Intervals** | ✅ Yes | O(n log n) | O(n²) | O(n) |
| **Weighted Intervals** | ❌ No | - | O(n²) | O(n) |
| **Fractional Knapsack** | ✅ Yes | O(n log n) | - | O(1) |
| **0/1 Knapsack** | ❌ No | - | O(nW) | O(nW) |
| **Minimum Spanning Tree** | ✅ Yes | O(E log V) | - | O(V) |
| **Shortest Path (non-neg)** | ✅ Yes | O((V+E) log V) | O(V³) | O(V²) |
| **Shortest Path (general)** | ❌ No | - | O(VE) | O(V) |

---

## 5.6 Advanced Topics and Variants

### 🔬 **Interval Scheduling Variants**

```c
// Variant 1: Interval scheduling with deadlines
typedef struct {
    int id, start, finish, weight, deadline;
} DeadlineActivity;

int interval_scheduling_with_deadlines(DeadlineActivity activities[], int n) {
    printf("=== Interval Scheduling with Deadlines ===\n");
    printf("This requires DP because greedy by finish time might miss deadline\n");
    
    // Sort by deadline, then use DP considering deadline constraints
    // State: dp[i][t] = max weight using activities 0..i, finishing by time t
    
    printf("Recurrence: dp[i][t] = max(\n");
    printf("  dp[i-1][t],                           // exclude activity i\n");
    printf("  weight[i] + dp[prev[i]][start[i]]     // include if finish[i] <= deadline[i]\n");
    printf(")\n");
    
    return 0; // Implementation details omitted for brevity
}

// Variant 2: Multi-resource interval scheduling  
int multi_resource_scheduling(Activity activities[], int n, int num_resources) {
    printf("=== Multi-Resource Interval Scheduling ===\n");
    printf("Each activity requires specific resources\n");
    printf("Greedy approach: Sort by finish time, track resource availability\n");
    
    // For each resource type, maintain availability
    int resource_available_time[num_resources];
    for (int i = 0; i < num_resources; i++) {
        resource_available_time[i] = 0;
    }
    
    printf("This can still use greedy if we track each resource independently\n");
    return 0;
}

// Variant 3: Weighted interval scheduling with minimum gap
int weighted_intervals_with_gap(WeightedActivity activities[], int n, int min_gap) {
    printf("=== Weighted Intervals with Minimum Gap ===\n");
    printf("Require minimum gap of %d between activities\n", min_gap);
    
    // Modify p(j) computation to ensure gap
    printf("Modified p(j): latest activity i where finish[i] + gap <= start[j]\n");
    
    return 0; // Similar DP structure with modified compatibility check
}
```

### 🧪 **Practice Problems**

```c
void practice_problems() {
    printf("=== Practice Problems ===\n\n");
    
    printf("1. Movie Scheduling:\n");
    printf("   Given movie showtimes and profits, maximize theater profit\n");
    printf("   Hint: This is weighted interval scheduling\n\n");
    
    printf("2. CPU Job Scheduling:\n");
    printf("   Schedule jobs with release times, deadlines, and processing times\n");
    printf("   Hint: Consider EDF (Earliest Deadline First) greedy vs DP\n\n");
    
    printf("3. Weighted Activity Selection with Classes:\n");
    printf("   Activities have types, can only select k activities of each type\n");
    printf("   Hint: Multi-dimensional DP state\n\n");
    
    printf("4. Interval Graph Coloring:\n");
    printf("   Color intervals so no overlapping intervals have same color\n");
    printf("   Minimize number of colors\n");
    printf("   Hint: Greedy works! Sort by start time\n\n");
    
    printf("5. Fractional vs 0/1 Knapsack Comparison:\n");
    printf("   Implement both and compare on same input\n");
    printf("   Show when greedy (fractional) gives good approximation\n");
}
```

---

## 📋 Summary and Key Takeaways

### 🎯 **Core Concepts**

1. **Greedy Choice Property**: Can make locally optimal choice without considering future consequences
2. **Optimal Substructure**: Problem contains optimal solutions to subproblems  
3. **Overlapping Subproblems**: Same subproblems solved multiple times (DP indicator)

### 🔑 **Problem-Solving Strategy**

1. **Identify the paradigm:**
   - Try greedy first (simpler, faster)
   - If greedy fails, consider DP
   - Look for counterexamples to greedy

2. **For greedy algorithms:**
   - Define the greedy choice clearly
   - Prove correctness using exchange argument
   - Analyze time complexity

3. **For DP algorithms:**
   - Define subproblems
   - Identify recurrence relation
   - Consider space optimization

### 📊 **Performance Guidelines**

- **Greedy**: Often O(n log n) due to sorting, O(1) or O(n) space
- **DP**: Often O(n²) or higher time, O(n) or O(n²) space  
- **Choose greedy** when possible for better performance
- **Use DP** when greedy doesn't work or for exact solutions

---

## 🧪 Exam Preparation Problems

### Problem Set A: Greedy Algorithm Design
1. Design greedy algorithm for fractional knapsack
2. Prove correctness of interval scheduling greedy algorithm
3. Show why greedy fails for 0/1 knapsack

### Problem Set B: Dynamic Programming
1. Solve weighted interval scheduling with specific example
2. Optimize space complexity of weighted interval DP
3. Handle interval scheduling with resource constraints

### Problem Set C: Algorithm Selection
1. Given a problem, decide between greedy and DP
2. Convert greedy problem to require DP (add weights/constraints)
3. Find approximation ratio when using greedy on DP problem

---

**Next Chapter:** [Minimum Spanning Trees and Union-Find →](07_mst_and_unionfind.md)

---
*Understanding the distinction between greedy and dynamic programming is crucial for algorithm design and analysis.*