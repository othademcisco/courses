# Lab 4: Towers of Hanoi (3 Rods, 3 Disks)

## 📚 Learning Objectives

- Master recursive problem-solving
- Understand divide-and-conquer strategy
- Learn to trace recursive calls
- Visualize recursive algorithms

## 🎯 Real-Life Application

**Student Life Example**: Moving books from one shelf to another through a temporary shelf, following the rule: never place a larger book on a smaller one. Similar to organizing study materials by priority!

**Employee Life Example**: Project task management where you can only work on smaller tasks before larger dependent tasks, using intermediate storage (like a to-do list) to manage workflow.

## 🧠 Memory Tip (Mnemonic)

**"SDD - Smaller, Destination, Disk"**
- **S**olve for n-1 disks (Smaller problem)
- **D**estination becomes temporary for recursion
- **D**isk n moves to final destination

**The Golden Rule:** "Never place a larger disk on a smaller disk!"

---

## 📊 Algorithm Flow

```mermaid
flowchart TD
    A[Start: Move n disks from A to C using B] --> B{n == 1?}
    B -->|Yes| C[Move disk from A to C directly]
    B -->|No| D[Move n-1 disks from A to B using C]
    D --> E[Move disk n from A to C]
    E --> F[Move n-1 disks from B to C using A]
    F --> G[End]
    C --> G
```

```mermaid
graph TD
    A["hanoi(3, A, C, B)"] --> B["hanoi(2, A, B, C)"]
    A --> C["Move disk 3: A → C"]
    A --> D["hanoi(2, B, C, A)"]
    
    B --> E["hanoi(1, A, C, B)"]
    B --> F["Move disk 2: A → B"]
    B --> G["hanoi(1, C, B, A)"]
    
    D --> H["hanoi(1, B, A, C)"]
    D --> I["Move disk 2: B → C"]
    D --> J["hanoi(1, A, C, B)"]
    
    E --> K["Move disk 1: A → C"]
    G --> L["Move disk 1: C → B"]
    H --> M["Move disk 1: B → A"]
    J --> N["Move disk 1: A → C"]
```

---

## 💻 Implementation

### Recursive Solution

```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Global counter for number of moves
int moveCount = 0;

/*
 * Function: towerOfHanoi
 * Purpose: Solve Towers of Hanoi puzzle recursively
 * 
 * Parameters:
 *   n      - Number of disks to move
 *   source - Source rod (A, B, or C)
 *   dest   - Destination rod
 *   aux    - Auxiliary/temporary rod
 * 
 * Time Complexity: O(2^n)
 * Space Complexity: O(n) - recursion stack depth
 * 
 * Algorithm:
 * Base Case: If n == 1, move disk directly from source to dest
 * Recursive Case:
 *   1. Move n-1 disks from source to aux (using dest as temp)
 *   2. Move disk n from source to dest
 *   3. Move n-1 disks from aux to dest (using source as temp)
 */
void towerOfHanoi(int n, char source, char dest, char aux, int level) {
    // Base case: only one disk
    if (n == 1) {
        moveCount++;
        printf("%*sMove %d: Disk 1 from %c to %c\n", 
               level * 2, "", moveCount, source, dest);
        return;
    }
    
    // Step 1: Move n-1 disks from source to auxiliary
    // (using destination as temporary)
    printf("%*s[Recursion Level %d] Moving %d disk(s) from %c to %c using %c\n",
           level * 2, "", level, n-1, source, aux, dest);
    towerOfHanoi(n - 1, source, aux, dest, level + 1);
    
    // Step 2: Move the nth (largest) disk from source to destination
    moveCount++;
    printf("%*sMove %d: Disk %d from %c to %c ★\n", 
           level * 2, "", moveCount, n, source, dest);
    
    // Step 3: Move n-1 disks from auxiliary to destination
    // (using source as temporary)
    printf("%*s[Recursion Level %d] Moving %d disk(s) from %c to %c using %c\n",
           level * 2, "", level, n-1, aux, dest, source);
    towerOfHanoi(n - 1, aux, dest, source, level + 1);
}

/*
 * Function: printState
 * Purpose: Visualize the current state of rods
 * (Simplified representation)
 */
void printState(int rods[3][10], int tops[3], int n) {
    printf("\n");
    printf("     A          B          C\n");
    printf("   -----      -----      -----\n");
    
    for (int i = n - 1; i >= 0; i--) {
        for (int rod = 0; rod < 3; rod++) {
            if (i < tops[rod]) {
                int disk = rods[rod][i];
                printf("   [%d]   ", disk);
            } else {
                printf("    |    ");
            }
        }
        printf("\n");
    }
    printf("  =====      =====      =====\n\n");
}

/*
 * Function: towerOfHanoiWithVisualization
 * Purpose: Solve with state visualization
 */
void towerOfHanoiVisual(int n, int source, int dest, int aux, 
                        int rods[3][10], int tops[3], int *moves) {
    if (n == 1) {
        // Move top disk from source to dest
        int disk = rods[source][--tops[source]];
        rods[dest][tops[dest]++] = disk;
        
        (*moves)++;
        printf("Move %d: Disk %d from %c to %c\n", 
               *moves, disk, 'A' + source, 'A' + dest);
        printState(rods, tops, 3);
        return;
    }
    
    // Move n-1 disks from source to aux
    towerOfHanoiVisual(n - 1, source, aux, dest, rods, tops, moves);
    
    // Move nth disk from source to dest
    int disk = rods[source][--tops[source]];
    rods[dest][tops[dest]++] = disk;
    
    (*moves)++;
    printf("Move %d: Disk %d from %c to %c ★★★\n", 
           *moves, disk, 'A' + source, 'A' + dest);
    printState(rods, tops, 3);
    
    // Move n-1 disks from aux to dest
    towerOfHanoiVisual(n - 1, aux, dest, source, rods, tops, moves);
}

/*
 * Function: iterativeTowerOfHanoi
 * Purpose: Solve iteratively using stack simulation
 * Time Complexity: O(2^n)
 */
void iterativeTowerOfHanoi(int n) {
    // For iterative solution, we use the pattern:
    // Total moves = 2^n - 1
    int totalMoves = (1 << n) - 1;  // 2^n - 1
    char src = 'A', dest = 'C', aux = 'B';
    
    // If n is even, swap destination and auxiliary
    if (n % 2 == 0) {
        char temp = dest;
        dest = aux;
        aux = temp;
    }
    
    printf("\n--- ITERATIVE SOLUTION ---\n");
    for (int i = 1; i <= totalMoves; i++) {
        // Legal moves follow a pattern:
        // Move 1: smallest disk (between source and destination)
        // Move 2: other disk (between source and auxiliary)
        // Move 3: smallest disk (between auxiliary and destination)
        // Cycle repeats...
        
        if (i % 3 == 1) {
            printf("Move %d: Between %c and %c (source ↔ destination)\n", i, src, dest);
        } else if (i % 3 == 2) {
            printf("Move %d: Between %c and %c (source ↔ auxiliary)\n", i, src, aux);
        } else {
            printf("Move %d: Between %c and %c (auxiliary ↔ destination)\n", i, aux, dest);
        }
    }
}

/*
 * Main demonstration function
 */
int main() {
    int n;
    
    printf("=================================================\n");
    printf("           TOWERS OF HANOI PUZZLE               \n");
    printf("=================================================\n\n");
    
    printf("Enter number of disks (recommended: 3): ");
    scanf("%d", &n);
    
    if (n < 1 || n > 10) {
        printf("Please enter a number between 1 and 10.\n");
        return 1;
    }
    
    printf("\n--- RECURSIVE SOLUTION WITH TRACE ---\n\n");
    printf("Solving for %d disks from Rod A to Rod C using Rod B\n\n", n);
    
    moveCount = 0;
    towerOfHanoi(n, 'A', 'C', 'B', 0);
    
    printf("\n=================================================\n");
    printf("Total moves: %d\n", moveCount);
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
        printState(rods, tops, n);
        
        int moves = 0;
        towerOfHanoiVisual(3, 0, 2, 1, rods, tops, &moves);
        
        printf("Final State - All disks moved to Rod C!\n");
    }
    
    // Iterative solution
    if (n <= 4) {
        iterativeTowerOfHanoi(n);
    }
    
    return 0;
}
```

---

## 🔍 Step-by-Step Tracing

### Manual Trace for 3 Disks (A → C using B)

```
Initial State:
  A       B       C
 [1]      |       |
 [2]      |       |
 [3]      |       |
=====   =====   =====

Call: hanoi(3, A, C, B)
├─ Call: hanoi(2, A, B, C)
│  ├─ Call: hanoi(1, A, C, B)
│  │  └─ Move 1: Disk 1 from A to C
│  ├─ Move 2: Disk 2 from A to B
│  └─ Call: hanoi(1, C, B, A)
│     └─ Move 3: Disk 1 from C to B
├─ Move 4: Disk 3 from A to C  ★★★
└─ Call: hanoi(2, B, C, A)
   ├─ Call: hanoi(1, B, A, C)
   │  └─ Move 5: Disk 1 from B to A
   ├─ Move 6: Disk 2 from B to C
   └─ Call: hanoi(1, A, C, B)
      └─ Move 7: Disk 1 from A to C

Total Moves: 7 = 2³ - 1
```

### Detailed State Transitions

| Move | Action      | Rod A | Rod B | Rod C | Description          |
|------|-------------|-------|-------|-------|----------------------|
| 0    | Initial     | 1,2,3 | -     | -     | Starting position    |
| 1    | Disk 1: A→C | 2,3   | -     | 1     | Move smallest        |
| 2    | Disk 2: A→B | 3     | 2     | 1     | Move medium          |
| 3    | Disk 1: C→B | 3     | 1,2   | -     | Reposition smallest  |
| 4    | Disk 3: A→C | -     | 1,2   | 3     | Move largest ★       |
| 5    | Disk 1: B→A | 1     | 2     | 3     | Move smallest        |
| 6    | Disk 2: B→C | 1     | -     | 2,3   | Move medium          |
| 7    | Disk 1: A→C | -     | -     | 1,2,3 | Complete! ✓          |

---

## ⏱️ Time Complexity Analysis

### Recurrence Relation

```
T(n) = 2T(n-1) + 1

Where:
- T(n-1): Time to move n-1 disks (done twice)
- 1: Time to move one disk directly
```

### Solution Using Master Theorem

```
T(1) = 1
T(2) = 2T(1) + 1 = 2(1) + 1 = 3
T(3) = 2T(2) + 1 = 2(3) + 1 = 7
T(4) = 2T(3) + 1 = 2(7) + 1 = 15

Pattern: T(n) = 2^n - 1
```

### Complexity Summary

| Metric                  | Value      | Explanation                      |
|-------------------------|------------|----------------------------------|
| Time Complexity         | O(2^n)     | Exponential - doubles each disk  |
| Space Complexity        | O(n)       | Recursion stack depth            |
| Number of Moves         | 2^n - 1    | Exact formula                    |
| Best Case               | O(2^n)     | No shortcuts possible            |
| Worst Case              | O(2^n)     | Same as average                  |

### Growth Rate Example

| Disks (n) | Moves (2^n - 1) | Time at 1 move/sec |
|-----------|-----------------|---------------------|
| 3         | 7               | 7 seconds           |
| 4         | 15              | 15 seconds          |
| 5         | 31              | 31 seconds          |
| 10        | 1,023           | ~17 minutes         |
| 20        | 1,048,575       | ~12 days            |
| 30        | 1,073,741,823   | ~34 years           |
| 64        | 2^64 - 1        | ~585 billion years! |

**Legend:** 64 golden disks moving at 1 per second would outlive the universe!

---

## 🎓 Practice Problems

### Level 1: Basic Understanding

1. Solve for 2 disks manually
2. Count moves for 4 disks
3. Draw recursion tree for 3 disks
4. Verify base case works

### Level 2: Variations

5. Solve with 4 rods instead of 3 (Frame-Stewart algorithm)
6. Find minimum moves to get to any intermediate state
7. Print only moves involving disk n
8. Implement with doubly linked list to track rod states

### Level 3: Advanced

9. Implement iterative version without recursion
10. Add constraint: can't move directly between A and C
11. Bi-directional: Return disks from C to A
12. Find the kth move without solving entire puzzle

### Level 4: Challenge

13. Generalize to k rods (optimal algorithm)
14. Cyclic Hanoi: arrange rods in circle
15. Weighted disks: minimize total weight moved
16. Multi-Hanoi: multiple independent puzzles

---

## ✅ Knowledge Check Points

1. **Q**: Why is this a classic recursive problem?
   **A**: Problem naturally divides into identical smaller subproblems with clear base case.

2. **Q**: Can we solve this iteratively?
   **A**: Yes, but recursive solution is more intuitive and elegant.

3. **Q**: Why exactly 2^n - 1 moves?
   **A**: Follows from recurrence: T(n) = 2T(n-1) + 1, solving gives 2^n - 1.

4. **Q**: What makes this algorithm optimal?
   **A**: No algorithm exists with fewer moves - this is provably optimal.

5. **Q**: Why is space complexity O(n)?
   **A**: Maximum recursion depth equals number of disks.

---

## 🔧 Common Errors and Solutions

### Error 1: Confusing Source and Destination

```c
// ❌ Wrong: Parameters in wrong order
towerOfHanoi(n-1, source, dest, aux);  // Moves to wrong rod

// ✅ Correct: Auxiliary becomes destination in first call
towerOfHanoi(n-1, source, aux, dest);
```

### Error 2: Missing Base Case

```c
// ❌ Wrong: Infinite recursion
void hanoi(int n, char s, char d, char a) {
    hanoi(n-1, s, a, d);
    // ...
}

// ✅ Correct: Check base case first
void hanoi(int n, char s, char d, char a) {
    if (n == 1) {
        printf("Move from %c to %c\n", s, d);
        return;
    }
    // ...
}
```

### Error 3: Wrong Move Count

```c
// ❌ Wrong: Counting recursive calls instead of moves
// This counts 2^n - 1 + extra recursive calls

// ✅ Correct: Only increment on actual disk moves
if (n == 1) {
    moveCount++;
    // ...
}
```

---

## 📖 Test Cases

```c
/* Test Case 1: Single disk */
Input: n = 1
Output: Move 1: Disk 1 from A to C
Total: 1 move

/* Test Case 2: Two disks */
Input: n = 2
Output:
  Move 1: Disk 1 from A to B
  Move 2: Disk 2 from A to C
  Move 3: Disk 1 from B to C
Total: 3 moves

/* Test Case 3: Three disks */
Input: n = 3
Output: (7 moves as shown in trace table)
Total: 7 moves

/* Test Case 4: Verify formula */
Input: n = 5
Expected: 2^5 - 1 = 31 moves
```

---

## 🎯 Visualization Tips

### ASCII Art States

```
Initial (n=3):
    |        |        |
   [1]       |        |
   [2]       |        |
  [[3]]      |        |
  =====    =====    =====
    A        B        C

After Move 4 (largest disk moved):
    |        |        |
    |       [1]       |
    |       [2]       |
    |        |      [[3]]
  =====    =====    =====
    A        B        C
```

### Recursion Tree

```
Level 0: hanoi(3, A, C, B)
         /       |       \
Level 1: h(2,A,B,C) Move(3,A,C) h(2,B,C,A)
         / | \                   / | \
Level 2: h(1) M h(1)          h(1) M h(1)
```

---

## 📚 References

1. **Classic Algorithm**: "Introduction to Algorithms" by CLRS
2. **Recursion**: "Structure and Interpretation of Computer Programs"
3. **Mathematical Induction**: "Concrete Mathematics" by Knuth
4. **Online**: Animation at https://www.mathsisfun.com/games/towerofhanoi.html

---

## 💡 Historical Context

**Legend of the Tower of Brahma:**
- 64 golden disks in a temple
- Monks move one disk per second
- When complete, world will end
- Time required: 2^64 - 1 seconds ≈ 585 billion years!

**Real Applications:**
- Backup rotation schemes
- Disk scheduling algorithms
- Compiler optimization
- Puzzle solving AI

---

## 🏆 Interview Questions

1. Explain why Towers of Hanoi has O(2^n) complexity
2. Can you solve it with less than 2^n - 1 moves? Prove why not.
3. Implement iterative version
4. Modify for 4 rods - what's the optimal strategy?
5. Find the state after exactly k moves

---

## 📝 Lab Exercise Checklist

- [ ] Understand recursive definition
- [ ] Trace manually for n=3
- [ ] Implement recursive solution
- [ ] Add move counter
- [ ] Verify 2^n - 1 formula
- [ ] Add visualization
- [ ] Test with different disk counts
- [ ] Draw recursion tree
- [ ] Implement iterative version
- [ ] Analyze time/space complexity

---

**Happy Coding! 🚀**

*"In recursion, as in Hanoi, the solution lies in solving smaller versions of the same problem!"*
