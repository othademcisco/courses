#include <stdio.h>
#include <limits.h>

/**
 * Find minimum element recursively
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
int findMinRecursive(int arr[], int size) {
    // Base case: only one element
    if (size == 1) {
        return arr[0];
    }
    
    // Recursive call for remaining array
    int minRest = findMinRecursive(arr + 1, size - 1);
    
    // Return minimum of first element and rest
    return (arr[0] < minRest) ? arr[0] : minRest;
}

int main() {
    int arr[] = {45, 23, 67, 12, 89, 34};
    int size = 6;
    
    int minVal = findMinRecursive(arr, size);
    printf("Minimum value: %d\n", minVal);
    // Output: Minimum value: 12
    
    return 0;
}