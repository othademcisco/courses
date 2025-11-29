# Divide and Conquer - Algorithm Paradigm

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Paradigm Strategy](#paradigm-strategy)
3. [Classic Examples](#classic-examples)
4. [Time Complexity Analysis](#time-complexity-analysis)
5. [Practice Problems](#practice-problems)

---

## Introduction

**Divide and Conquer** is an algorithm design paradigm that solves problems by:

1. **Divide**: Break problem into smaller subproblems
2. **Conquer**: Solve subproblems recursively
3. **Combine**: Merge solutions to get final answer

---

## Paradigm Strategy

```text
Original Problem
      ↓
   DIVIDE
      ↓
  Subproblem 1    Subproblem 2
      ↓                ↓
   CONQUER          CONQUER
      ↓                ↓
  Solution 1       Solution 2
      ↓                ↓
        ← COMBINE →
              ↓
      Final Solution
```

---

## Classic Examples

### 1. Merge Sort

```c
#include <stdio.h>
#include <stdlib.h>

/**
 * Merge two sorted subarrays
 * Time: O(n)
 */
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    // Create temp arrays
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    
    // Copy data
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    // Merge back
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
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

/**
 * Merge Sort
 * Time: O(n log n)
 * Space: O(n)
 */
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        // Divide
        mergeSort(arr, left, mid);      // Sort left half
        mergeSort(arr, mid + 1, right); // Sort right half
        
        // Combine
        merge(arr, left, mid, right);
    }
}

int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    
    mergeSort(arr, 0, n - 1);
    
    printf("\nSorted: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    
    return 0;
}
```

### 2. Quick Sort

```c
#include <stdio.h>

/**
 * Partition array
 * Time: O(n)
 */
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            // Swap
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    // Place pivot in correct position
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;
}

/**
 * Quick Sort
 * Time: O(n log n) average, O(n²) worst
 * Space: O(log n) for recursion
 */
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        // Partition
        int pi = partition(arr, low, high);
        
        // Divide and Conquer
        quickSort(arr, low, pi - 1);   // Sort left
        quickSort(arr, pi + 1, high);  // Sort right
    }
}

int main() {
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    
    quickSort(arr, 0, n - 1);
    
    printf("\nSorted: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    
    return 0;
}
```

### 3. Binary Search (Divide & Conquer)

```c
/**
 * Binary Search (Recursive D&C)
 * Time: O(log n)
 */
int binarySearch(int arr[], int left, int right, int target) {
    if (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (arr[mid] == target) {
            return mid;
        }
        
        // Divide and search in one half
        if (arr[mid] > target) {
            return binarySearch(arr, left, mid - 1, target);
        }
        return binarySearch(arr, mid + 1, right, target);
    }
    return -1;
}
```

### 4. Maximum Subarray (Kadane's using D&C)

```c
#include <stdio.h>
#include <limits.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

/**
 * Find max crossing subarray
 */
int maxCrossingSum(int arr[], int left, int mid, int right) {
    int sum = 0;
    int leftSum = INT_MIN;
    
    for (int i = mid; i >= left; i--) {
        sum += arr[i];
        if (sum > leftSum) {
            leftSum = sum;
        }
    }
    
    sum = 0;
    int rightSum = INT_MIN;
    for (int i = mid + 1; i <= right; i++) {
        sum += arr[i];
        if (sum > rightSum) {
            rightSum = sum;
        }
    }
    
    return leftSum + rightSum;
}

/**
 * Maximum Subarray using Divide & Conquer
 * Time: O(n log n)
 */
int maxSubarraySum(int arr[], int left, int right) {
    if (left == right) {
        return arr[left];
    }
    
    int mid = left + (right - left) / 2;
    
    // Divide & Conquer
    int leftMax = maxSubarraySum(arr, left, mid);
    int rightMax = maxSubarraySum(arr, mid + 1, right);
    int crossMax = maxCrossingSum(arr, left, mid, right);
    
    // Combine
    return max(max(leftMax, rightMax), crossMax);
}

int main() {
    int arr[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    int maxSum = maxSubarraySum(arr, 0, n - 1);
    printf("Maximum subarray sum: %d\n", maxSum);
    
    return 0;
}
```

### 5. Closest Pair of Points

```c
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>

typedef struct {
    int x, y;
} Point;

float dist(Point p1, Point p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + 
                (p1.y - p2.y) * (p1.y - p2.y));
}

/**
 * Brute force for small arrays
 */
float bruteForce(Point P[], int n) {
    float min = FLT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            float d = dist(P[i], P[j]);
            if (d < min) {
                min = d;
            }
        }
    }
    return min;
}

float min(float a, float b) {
    return (a < b) ? a : b;
}

/**
 * Find closest distance in strip
 */
float stripClosest(Point strip[], int size, float d) {
    float minDist = d;
    
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size && (strip[j].y - strip[i].y) < minDist; j++) {
            float distance = dist(strip[i], strip[j]);
            if (distance < minDist) {
                minDist = distance;
            }
        }
    }
    return minDist;
}

/**
 * Closest Pair using Divide & Conquer
 * Time: O(n log n)
 */
float closestUtil(Point Px[], Point Py[], int n) {
    if (n <= 3) {
        return bruteForce(Px, n);
    }
    
    int mid = n / 2;
    Point midPoint = Px[mid];
    
    // Divide points
    Point Pyl[mid], Pyr[n - mid];
    int li = 0, ri = 0;
    for (int i = 0; i < n; i++) {
        if (Py[i].x <= midPoint.x && li < mid) {
            Pyl[li++] = Py[i];
        } else {
            Pyr[ri++] = Py[i];
        }
    }
    
    // Conquer
    float dl = closestUtil(Px, Pyl, mid);
    float dr = closestUtil(Px + mid, Pyr, n - mid);
    
    float d = min(dl, dr);
    
    // Find points in strip
    Point strip[n];
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (abs(Py[i].x - midPoint.x) < d) {
            strip[j++] = Py[i];
        }
    }
    
    // Combine
    return min(d, stripClosest(strip, j, d));
}

int compareX(const void *a, const void *b) {
    return ((Point*)a)->x - ((Point*)b)->x;
}

int compareY(const void *a, const void *b) {
    return ((Point*)a)->y - ((Point*)b)->y;
}

float closest(Point P[], int n) {
    Point Px[n], Py[n];
    for (int i = 0; i < n; i++) {
        Px[i] = Py[i] = P[i];
    }
    
    qsort(Px, n, sizeof(Point), compareX);
    qsort(Py, n, sizeof(Point), compareY);
    
    return closestUtil(Px, Py, n);
}

int main() {
    Point P[] = {{2, 3}, {12, 30}, {40, 50}, {5, 1}, {12, 10}, {3, 4}};
    int n = sizeof(P) / sizeof(P[0]);
    
    printf("Smallest distance: %.2f\n", closest(P, n));
    
    return 0;
}
```

---

## Time Complexity Analysis

### Master Theorem

For recurrence: T(n) = aT(n/b) + f(n)

1. If f(n) = O(n^c) where c < log_b(a): **T(n) = Θ(n^log_b(a))**
2. If f(n) = Θ(n^c) where c = log_b(a): **T(n) = Θ(n^c log n)**
3. If f(n) = Ω(n^c) where c > log_b(a): **T(n) = Θ(f(n))**

### Examples

- Merge Sort: T(n) = 2T(n/2) + O(n) → **O(n log n)**
- Binary Search: T(n) = T(n/2) + O(1) → **O(log n)**
- Strassen's Matrix: T(n) = 7T(n/2) + O(n²) → **O(n^2.81)**

---

## Practice Problems

1. **Count inversions in array**
2. **Find peak element**
3. **Median of two sorted arrays**
4. **Power function (x^n) in O(log n)**
5. **Karatsuba multiplication**
6. **Strassen's matrix multiplication**

---

**Previous**: [← Graphs](08_Graphs.md) | **Next**: [Greedy Algorithms →](10_Greedy_Algorithms.md)

*📌 Divide and Conquer gives us O(n log n) for many problems!*
