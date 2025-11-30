# Lab 11: Permutations and Combinations Generator

## 📚 Learning Objectives

- Master backtracking algorithms
- Understand recursion with choices
- Learn combinatorial mathematics
- Implement efficient generation algorithms

## 🎯 Real-Life Application

**Student Life Example**: Selecting team members for a group project (combinations), arranging presentation order (permutations), scheduling exams.

**Employee Life Example**: Resource allocation, shift scheduling, committee formation, task assignment.

## 🧠 Memory Tip

**"Permutation = Order matters, Combination = Selection only"**

**Formulas:**
- **P**(n, r) = n! / (n-r)!  [Arrangements]
- **C**(n, r) = n! / (r! × (n-r)!)  [Selections]

**Mnemonic:** "Permutation has Position, Combination has Choice"

---

## 📊 Examples

**Permutations P(3,2) of {A,B,C}:**
- AB, AC, BA, BC, CA, CB (6 permutations)

**Combinations C(3,2) of {A,B,C}:**
- AB, AC, BC (3 combinations)

---

## 💻 Complete Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 20

int count = 0;  // Global counter for results

/*
 * MATHEMATICAL FUNCTIONS
 */

/*
 * Function: factorial
 * Time Complexity: O(n)
 */
long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

/*
 * Function: nPr
 * Purpose: Calculate n! / (n-r)!
 */
long long nPr(int n, int r) {
    if (r > n) return 0;
    return factorial(n) / factorial(n - r);
}

/*
 * Function: nCr
 * Purpose: Calculate n! / (r! * (n-r)!)
 */
long long nCr(int n, int r) {
    if (r > n) return 0;
    return factorial(n) / (factorial(r) * factorial(n - r));
}

/*
 * PERMUTATIONS
 */

/*
 * Function: swap
 * Purpose: Helper function to swap two elements
 */
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/*
 * Function: printArray
 */
void printArray(int arr[], int size) {
    printf("{ ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("}\n");
}

/*
 * Function: generatePermutations
 * Purpose: Generate all permutations of n elements
 * Time Complexity: O(n!)
 * 
 * Algorithm: Heap's Algorithm
 * - Fix first element, permute rest
 * - Swap and repeat
 */
void generatePermutationsUtil(int arr[], int size, int n) {
    if (size == 1) {
        printf("%4d. ", ++count);
        printArray(arr, n);
        return;
    }
    
    for (int i = 0; i < size; i++) {
        generatePermutationsUtil(arr, size - 1, n);
        
        // Swap based on size parity
        if (size % 2 == 1) {
            swap(&arr[0], &arr[size - 1]);
        } else {
            swap(&arr[i], &arr[size - 1]);
        }
    }
}

void generatePermutations(int arr[], int n) {
    count = 0;
    printf("\n--- ALL PERMUTATIONS OF %d ELEMENTS ---\n", n);
    generatePermutationsUtil(arr, n, n);
    printf("\nTotal permutations: %d (Expected: %lld)\n", 
           count, factorial(n));
}

/*
 * Function: generatePermutationsR
 * Purpose: Generate P(n, r) - permutations of r elements from n
 * Time Complexity: O(n!/(n-r)!)
 */
void generatePermutationsR(int arr[], int n, int r, 
                           int result[], int depth, bool used[]) {
    if (depth == r) {
        printf("%4d. ", ++count);
        printArray(result, r);
        return;
    }
    
    for (int i = 0; i < n; i++) {
        if (!used[i]) {
            used[i] = true;
            result[depth] = arr[i];
            generatePermutationsR(arr, n, r, result, depth + 1, used);
            used[i] = false;
        }
    }
}

void permutationsNR(int arr[], int n, int r) {
    count = 0;
    int result[MAX];
    bool used[MAX] = {false};
    
    printf("\n--- P(%d, %d) - PERMUTATIONS ---\n", n, r);
    generatePermutationsR(arr, n, r, result, 0, used);
    printf("\nTotal: %d (Expected: %lld)\n", count, nPr(n, r));
}

/*
 * COMBINATIONS
 */

/*
 * Function: generateCombinations
 * Purpose: Generate C(n, r) - combinations of r elements from n
 * Time Complexity: O(n choose r)
 * 
 * Algorithm: Backtracking
 * - Include current element or skip it
 * - Ensure selections are in order (avoid duplicates)
 */
void generateCombinationsUtil(int arr[], int n, int r, 
                              int result[], int depth, int start) {
    if (depth == r) {
        printf("%4d. ", ++count);
        printArray(result, r);
        return;
    }
    
    // Choose elements from start to n-1
    for (int i = start; i < n; i++) {
        result[depth] = arr[i];
        // Recurse with next position, elements from i+1 onwards
        generateCombinationsUtil(arr, n, r, result, depth + 1, i + 1);
    }
}

void combinationsNR(int arr[], int n, int r) {
    count = 0;
    int result[MAX];
    
    printf("\n--- C(%d, %d) - COMBINATIONS ---\n", n, r);
    generateCombinationsUtil(arr, n, r, result, 0, 0);
    printf("\nTotal: %d (Expected: %lld)\n", count, nCr(n, r));
}

/*
 * VARIATIONS
 */

/*
 * Function: generateCombinationsWithRepetition
 * Purpose: Generate combinations allowing repetition
 * Example: C(3,2) with repetition = {1,1}, {1,2}, {1,3}, {2,2}, {2,3}, {3,3}
 */
void combinationsWithRepetitionUtil(int arr[], int n, int r,
                                    int result[], int depth, int start) {
    if (depth == r) {
        printf("%4d. ", ++count);
        printArray(result, r);
        return;
    }
    
    for (int i = start; i < n; i++) {
        result[depth] = arr[i];
        // Allow repetition: start from i (not i+1)
        combinationsWithRepetitionUtil(arr, n, r, result, depth + 1, i);
    }
}

void combinationsWithRepetition(int arr[], int n, int r) {
    count = 0;
    int result[MAX];
    
    printf("\n--- COMBINATIONS WITH REPETITION C(%d,%d) ---\n", n, r);
    combinationsWithRepetitionUtil(arr, n, r, result, 0, 0);
    printf("\nTotal: %d\n", count);
}

/*
 * Function: generateSubsets
 * Purpose: Generate all subsets (power set)
 * Total subsets = 2^n
 */
void generateSubsetsUtil(int arr[], int n, int result[], 
                        int depth, int start) {
    printf("%4d. ", ++count);
    printArray(result, depth);
    
    for (int i = start; i < n; i++) {
        result[depth] = arr[i];
        generateSubsetsUtil(arr, n, result, depth + 1, i + 1);
    }
}

void generateSubsets(int arr[], int n) {
    count = 0;
    int result[MAX];
    
    printf("\n--- ALL SUBSETS (POWER SET) ---\n");
    generateSubsetsUtil(arr, n, result, 0, 0);
    printf("\nTotal subsets: %d (Expected: %d)\n", count, 1 << n);
}

/*
 * Main demonstration
 */
int main() {
    printf("=================================================\n");
    printf("    PERMUTATIONS & COMBINATIONS GENERATOR       \n");
    printf("=================================================\n");
    
    int n, r;
    
    printf("\nEnter n (total elements): ");
    scanf("%d", &n);
    
    if (n > MAX) {
        printf("n too large! Maximum is %d\n", MAX);
        return 1;
    }
    
    // Create array [1, 2, 3, ..., n]
    int arr[MAX];
    for (int i = 0; i < n; i++) {
        arr[i] = i + 1;
    }
    
    printf("Elements: ");
    printArray(arr, n);
    
    // Menu
    while (1) {
        printf("\n=================================================\n");
        printf("MENU:\n");
        printf("1. All Permutations P(%d,%d) = %lld\n", 
               n, n, factorial(n));
        printf("2. Permutations P(n,r)\n");
        printf("3. Combinations C(n,r)\n");
        printf("4. Combinations with Repetition\n");
        printf("5. All Subsets (Power Set)\n");
        printf("6. Calculate P(n,r) and C(n,r) formulas\n");
        printf("0. Exit\n");
        printf("=================================================\n");
        printf("Choice: ");
        
        int choice;
        scanf("%d", &choice);
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1:
                if (n > 8) {
                    printf("Warning: %d! = %lld permutations. Continue? (y/n): ",
                           n, factorial(n));
                    char confirm;
                    scanf(" %c", &confirm);
                    if (confirm != 'y' && confirm != 'Y') break;
                }
                generatePermutations(arr, n);
                break;
                
            case 2:
                printf("Enter r (0 <= r <= %d): ", n);
                scanf("%d", &r);
                if (r < 0 || r > n) {
                    printf("Invalid r!\n");
                    break;
                }
                permutationsNR(arr, n, r);
                break;
                
            case 3:
                printf("Enter r (0 <= r <= %d): ", n);
                scanf("%d", &r);
                if (r < 0 || r > n) {
                    printf("Invalid r!\n");
                    break;
                }
                combinationsNR(arr, n, r);
                break;
                
            case 4:
                printf("Enter r: ");
                scanf("%d", &r);
                if (r < 0) {
                    printf("Invalid r!\n");
                    break;
                }
                combinationsWithRepetition(arr, n, r);
                break;
                
            case 5:
                if (n > 10) {
                    printf("Warning: 2^%d = %d subsets. Continue? (y/n): ",
                           n, 1 << n);
                    char confirm;
                    scanf(" %c", &confirm);
                    if (confirm != 'y' && confirm != 'Y') break;
                }
                generateSubsets(arr, n);
                break;
                
            case 6:
                printf("Enter r: ");
                scanf("%d", &r);
                if (r < 0 || r > n) {
                    printf("Invalid r!\n");
                    break;
                }
                printf("\nFormula Results:\n");
                printf("P(%d,%d) = %d! / (%d-%d)! = %lld\n", 
                       n, r, n, n, r, nPr(n, r));
                printf("C(%d,%d) = %d! / (%d! × %d!) = %lld\n",
                       n, r, n, r, n-r, nCr(n, r));
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    }
    
    printf("\nThank you!\n");
    return 0;
}
```

---

## 🔍 Complexity Analysis

| Operation                  | Time           | Space  |
|----------------------------|----------------|--------|
| P(n,n) All Permutations    | O(n!)          | O(n)   |
| P(n,r) r-Permutations      | O(n!/(n-r)!)   | O(r)   |
| C(n,r) r-Combinations      | O(nCr)         | O(r)   |
| All Subsets                | O(2^n)         | O(n)   |

---

## 🎓 Practice Problems

1. Generate derangements (permutations where no element is in original position)
2. Generate k-permutations in lexicographic order
3. Find next permutation
4. Generate partitions of a set
5. Generate combinations summing to target
6. Count inversions in permutation
7. Generate circular permutations
8. Implement iterative permutation generation

---

## ✅ Knowledge Check

1. **Q:** Difference between P(n,r) and C(n,r)?
   **A:** Permutation considers order; combination doesn't.

2. **Q:** Why is P(n,r) always >= C(n,r)?
   **A:** Each combination has r! permutations.

3. **Q:** How many subsets does a set of n elements have?
   **A:** 2^n (including empty set and full set).

4. **Q:** What's the relationship: P(n,r) = C(n,r) × ?
   **A:** P(n,r) = C(n,r) × r!

---

## 📝 Lab Checklist

- [ ] Implement factorial function
- [ ] Generate all permutations
- [ ] Implement P(n,r)
- [ ] Implement C(n,r)
- [ ] Test with various n and r
- [ ] Handle edge cases (r=0, r=n)
- [ ] Verify counts with formulas
- [ ] Implement power set generation
- [ ] Add combinations with repetition
- [ ] Optimize for large inputs

---

**Happy Coding! 🚀**

*"In combinatorics, the possibilities multiply faster than you think!"*
