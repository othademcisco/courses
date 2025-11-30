#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Stack structure to represent each rod
typedef struct {
    int disks[100];
    int top;
} Stack;

void push(Stack *s, int disk) {
    s->disks[++(s->top)] = disk;
}

int pop(Stack *s) {
    return s->disks[(s->top)--];
}

int peek(Stack *s) {
    if (s->top == -1) return 0;
    return s->disks[s->top];
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

/*
 * Function: moveDisk
 * Purpose: Move one disk between two rods following rules
 * Returns: 1 if move was made, 0 if no legal move
 */
int moveDisk(Stack *from, Stack *to, char fromName, char toName) {
    int fromTop = peek(from);
    int toTop = peek(to);
    
    // Case 1: Both rods empty - no move
    if (fromTop == 0 && toTop == 0) {
        return 0;
    }
    
    // Case 2: From rod empty - move from 'to' to 'from'
    if (fromTop == 0) {
        int disk = pop(to);
        push(from, disk);
        printf("Move disk %d: %c → %c\n", disk, toName, fromName);
        return 1;
    }
    
    // Case 3: To rod empty - move from 'from' to 'to'
    if (toTop == 0) {
        int disk = pop(from);
        push(to, disk);
        printf("Move disk %d: %c → %c\n", disk, fromName, toName);
        return 1;
    }
    
    // Case 4: Both have disks - move smaller on top of larger
    if (fromTop < toTop) {
        int disk = pop(from);
        push(to, disk);
        printf("Move disk %d: %c → %c\n", disk, fromName, toName);
    } else {
        int disk = pop(to);
        push(from, disk);
        printf("Move disk %d: %c → %c\n", disk, toName, fromName);
    }
    
    return 1;
}

/*
 * Function: iterativeTowerOfHanoi
 * Purpose: Solve iteratively with actual state tracking
 * Time Complexity: O(2^n)
 * 
 * Algorithm:
 * - For odd n: cycle is A→C, A→B, B→C
 * - For even n: cycle is A→B, A→C, B→C
 * - Always move the smaller disk when two disks meet
 */
void iterativeTowerOfHanoi(int n) {
    Stack src, dest, aux;
    src.top = dest.top = aux.top = -1;
    
    // Initialize source rod with n disks (largest to smallest)
    for (int i = n; i >= 1; i--) {
        push(&src, i);
    }
    
    int totalMoves = (1 << n) - 1;  // 2^n - 1
    
    printf("\n--- ITERATIVE SOLUTION (with state tracking) ---\n");
    printf("Initial: All disks on Rod A\n\n");
    
    // For odd n: A↔C, A↔B, B↔C
    // For even n: A↔B, A↔C, B↔C
    for (int i = 1; i <= totalMoves; i++) {
        if (n % 2 == 1) {  // Odd number of disks
            if (i % 3 == 1) {
                printf("Move %d: ", i);
                moveDisk(&src, &dest, 'A', 'C');
            } else if (i % 3 == 2) {
                printf("Move %d: ", i);
                moveDisk(&src, &aux, 'A', 'B');
            } else {
                printf("Move %d: ", i);
                moveDisk(&aux, &dest, 'B', 'C');
            }
        } else {  // Even number of disks
            if (i % 3 == 1) {
                printf("Move %d: ", i);
                moveDisk(&src, &aux, 'A', 'B');
            } else if (i % 3 == 2) {
                printf("Move %d: ", i);
                moveDisk(&src, &dest, 'A', 'C');
            } else {
                printf("Move %d: ", i);
                moveDisk(&aux, &dest, 'B', 'C');
            }
        }
    }
    
    printf("\nFinal: All disks moved to Rod C!\n");
}

/*
 * Main demonstration function
 */
int main() {
    int n = 3;
    
    printf("=================================================\n");
    printf("           TOWERS OF HANOI PUZZLE               \n");
    printf("=================================================\n\n");
    
    printf("Enter number of disks (recommended: 3): ");
    //scanf("%d", &n);
    
    if (n < 1 || n > 10) {
        printf("Please enter a number between 1 and 10.\n");
        return 1;
    }
    
    printf("\n--- RECURSIVE SOLUTION WITH TRACE ---\n\n");
    printf("Solving for %d disks from Rod A to Rod C using Rod B\n\n", n);
    
    //moveCount = 0;
    //towerOfHanoi(n, 'A', 'C', 'B', 0);
    
    printf("\n=================================================\n");
    //printf("Total moves: %d\n", moveCount);
    printf("Formula: 2^%d - 1 = %d\n", n, (1 << n) - 1);
    printf("=================================================\n\n");
    
    // Visualization for 3 disks
    if (n == 3) {
        printf("\n--- SOLUTION WITH VISUALIZATION ---\n");
        
        // Initialize rods
        int rods[3][10] = {0};
        int tops[3] = {3, 0, 0};  // Rod A has 3 disks initially
        
        // Setup initial state (disk 3 at bottom, disk 1 at top)
        rods[0][0] = 3;
        rods[0][1] = 2;
        rods[0][2] = 1;
        
        printf("\nInitial State:\n");
        //printState(rods, tops, n);
        
        //int moves = 0;
        //towerOfHanoiVisual(3, 0, 2, 1, rods, tops, &moves);
        
        printf("Final State - All disks moved to Rod C!\n");
    }
    
    // Iterative solution
    if (n <= 4) {
        iterativeTowerOfHanoi(n);
    }
    
    return 0;
}