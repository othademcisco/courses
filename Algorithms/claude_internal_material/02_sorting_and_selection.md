# Chapter 2: Sorting and Selection Algorithms

## 🎯 Learning Objectives
- Master selection sort and its analysis
- Understand QuickSort partitioning and randomized analysis
- Analyze expected running time of randomized algorithms
- Prove lower bounds for comparison-based sorting
- Implement deterministic linear-time median finding

---

## 2.1 Selection Sort

### 📚 Algorithm Overview
**Selection Sort** repeatedly selects the minimum element from the unsorted portion and places it at the beginning.

```mermaid
flowchart TD
    A[Start with array] --> B[Find minimum in unsorted portion]
    B --> C[Swap with first unsorted element]
    C --> D[Move boundary between sorted/unsorted]
    D --> E{All elements sorted?}
    E -->|No| B
    E -->|Yes| F[Done]
```

### 💻 C Implementation with Analysis

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Selection Sort Implementation
void selection_sort(int arr[], int n) {
    int comparisons = 0, swaps = 0;
    
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        
        // Find minimum element in remaining unsorted array
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        
        // Swap the found minimum element with first element
        if (min_idx != i) {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
            swaps++;
        }
    }
    
    printf("Selection Sort - Comparisons: %d, Swaps: %d\n", comparisons, swaps);
}

void print_array(int arr[], int n, const char* label) {
    printf("%s: ", label);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Trace function to show step-by-step execution
void selection_sort_trace(int arr[], int n) {
    printf("\n=== Selection Sort Trace ===\n");
    print_array(arr, n, "Initial");
    
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        
        // Find minimum
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        
        // Swap if needed
        if (min_idx != i) {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
        
        printf("Step %d: min at index %d, ", i+1, min_idx);
        print_array(arr, n, "result");
    }
    printf("=== Sort Complete ===\n\n");
}
```

### 📊 **Time Complexity Analysis**

**Detailed Breakdown:**
```
Outer loop: i from 0 to n-2        → n-1 iterations
Inner loop: j from i+1 to n-1      → (n-1-i) iterations

Total comparisons = Σ(i=0 to n-2) (n-1-i)
                  = Σ(k=1 to n-1) k     [substituting k = n-1-i]
                  = (n-1)n/2
                  = n²/2 - n/2
                  = Θ(n²)
```

**Characteristics:**
- **Time Complexity:** Θ(n²) in all cases (best, average, worst)
- **Space Complexity:** O(1) - in-place sorting
- **Stability:** Not stable (can be made stable with modifications)
- **Number of swaps:** At most n-1 (minimum among all O(n²) algorithms)

### 🧪 Example Execution

```c
int main() {
    int arr1[] = {64, 25, 12, 22, 11, 90};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    
    selection_sort_trace(arr1, n1);
    
    // Timing analysis
    printf("Performance Analysis:\n");
    for (int size = 1000; size <= 10000; size += 1000) {
        int* random_arr = generate_random_array(size, 1000);
        
        clock_t start = clock();
        selection_sort(random_arr, size);
        clock_t end = clock();
        
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("Size: %d, Time: %.6f seconds\n", size, time_taken);
        
        free(random_arr);
    }
    
    return 0;
}

int* generate_random_array(int size, int max_val) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % max_val;
    }
    return arr;
}
```

---

## 2.2 QuickSort and Partitioning

### 📚 Core Concept
**QuickSort** uses divide-and-conquer with a partitioning step that rearranges the array around a pivot element.

```mermaid
graph TD
    A[Choose Pivot] --> B[Partition Array]
    B --> C[Elements ≤ pivot on left]
    B --> D[Elements > pivot on right]
    C --> E[Recursively sort left]
    D --> F[Recursively sort right]
    E --> G[Combine results]
    F --> G
```

### 🔧 **Partitioning Algorithm (Lomuto Scheme)**

```c
#include <stdio.h>
#include <stdlib.h>

// Lomuto Partition Scheme
int partition(int arr[], int low, int high) {
    int pivot = arr[high];  // Choose last element as pivot
    int i = low - 1;        // Index of smaller element
    
    printf("Partitioning with pivot = %d\n", pivot);
    
    for (int j = low; j < high; j++) {
        // If current element is smaller than or equal to pivot
        if (arr[j] <= pivot) {
            i++;
            // Swap arr[i] and arr[j]
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    // Place pivot in correct position
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;  // Return pivot position
}

// QuickSort implementation
void quicksort(int arr[], int low, int high) {
    if (low < high) {
        // Partition the array and get pivot position
        int pi = partition(arr, low, high);
        
        printf("Pivot at position %d: ", pi);
        print_subarray(arr, low, high);
        
        // Recursively sort elements before and after partition
        quicksort(arr, low, pi - 1);   // Left subarray
        quicksort(arr, pi + 1, high);  // Right subarray
    }
}

void print_subarray(int arr[], int low, int high) {
    printf("[");
    for (int i = low; i <= high; i++) {
        printf("%d", arr[i]);
        if (i < high) printf(", ");
    }
    printf("]\n");
}
```

### 📈 **QuickSort Time Complexity Analysis**

#### **Best Case: Θ(n log n)**
When pivot always divides array into two equal halves:
```
T(n) = 2T(n/2) + Θ(n)  [partitioning cost]

Using Master Theorem (a=2, b=2, f(n)=n):
log_b(a) = log_2(2) = 1
f(n) = n = Θ(n^1) = Θ(n^log_b(a))

Therefore: T(n) = Θ(n log n)
```

#### **Worst Case: Θ(n²)**
When pivot is always the smallest or largest element:
```
T(n) = T(n-1) + Θ(n)
     = Θ(n) + Θ(n-1) + ... + Θ(1)
     = Θ(n²)
```

#### **Average Case: Θ(n log n)**
Assuming random input order or random pivot selection.

### 🎲 **Randomized QuickSort**

```c
// Random partition for better average case
int randomized_partition(int arr[], int low, int high) {
    // Generate random index between low and high
    int random_index = low + rand() % (high - low + 1);
    
    // Swap random element with last element
    int temp = arr[random_index];
    arr[random_index] = arr[high];
    arr[high] = temp;
    
    return partition(arr, low, high);
}

void randomized_quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = randomized_partition(arr, low, high);
        randomized_quicksort(arr, low, pi - 1);
        randomized_quicksort(arr, pi + 1, high);
    }
}
```

### 📊 **Expected Time Analysis of Randomized QuickSort**

Let X_ij = indicator random variable that elements i and j are compared during the algorithm.

```
E[total comparisons] = E[Σ_{i=1}^{n-1} Σ_{j=i+1}^n X_ij]
                     = Σ_{i=1}^{n-1} Σ_{j=i+1}^n E[X_ij]    [linearity of expectation]
                     = Σ_{i=1}^{n-1} Σ_{j=i+1}^n P(i and j are compared)
```

**Key Insight:** Elements i and j are compared if and only if one of them is chosen as a pivot before any element between them in sorted order.

Consider elements in sorted order: z_i, z_{i+1}, ..., z_j

```
P(i and j compared) = P(z_i or z_j chosen before any z_k where i < k < j)
                    = 2/(j - i + 1)
```

**Complete Derivation:**
```
E[comparisons] = Σ_{i=1}^{n-1} Σ_{j=i+1}^n 2/(j - i + 1)

Let k = j - i + 1, then:
= Σ_{i=1}^{n-1} Σ_{k=2}^{n-i+1} 2/k
= Σ_{k=2}^n Σ_{i=1}^{n-k+1} 2/k
= Σ_{k=2}^n (n-k+1) × 2/k
= 2 Σ_{k=2}^n (n+1)/k - 2 Σ_{k=2}^n 1
= 2(n+1) Σ_{k=2}^n 1/k - 2(n-1)
= 2(n+1)(H_n - 1) - 2(n-1)    [H_n = harmonic number]
≤ 2(n+1) ln n
= O(n log n)
```

---

## 2.3 Median Finding Algorithms

### 🎯 **Randomized Select (QuickSelect)**

Find the k-th smallest element in expected O(n) time.

```c
#include <stdio.h>

// Randomized selection algorithm
int randomized_select(int arr[], int low, int high, int k) {
    if (low == high) {
        return arr[low];
    }
    
    int pi = randomized_partition(arr, low, high);
    int pivot_rank = pi - low + 1;  // Rank of pivot in current subarray
    
    if (k == pivot_rank) {
        return arr[pi];  // Found the k-th element
    }
    else if (k < pivot_rank) {
        return randomized_select(arr, low, pi - 1, k);  // Search left
    }
    else {
        return randomized_select(arr, pi + 1, high, k - pivot_rank);  // Search right
    }
}

// Find median (middle element)
int find_median(int arr[], int n) {
    int k = (n + 1) / 2;  // For 1-based indexing
    return randomized_select(arr, 0, n - 1, k);
}
```

### ⏱️ **Expected Time Complexity Analysis**

**Best Case:** Pivot always divides array in half
```
T(n) = T(n/2) + O(n) = O(n)
```

**Average Case:** Expected linear time
```
E[T(n)] ≤ E[T(max(left_size, right_size))] + O(n)

On average, one of the subarrays has size ≤ 3n/4:
E[T(n)] ≤ T(3n/4) + O(n)

Solving: E[T(n)] = O(n)
```

### 🔬 **Deterministic Linear Time Median (Median of Medians)**

Guarantee O(n) worst-case time for median finding.

```c
#include <stdio.h>
#include <stdlib.h>

// Insertion sort for small arrays
void insertion_sort_small(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Deterministic median of medians
int median_of_medians(int arr[], int n) {
    if (n <= 5) {
        insertion_sort_small(arr, n);
        return arr[n / 2];
    }
    
    // Step 1: Divide into groups of 5
    int num_groups = (n + 4) / 5;  // Ceiling division
    int* medians = (int*)malloc(num_groups * sizeof(int));
    
    for (int i = 0; i < num_groups; i++) {
        int group_start = i * 5;
        int group_size = (group_start + 5 <= n) ? 5 : n - group_start;
        
        // Sort group and find median
        insertion_sort_small(arr + group_start, group_size);
        medians[i] = arr[group_start + group_size / 2];
    }
    
    // Step 2: Recursively find median of medians
    int median_of_med = median_of_medians(medians, num_groups);
    free(medians);
    
    return median_of_med;
}

// Deterministic select using median of medians
int deterministic_select(int arr[], int n, int k) {
    if (n <= 5) {
        insertion_sort_small(arr, n);
        return arr[k - 1];  // k is 1-based
    }
    
    // Find good pivot using median of medians
    int pivot = median_of_medians(arr, n);
    
    // Partition around the pivot
    int pivot_index = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] == pivot) {
            pivot_index = i;
            break;
        }
    }
    
    // Swap pivot to end
    int temp = arr[pivot_index];
    arr[pivot_index] = arr[n - 1];
    arr[n - 1] = temp;
    
    int pi = partition(arr, 0, n - 1);
    int pivot_rank = pi + 1;
    
    if (k == pivot_rank) {
        return arr[pi];
    }
    else if (k < pivot_rank) {
        return deterministic_select(arr, pi, k);
    }
    else {
        return deterministic_select(arr + pi + 1, n - pi - 1, k - pivot_rank);
    }
}
```

### 📊 **Why Groups of 5?**

**Recurrence Analysis:**
```
T(n) = T(⌈n/5⌉) + T(at most 7n/10) + O(n)
```

**Proof that at most 7n/10 elements remain:**
- After finding median of medians, at least ⌈(⌈n/5⌉)/2⌉ groups have median ≤ pivot
- Each such group contributes 3 elements ≤ pivot (except possibly the last group)
- So at least 3⌈(⌈n/5⌉)/2⌉ - 6 ≥ 3n/10 - 6 elements are ≤ pivot
- Similarly, at least 3n/10 - 6 elements are ≥ pivot
- Therefore, at most 7n/10 + 6 elements remain in larger subproblem

For large n: T(n) ≤ T(n/5) + T(7n/10) + O(n)

Since n/5 + 7n/10 = 9n/10 < n, we get T(n) = O(n).

**Why not groups of 3 or 7?**
- **Groups of 3:** T(n) = T(n/3) + T(2n/3) + O(n) = O(n log n) ❌
- **Groups of 7:** Works but more overhead than groups of 5 ❌
- **Groups of 5:** Optimal balance! ✅

---

## 2.4 Lower Bound for Comparison-Based Sorting

### 🔬 **Theorem:** Any comparison-based sorting algorithm requires Ω(n log n) comparisons in the worst case.

### 📊 **Proof Using Decision Trees**

**Decision Tree Model:**
- Each internal node represents a comparison (a_i ≤ a_j?)
- Each leaf represents a permutation of input
- Path from root to leaf = sequence of comparisons for that input

```mermaid
graph TD
    A["a₁ ≤ a₂?"] --> B["Yes: a₁ ≤ a₃?"]
    A --> C["No: a₂ ≤ a₃?"]
    B --> D["Yes: (a₁,a₂,a₃)"]
    B --> E["No: a₃ ≤ a₂?"]
    C --> F["Yes: (a₂,a₁,a₃)"]
    C --> G["No: ..."]
    E --> H["Yes: (a₁,a₃,a₂)"]
    E --> I["No: (a₃,a₁,a₂)"]
```

**Key Observations:**
1. Tree must have ≥ n! leaves (one for each possible permutation)
2. Binary tree with h height has ≤ 2^h leaves
3. Therefore: 2^h ≥ n! ⟹ h ≥ log₂(n!)

**Stirling's Approximation:**
```
n! ≈ √(2πn) × (n/e)^n

log₂(n!) ≈ log₂(√(2πn)) + n log₂(n/e)
         ≈ (1/2)log₂(2πn) + n log₂(n) - n log₂(e)
         ≈ n log₂(n) - n/ln(2) + O(log n)
         = Ω(n log n)
```

**Therefore:** Any comparison-based sorting requires Ω(n log n) comparisons.

### 💻 Verification Program

```c
#include <stdio.h>
#include <math.h>

// Calculate log2(n!) using Stirling's approximation
double log_factorial_stirling(int n) {
    if (n <= 1) return 0;
    return n * log2(n) - n * log2(M_E) + 0.5 * log2(2 * M_PI * n);
}

// Exact calculation of log2(n!) for verification
double log_factorial_exact(int n) {
    double result = 0;
    for (int i = 2; i <= n; i++) {
        result += log2(i);
    }
    return result;
}

int main() {
    printf("Lower Bound Analysis for Comparison-Based Sorting\n");
    printf("n\tlog₂(n!)\t≈ Stirling\tn log n\tRatio\n");
    printf("────────────────────────────────────────────────\n");
    
    for (int n = 2; n <= 20; n++) {
        double exact = log_factorial_exact(n);
        double stirling = log_factorial_stirling(n);
        double n_log_n = n * log2(n);
        double ratio = exact / n_log_n;
        
        printf("%d\t%.2f\t\t%.2f\t\t%.2f\t%.3f\n", 
               n, exact, stirling, n_log_n, ratio);
    }
    
    return 0;
}
```

---

## 2.5 Comprehensive Example and Trace

### 🧪 **Complete Example: Sorting [3, 7, 8, 5, 2, 1, 9, 6, 4]**

```c
#include <stdio.h>

// Comprehensive trace of QuickSort
void quicksort_detailed_trace(int arr[], int low, int high, int depth) {
    // Print indentation based on recursion depth
    for (int i = 0; i < depth; i++) printf("  ");
    
    if (low < high) {
        printf("Sorting subarray [%d..%d]: ", low, high);
        print_subarray(arr, low, high);
        
        int pi = partition(arr, low, high);
        
        for (int i = 0; i < depth; i++) printf("  ");
        printf("After partition (pivot at %d): ", pi);
        print_subarray(arr, low, high);
        
        quicksort_detailed_trace(arr, low, pi - 1, depth + 1);
        quicksort_detailed_trace(arr, pi + 1, high, depth + 1);
    }
}

int main() {
    int arr[] = {3, 7, 8, 5, 2, 1, 9, 6, 4};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("=== QuickSort Detailed Trace ===\n");
    printf("Initial array: ");
    print_array(arr, n, "");
    printf("\n");
    
    quicksort_detailed_trace(arr, 0, n - 1, 0);
    
    printf("\nFinal sorted array: ");
    print_array(arr, n, "");
    
    return 0;
}
```

**Expected Output:**
```
=== QuickSort Detailed Trace ===
Initial array: [3, 7, 8, 5, 2, 1, 9, 6, 4]

Sorting subarray [0..8]: [3, 7, 8, 5, 2, 1, 9, 6, 4]
After partition (pivot at 3): [3, 2, 1, 4, 5, 7, 9, 6, 8]
  Sorting subarray [0..2]: [3, 2, 1]
  After partition (pivot at 0): [1, 2, 3]
  Sorting subarray [4..8]: [5, 7, 9, 6, 8]
  After partition (pivot at 7): [5, 7, 6, 8, 9]
    Sorting subarray [4..6]: [5, 7, 6]
    After partition (pivot at 5): [5, 6, 7]
    Sorting subarray [8..8]: [9]

Final sorted array: [1, 2, 3, 4, 5, 6, 7, 8, 9]
```

---

## 📋 Summary and Key Takeaways

### 🎯 **Time Complexity Summary**

| Algorithm | Best Case | Average Case | Worst Case | Space | Stable |
|-----------|-----------|--------------|------------|-------|--------|
| Selection Sort | Θ(n²) | Θ(n²) | Θ(n²) | O(1) | No |
| QuickSort | Θ(n log n) | Θ(n log n) | Θ(n²) | O(log n) | No |
| Randomized QuickSort | Θ(n log n) | Θ(n log n) | Θ(n²) | O(log n) | No |
| QuickSelect | Θ(n) | Θ(n) | Θ(n²) | O(log n) | - |
| Median of Medians | Θ(n) | Θ(n) | Θ(n) | O(log n) | - |

### 🔑 **Key Insights**

1. **Partitioning** is the key operation in QuickSort and selection algorithms
2. **Randomization** improves expected performance and avoids worst-case inputs
3. **Lower bounds** prove that comparison-based sorting cannot be faster than Ω(n log n)
4. **Median of medians** guarantees linear time selection with clever pivot choice
5. **Expected analysis** uses probability theory to analyze average performance

### 📊 **Problem-Solving Techniques**

1. **Identify the pivot selection strategy** in partition-based algorithms
2. **Use indicator random variables** for expected time analysis
3. **Apply Master Theorem** for divide-and-conquer recurrences
4. **Consider decision trees** for lower bound proofs

---

## 🧪 Practice Problems

### Problem 1: Modified QuickSort
Implement 3-way partitioning for arrays with many duplicate elements.

### Problem 2: k-th Largest in Stream
Design a data structure to efficiently find the k-th largest element in a stream of numbers.

### Problem 3: Nuts and Bolts
Given n nuts and n bolts of different sizes, match each nut with its corresponding bolt using only nut-bolt comparisons.

---

**Next Chapter:** [Advanced Sorting Techniques →](03_advanced_sorting.md)

---
*Master these fundamental sorting concepts before proceeding to non-comparison based sorting algorithms.*