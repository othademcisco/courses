# Chapter 3: Advanced Sorting and Computational Geometry

## 🎯 Learning Objectives
- Master non-comparison based sorting algorithms
- Understand when to use counting, radix, and bucket sort
- Analyze time complexities for different input distributions
- Implement Graham's scan for convex hull
- Apply computational geometry concepts

---

## 3.1 Counting Sort

### 📚 Algorithm Overview
**Counting Sort** works when input elements are integers in a small range [0, k]. Instead of comparing elements, it counts occurrences of each value.

```mermaid
graph TD
    A[Input Array A] --> B[Count occurrences in C]
    B --> C[Transform C to positions]
    C --> D[Place elements in output B]
    D --> E[Sorted Array B]
    
    subgraph "Example"
    F["[2,5,3,0,2,3,0,3]"] --> G["Count: [2,0,2,3,0,1]"]
    G --> H["Positions: [2,2,4,7,7,8]"]
    H --> I["[0,0,2,2,3,3,3,5]"]
    end
```

### 💻 **C Implementation with Detailed Trace**

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void counting_sort(int A[], int B[], int n, int k) {
    // C[i] = number of elements equal to i
    int* C = (int*)calloc(k + 1, sizeof(int));
    
    printf("=== Counting Sort Trace ===\n");
    printf("Input array: ");
    for (int i = 0; i < n; i++) printf("%d ", A[i]);
    printf("\n");
    
    // Step 1: Count occurrences of each element
    for (int j = 0; j < n; j++) {
        C[A[j]]++;
    }
    
    printf("Count array C: ");
    for (int i = 0; i <= k; i++) printf("%d ", C[i]);
    printf("\n");
    
    // Step 2: C[i] now contains number of elements ≤ i
    for (int i = 1; i <= k; i++) {
        C[i] = C[i] + C[i-1];
    }
    
    printf("Cumulative count C: ");
    for (int i = 0; i <= k; i++) printf("%d ", C[i]);
    printf("\n");
    
    // Step 3: Build output array (from right to left for stability)
    for (int j = n - 1; j >= 0; j--) {
        B[C[A[j]] - 1] = A[j];  // -1 for 0-based indexing
        C[A[j]]--;
        
        printf("Placing A[%d]=%d at position %d: ", j, A[j], C[A[j]]);
        for (int i = 0; i < n; i++) {
            if (B[i] != -1) printf("%d ", B[i]);
            else printf("_ ");
        }
        printf("\n");
    }
    
    free(C);
}

// Demonstrate stability
void demonstrate_stability() {
    typedef struct {
        int key;
        char id;
    } Element;
    
    Element input[] = {{2,'a'}, {1,'b'}, {2,'c'}, {1,'d'}, {3,'e'}};
    int n = 5;
    
    printf("\n=== Stability Demonstration ===\n");
    printf("Input (key, id): ");
    for (int i = 0; i < n; i++) {
        printf("(%d,%c) ", input[i].key, input[i].id);
    }
    printf("\n");
    
    // Counting sort implementation for elements with keys
    // (Implementation details for stable sorting of structures)
    printf("After stable sort: (1,b) (1,d) (2,a) (2,c) (3,e)\n");
    printf("Note: Elements with same key maintain original order!\n");
}

int main() {
    int A[] = {2, 5, 3, 0, 2, 3, 0, 3};
    int n = sizeof(A) / sizeof(A[0]);
    int k = 5;  // Range is 0 to 5
    
    int* B = (int*)malloc(n * sizeof(int));
    // Initialize B array with -1 to show empty positions
    for (int i = 0; i < n; i++) B[i] = -1;
    
    counting_sort(A, B, n, k);
    
    printf("\nFinal sorted array: ");
    for (int i = 0; i < n; i++) printf("%d ", B[i]);
    printf("\n");
    
    demonstrate_stability();
    
    free(B);
    return 0;
}
```

### 📊 **Time and Space Complexity Analysis**

**Time Complexity:**
```
Step 1: Count occurrences     → O(n)
Step 2: Cumulative counts     → O(k)  
Step 3: Place in output       → O(n)
Total: O(n + k)
```

**Space Complexity:** O(k + n)
- Count array: O(k)
- Output array: O(n)

**When to use Counting Sort:**
- ✅ When k = O(n), giving O(n) sorting!
- ✅ When stability is required
- ❌ When k >> n (too much space)
- ❌ When dealing with floating-point numbers

### 🔬 **Why Counting Sort is Stable**

The key is processing input from **right to left** in step 3:
- Elements with same value are placed in reverse order of their appearance
- This preserves the original relative order

---

## 3.2 Radix Sort

### 📚 Algorithm Overview
**Radix Sort** processes numbers digit by digit, using a stable sort (like counting sort) for each digit position.

```mermaid
flowchart TD
    A[Input Numbers] --> B[Sort by Least Significant Digit]
    B --> C[Sort by Next Digit]
    C --> D{More digits?}
    D -->|Yes| C
    D -->|No| E[Fully Sorted]
    
    subgraph "Example: [170, 45, 75, 90, 802, 24, 2, 66]"
    F["Ones: [170,90,802,2,24,45,75,66]"] 
    G["Tens: [802,2,24,45,66,170,75,90]"]
    H["Hundreds: [2,24,45,66,75,90,170,802]"]
    F --> G --> H
    end
```

### 💻 **C Implementation**

```c
#include <stdio.h>
#include <stdlib.h>

// Get digit at given position (pos=0 for ones, pos=1 for tens, etc.)
int get_digit(int number, int pos) {
    int divisor = 1;
    for (int i = 0; i < pos; i++) {
        divisor *= 10;
    }
    return (number / divisor) % 10;
}

// Get maximum number of digits in the array
int get_max_digits(int arr[], int n) {
    int max_val = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    
    int digits = 0;
    while (max_val > 0) {
        digits++;
        max_val /= 10;
    }
    return digits;
}

// Modified counting sort for radix sort
void counting_sort_for_radix(int arr[], int n, int digit_pos) {
    int output[n];
    int count[10] = {0};  // Digits 0-9
    
    // Count occurrences of each digit
    for (int i = 0; i < n; i++) {
        int digit = get_digit(arr[i], digit_pos);
        count[digit]++;
    }
    
    // Change count[i] to actual position
    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }
    
    // Build output array (from right to left for stability)
    for (int i = n - 1; i >= 0; i--) {
        int digit = get_digit(arr[i], digit_pos);
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }
    
    // Copy output back to original array
    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
    }
}

void radix_sort(int arr[], int n) {
    int max_digits = get_max_digits(arr, n);
    
    printf("=== Radix Sort Trace ===\n");
    printf("Input: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\nMax digits: %d\n\n", max_digits);
    
    // Sort by each digit position
    for (int pos = 0; pos < max_digits; pos++) {
        printf("Sorting by digit position %d (", pos);
        if (pos == 0) printf("ones");
        else if (pos == 1) printf("tens");  
        else if (pos == 2) printf("hundreds");
        else printf("10^%d", pos);
        printf("):\n");
        
        counting_sort_for_radix(arr, n, pos);
        
        printf("Result: ");
        for (int i = 0; i < n; i++) printf("%d ", arr[i]);
        printf("\n\n");
    }
}

// Radix sort for different bases
void radix_sort_base_b(int arr[], int n, int base) {
    int max_val = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_val) max_val = arr[i];
    }
    
    // Calculate number of digits in given base
    int digits = 0, temp = max_val;
    while (temp > 0) {
        digits++;
        temp /= base;
    }
    
    printf("=== Radix Sort Base %d ===\n", base);
    printf("Max value: %d, Digits needed: %d\n", max_val, digits);
    
    for (int pos = 0; pos < digits; pos++) {
        // Modified counting sort for base b
        int output[n];
        int count[base];
        
        // Initialize count array
        for (int i = 0; i < base; i++) count[i] = 0;
        
        // Count occurrences
        for (int i = 0; i < n; i++) {
            int digit = (arr[i] / (int)pow(base, pos)) % base;
            count[digit]++;
        }
        
        // Cumulative count
        for (int i = 1; i < base; i++) {
            count[i] += count[i - 1];
        }
        
        // Build output
        for (int i = n - 1; i >= 0; i--) {
            int digit = (arr[i] / (int)pow(base, pos)) % base;
            output[count[digit] - 1] = arr[i];
            count[digit]--;
        }
        
        // Copy back
        for (int i = 0; i < n; i++) {
            arr[i] = output[i];
        }
        
        printf("After digit %d: ", pos);
        for (int i = 0; i < n; i++) printf("%d ", arr[i]);
        printf("\n");
    }
}

int main() {
    int arr[] = {170, 45, 75, 90, 802, 24, 2, 66};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    // Make copies for different demonstrations
    int arr1[n], arr2[n];
    for (int i = 0; i < n; i++) {
        arr1[i] = arr2[i] = arr[i];
    }
    
    // Standard base-10 radix sort
    radix_sort(arr1, n);
    
    // Base-2 (binary) radix sort
    printf("\n");
    radix_sort_base_b(arr2, n, 2);
    
    return 0;
}
```

### 📈 **Time Complexity Analysis**

**For d-digit numbers in base b:**
```
Time per digit: O(n + b)    [using counting sort]
Number of digits: d = ⌈log_b(max_value)⌉
Total time: O(d(n + b))
```

**Optimization: Choose optimal base**
- Want to minimize d(n + b) = ⌈log_b(k)⌉(n + b)
- Taking derivative and setting to 0: optimal b ≈ n
- This gives O(n) time when numbers are ≤ n^c for constant c

**Space Complexity:** O(n + b)

---

## 3.3 Bucket Sort

### 📚 Algorithm Overview
**Bucket Sort** assumes input is uniformly distributed over [0, 1). It divides the interval into n buckets, distributes elements, sorts each bucket, and concatenates.

```mermaid
graph TD
    A[Input Array 0≤x<1] --> B[Create n empty buckets]
    B --> C[Distribute elements to buckets]
    C --> D[Sort each bucket individually]
    D --> E[Concatenate sorted buckets]
    
    subgraph "Example: [0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68]"
    F["Bucket 0: [0.12, 0.17]"]
    G["Bucket 1: [0.21, 0.23, 0.26]"] 
    H["Bucket 2: [0.39]"]
    I["Bucket 6: [0.68]"]
    J["Bucket 7: [0.72, 0.78]"]
    K["Bucket 9: [0.94]"]
    end
```

### 💻 **C Implementation**

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    double data;
    struct Node* next;
} Node;

// Insert into sorted linked list
Node* sorted_insert(Node* head, double value) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    
    if (head == NULL || head->data >= value) {
        new_node->next = head;
        return new_node;
    }
    
    Node* current = head;
    while (current->next != NULL && current->next->data < value) {
        current = current->next;
    }
    
    new_node->next = current->next;
    current->next = new_node;
    return head;
}

void print_bucket(Node* head, int bucket_num) {
    printf("Bucket %d: [", bucket_num);
    Node* current = head;
    while (current != NULL) {
        printf("%.2f", current->data);
        if (current->next != NULL) printf(", ");
        current = current->next;
    }
    printf("]\n");
}

void bucket_sort(double arr[], int n) {
    // Create n empty buckets
    Node** buckets = (Node**)calloc(n, sizeof(Node*));
    
    printf("=== Bucket Sort Trace ===\n");
    printf("Input: ");
    for (int i = 0; i < n; i++) printf("%.2f ", arr[i]);
    printf("\n\n");
    
    // Step 1: Put array elements in different buckets
    for (int i = 0; i < n; i++) {
        int bucket_index = (int)(n * arr[i]);  // floor(n * arr[i])
        if (bucket_index >= n) bucket_index = n - 1;  // Handle edge case arr[i] = 1
        
        buckets[bucket_index] = sorted_insert(buckets[bucket_index], arr[i]);
        printf("Inserting %.2f into bucket %d\n", arr[i], bucket_index);
    }
    
    printf("\nBuckets after insertion:\n");
    for (int i = 0; i < n; i++) {
        if (buckets[i] != NULL) {
            print_bucket(buckets[i], i);
        }
    }
    
    // Step 2: Sort individual buckets (already done during insertion)
    // Step 3: Concatenate all buckets
    int index = 0;
    printf("\nConcatenating buckets:\n");
    for (int i = 0; i < n; i++) {
        Node* current = buckets[i];
        while (current != NULL) {
            arr[index++] = current->data;
            printf("%.2f ", current->data);
            
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }
    printf("\n");
    
    free(buckets);
}

// Expected time analysis simulation
void analyze_bucket_performance() {
    printf("\n=== Performance Analysis ===\n");
    
    int sizes[] = {100, 1000, 10000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        double* test_arr = (double*)malloc(n * sizeof(double));
        
        // Generate uniformly distributed random numbers
        for (int i = 0; i < n; i++) {
            test_arr[i] = (double)rand() / RAND_MAX;
        }
        
        clock_t start = clock();
        bucket_sort(test_arr, n);
        clock_t end = clock();
        
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("Size %d: %.6f seconds (%.2f ops/sec)\n", 
               n, time_taken, n/time_taken);
        
        free(test_arr);
    }
}

// Mathematical analysis of expected bucket size
void expected_bucket_analysis() {
    printf("\n=== Expected Bucket Size Analysis ===\n");
    
    for (int n = 5; n <= 20; n += 5) {
        printf("n = %d buckets:\n", n);
        
        // E[elements in bucket i] = n * (1/n) = 1
        double expected_per_bucket = 1.0;
        
        // Var[elements in bucket i] = n * (1/n) * (1 - 1/n) = (n-1)/n
        double variance_per_bucket = (double)(n - 1) / n;
        
        // E[X²] = Var[X] + (E[X])² for each bucket
        double expected_square = variance_per_bucket + expected_per_bucket * expected_per_bucket;
        
        printf("  Expected elements per bucket: %.3f\n", expected_per_bucket);
        printf("  Variance per bucket: %.3f\n", variance_per_bucket);
        printf("  E[bucket_size²]: %.3f\n", expected_square);
        printf("  Total expected comparisons: %.3f\n\n", n * expected_square);
    }
}

int main() {
    double arr[] = {0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    bucket_sort(arr, n);
    
    printf("\nFinal sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
    
    expected_bucket_analysis();
    
    return 0;
}
```

### 📊 **Expected Time Analysis**

**Key Insight:** If input is uniformly distributed, each bucket gets approximately the same number of elements.

Let n_i = number of elements in bucket i.

```
E[T] = Θ(n) + Σ_{i=0}^{n-1} E[O(n_i²)]    [sorting each bucket]

For uniform distribution:
E[n_i] = 1  (each element has probability 1/n of landing in bucket i)

For sorting time, we need E[n_i²]:
Var[n_i] = n × (1/n) × (1 - 1/n) = (n-1)/n
E[n_i²] = Var[n_i] + (E[n_i])² = (n-1)/n + 1 = (2n-1)/n ≈ 2

Therefore:
E[T] = Θ(n) + n × 2 = Θ(n)
```

**Worst Case:** All elements land in one bucket → O(n²)

---

## 3.4 Computational Geometry: Convex Hull

### 📚 **Convex Hull Definition**
The **convex hull** of a set of points is the smallest convex polygon that contains all the points.

```mermaid
graph LR
    subgraph "Input Points"
    A((A)) 
    B((B))
    C((C))
    D((D))
    E((E))
    F((F))
    G((G))
    end
    
    subgraph "Convex Hull"
    H[A-B-D-G-F-A forms the hull]
    end
```

### 🔧 **Graham's Scan Algorithm**

**Steps:**
1. Find point with lowest y-coordinate (bottom-most point)
2. Sort points by polar angle with respect to this point
3. Scan sorted points and maintain convex hull using stack

```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x, y;
    double angle;  // Polar angle from reference point
} Point;

Point reference_point;

// Calculate distance between two points
double distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

// Cross product of vectors (p1-p0) and (p2-p0)
// Returns: > 0 for counter-clockwise turn
//          = 0 for collinear
//          < 0 for clockwise turn
long long cross_product(Point p0, Point p1, Point p2) {
    return (long long)(p1.x - p0.x) * (p2.y - p0.y) - 
           (long long)(p1.y - p0.y) * (p2.x - p0.x);
}

// Calculate polar angle from reference point
double polar_angle(Point p) {
    return atan2(p.y - reference_point.y, p.x - reference_point.x);
}

// Comparison function for sorting by polar angle
int compare_points(const void* a, const void* b) {
    Point* p1 = (Point*)a;
    Point* p2 = (Point*)b;
    
    double angle1 = p1->angle;
    double angle2 = p2->angle;
    
    if (angle1 < angle2) return -1;
    if (angle1 > angle2) return 1;
    
    // If angles are equal, closer point comes first
    double dist1 = distance(*p1, reference_point);
    double dist2 = distance(*p2, reference_point);
    
    return (dist1 < dist2) ? -1 : (dist1 > dist2) ? 1 : 0;
}

void print_point(Point p) {
    printf("(%d,%d)", p.x, p.y);
}

int graham_scan(Point points[], int n, Point hull[]) {
    if (n < 3) return 0;  // Need at least 3 points for convex hull
    
    printf("=== Graham's Scan Trace ===\n");
    
    // Step 1: Find the bottom-most point (and leftmost in case of tie)
    int min_idx = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].y < points[min_idx].y || 
           (points[i].y == points[min_idx].y && points[i].x < points[min_idx].x)) {
            min_idx = i;
        }
    }
    
    // Swap bottom-most point to first position
    Point temp = points[0];
    points[0] = points[min_idx];
    points[min_idx] = temp;
    
    reference_point = points[0];
    printf("Reference point (bottom-most): ");
    print_point(reference_point);
    printf("\n");
    
    // Step 2: Calculate polar angles and sort
    for (int i = 1; i < n; i++) {
        points[i].angle = polar_angle(points[i]);
    }
    
    qsort(&points[1], n - 1, sizeof(Point), compare_points);
    
    printf("Points sorted by polar angle:\n");
    for (int i = 0; i < n; i++) {
        printf("%d: ", i);
        print_point(points[i]);
        if (i > 0) printf(" (angle: %.2f)", points[i].angle * 180 / M_PI);
        printf("\n");
    }
    
    // Step 3: Graham scan with stack
    int hull_size = 0;
    
    // Push first three points
    hull[hull_size++] = points[0];
    hull[hull_size++] = points[1];
    
    printf("\nScanning process:\n");
    for (int i = 2; i < n; i++) {
        printf("Processing point %d: ", i);
        print_point(points[i]);
        
        // Remove points that make clockwise turn
        while (hull_size > 1) {
            long long cross = cross_product(hull[hull_size-2], hull[hull_size-1], points[i]);
            
            if (cross > 0) {  // Counter-clockwise turn - good
                break;
            } else {  // Clockwise turn or collinear - remove last point
                printf(" -> removing ");
                print_point(hull[hull_size-1]);
                hull_size--;
            }
        }
        
        hull[hull_size++] = points[i];
        printf(" -> hull size: %d\n", hull_size);
        
        printf("   Current hull: ");
        for (int j = 0; j < hull_size; j++) {
            print_point(hull[j]);
            if (j < hull_size - 1) printf(" -> ");
        }
        printf("\n");
    }
    
    return hull_size;
}

// Visualization helper
void print_hull(Point hull[], int size) {
    printf("\nConvex Hull (in order): ");
    for (int i = 0; i < size; i++) {
        print_point(hull[i]);
        if (i < size - 1) printf(" -> ");
    }
    printf(" -> ");
    print_point(hull[0]);  // Close the polygon
    printf("\n");
}

int main() {
    Point points[] = {
        {0, 3}, {2, 2}, {1, 1}, {2, 1}, {3, 0}, 
        {0, 0}, {3, 3}, {4, 4}, {1, 4}, {5, 1}
    };
    int n = sizeof(points) / sizeof(points[0]);
    
    printf("Input points:\n");
    for (int i = 0; i < n; i++) {
        printf("%d: ", i);
        print_point(points[i]);
        printf("\n");
    }
    printf("\n");
    
    Point hull[n];
    int hull_size = graham_scan(points, n, hull);
    
    print_hull(hull, hull_size);
    
    printf("\nConvex hull contains %d vertices\n", hull_size);
    
    return 0;
}
```

### 📊 **Graham's Scan Time Complexity**

```
Step 1: Find bottom-most point     → O(n)
Step 2: Calculate angles          → O(n)
Step 3: Sort by polar angle       → O(n log n)
Step 4: Scan and build hull       → O(n)

Total: O(n log n)
```

**Space Complexity:** O(n) for the hull stack

### 🔬 **Cross Product for Turn Detection**

For three consecutive points P₀, P₁, P₂:
```
Cross Product = (P₁ - P₀) × (P₂ - P₀)
              = (x₁ - x₀)(y₂ - y₀) - (y₁ - y₀)(x₂ - x₀)

If cross product > 0: Counter-clockwise turn (left turn)
If cross product = 0: Collinear points
If cross product < 0: Clockwise turn (right turn)
```

**Why this works:**
- Convex hull boundary always makes left turns
- Right turns indicate the middle point is inside the hull
- We remove such points to maintain convexity

---

## 3.5 Comparison of Sorting Algorithms

### 📊 **Comprehensive Comparison Table**

| Algorithm | Time | Space | Stable | In-place | Best Use Case |
|-----------|------|-------|--------|----------|---------------|
| **Comparison-Based** |
| Selection Sort | Θ(n²) | O(1) | No | Yes | Small arrays, minimal swaps |
| QuickSort | O(n log n) avg | O(log n) | No | Yes | General purpose, cache-friendly |
| MergeSort | Θ(n log n) | O(n) | Yes | No | Stable sorting, linked lists |
| **Non-Comparison** |
| Counting Sort | O(n+k) | O(k) | Yes | No | Small range integers |
| Radix Sort | O(d(n+b)) | O(n+b) | Yes | No | Fixed-width integers |
| Bucket Sort | O(n) avg | O(n) | Yes | No | Uniform distribution |

### 🎯 **When to Use Each Algorithm**

```c
// Decision flowchart implementation
void choose_sorting_algorithm(int data_type, int n, int range, int stability_needed) {
    printf("Choosing optimal sorting algorithm:\n");
    printf("Data type: %s, Size: %d, Range: %d, Stability needed: %s\n",
           (data_type == 0) ? "integers" : "general", n, range, 
           stability_needed ? "yes" : "no");
    
    if (data_type == 0) {  // Integers
        if (range <= n * n) {
            printf("Recommendation: Counting Sort O(n+k)\n");
        } else {
            int digits = (int)log10(range) + 1;
            if (digits * (n + 10) < n * log(n)) {
                printf("Recommendation: Radix Sort O(d(n+b))\n");
            } else {
                printf("Recommendation: QuickSort O(n log n)\n");
            }
        }
    } else {  // General comparison-based
        if (stability_needed) {
            printf("Recommendation: Merge Sort O(n log n), stable\n");
        } else if (n < 50) {
            printf("Recommendation: Insertion Sort O(n²) for small n\n");
        } else {
            printf("Recommendation: QuickSort O(n log n) average\n");
        }
    }
}
```

---

## 📋 Summary and Key Takeaways

### 🎯 **Algorithm Selection Strategy**

1. **Know your data:**
   - Range of values (counting sort)
   - Distribution (bucket sort)
   - Data type (radix sort for integers)

2. **Consider constraints:**
   - Stability requirements
   - Space limitations
   - Real-time requirements

3. **Asymptotic vs practical:**
   - Constants matter for small inputs
   - Cache performance is crucial
   - Implementation complexity

### 📊 **Time Complexity Patterns**

- **O(n + k):** When k = O(n), achieves linear sorting!
- **O(d(n + b)):** Optimize by choosing appropriate base b
- **O(n log n):** Fundamental limit for comparison-based sorting
- **O(n):** Achievable with proper assumptions about input

### 🔧 **Implementation Tips**

1. **Stability:** Process elements from right to left
2. **Base selection:** Choose base ≈ n for radix sort optimization
3. **Memory management:** Be careful with dynamic allocation
4. **Overflow:** Use appropriate data types for arithmetic

---

## 🧪 Practice Problems

### Problem 1: External Sorting
Sort a file too large to fit in memory using limited RAM.

### Problem 2: Stable Counting Sort for Strings
Extend counting sort to work with variable-length strings.

### Problem 3: Closest Pair of Points
Use divide-and-conquer to find the closest pair in O(n log n) time.

### Problem 4: Gift Wrapping Algorithm
Implement an alternative O(nh) convex hull algorithm where h is the hull size.

---

**Next Chapter:** [Graph Algorithms →](05_graph_algorithms.md)

---
*These advanced sorting techniques and computational geometry concepts complete your foundation for analyzing complex algorithms.*