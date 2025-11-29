#include <stdio.h>
#include <limits.h>

/**
 * Find maximum element in array
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
int findMax(int arr[], int size) {
    if (size <= 0) {
        return INT_MIN;  // Return minimum integer for empty array
    }
    
    int max = arr[0];
    
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    
    return max;
}

int main() {
    int scores[] = {78, 92, 85, 95, 88, 76};
    int size = 6;
    
    int maxScore = findMax(scores, size);
    printf("Maximum score: %d\n", maxScore);
    // Output: Maximum score: 95
    
    return 0;
}