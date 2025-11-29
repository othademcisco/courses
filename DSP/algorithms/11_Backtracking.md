# Backtracking - Exhaustive Search Paradigm

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Backtracking Strategy](#backtracking-strategy)
3. [Classic Problems](#classic-problems)
4. [Optimization Techniques](#optimization-techniques)
5. [Practice Problems](#practice-problems)

---

## Introduction

**Backtracking** is an algorithmic technique that explores all possible solutions by incrementally building candidates and abandoning ("backtracking") them if they fail to satisfy constraints.

### Key Idea

- Try a solution
- If it works, continue
- If it doesn't work, undo (backtrack) and try another

---

## Backtracking Strategy

```text
Start → Try Option 1 → Success? → Solution!
         ↓
       Fail → Backtrack
         ↓
       Try Option 2 → Success? → Solution!
         ↓
       Fail → Backtrack
         ↓
       Try Option 3 → ...
```

---

## Classic Problems

### 1. N-Queens Problem

```c
#include <stdio.h>
#include <stdbool.h>

#define N 8

void printSolution(int board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%c ", board[i][j] ? 'Q' : '.');
        printf("\n");
    }
    printf("\n");
}

bool isSafe(int board[N][N], int row, int col) {
    // Check row on left side
    for (int i = 0; i < col; i++)
        if (board[row][i])
            return false;
    
    // Check upper diagonal
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return false;
    
    // Check lower diagonal
    for (int i = row, j = col; i < N && j >= 0; i++, j--)
        if (board[i][j])
            return false;
    
    return true;
}

/**
 * N-Queens using Backtracking
 * Time: O(N!)
 */
bool solveNQueensUtil(int board[N][N], int col) {
    // Base case: all queens placed
    if (col >= N) {
        printSolution(board);
        return true;
    }
    
    bool res = false;
    for (int i = 0; i < N; i++) {
        if (isSafe(board, i, col)) {
            // Place queen
            board[i][col] = 1;
            
            // Recur for next column
            res = solveNQueensUtil(board, col + 1) || res;
            
            // Backtrack
            board[i][col] = 0;
        }
    }
    
    return res;
}

void solveNQueens() {
    int board[N][N] = {0};
    
    if (!solveNQueensUtil(board, 0)) {
        printf("Solution does not exist\n");
    }
}

int main() {
    solveNQueens();
    return 0;
}
```

### 2. Sudoku Solver

```c
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

void printGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            printf("%d ", grid[i][j]);
        printf("\n");
    }
}

bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    // Check row
    for (int x = 0; x < SIZE; x++)
        if (grid[row][x] == num)
            return false;
    
    // Check column
    for (int x = 0; x < SIZE; x++)
        if (grid[x][col] == num)
            return false;
    
    // Check 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num)
                return false;
    
    return true;
}

/**
 * Sudoku Solver using Backtracking
 * Time: O(9^(n*n)) worst case
 */
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;
    bool isEmpty = false;
    
    // Find empty cell
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                isEmpty = true;
                break;
            }
        }
        if (isEmpty) break;
    }
    
    // No empty cell, puzzle solved
    if (!isEmpty) return true;
    
    // Try digits 1-9
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            // Place number
            grid[row][col] = num;
            
            // Recursively solve
            if (solveSudoku(grid))
                return true;
            
            // Backtrack
            grid[row][col] = 0;
        }
    }
    
    return false;
}

int main() {
    int grid[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    
    if (solveSudoku(grid)) {
        printf("Sudoku solution:\n");
        printGrid(grid);
    } else {
        printf("No solution exists\n");
    }
    
    return 0;
}
```

### 3. Rat in a Maze

```c
#include <stdio.h>
#include <stdbool.h>

#define N 4

void printSolution(int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%d ", sol[i][j]);
        printf("\n");
    }
}

bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

/**
 * Rat in Maze - Backtracking
 * Find path from (0,0) to (N-1,N-1)
 * Time: O(2^(n²))
 */
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // Reached destination
    if (x == N - 1 && y == N - 1 && maze[x][y] == 1) {
        sol[x][y] = 1;
        return true;
    }
    
    // Check if valid move
    if (isSafe(maze, x, y)) {
        // Already visited
        if (sol[x][y] == 1)
            return false;
        
        // Mark as part of solution
        sol[x][y] = 1;
        
        // Move right
        if (solveMazeUtil(maze, x + 1, y, sol))
            return true;
        
        // Move down
        if (solveMazeUtil(maze, x, y + 1, sol))
            return true;
        
        // Backtrack
        sol[x][y] = 0;
        return false;
    }
    
    return false;
}

bool solveMaze(int maze[N][N]) {
    int sol[N][N] = {0};
    
    if (!solveMazeUtil(maze, 0, 0, sol)) {
        printf("Solution doesn't exist\n");
        return false;
    }
    
    printSolution(sol);
    return true;
}

int main() {
    int maze[N][N] = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {0, 1, 0, 0},
        {1, 1, 1, 1}
    };
    
    solveMaze(maze);
    
    return 0;
}
```

### 4. Subset Sum

```c
#include <stdio.h>
#include <stdbool.h>

/**
 * Subset Sum - Backtracking
 * Find if subset with given sum exists
 * Time: O(2^n)
 */
bool isSubsetSum(int set[], int n, int sum) {
    // Base cases
    if (sum == 0)
        return true;
    if (n == 0)
        return false;
    
    // If last element > sum, ignore it
    if (set[n - 1] > sum)
        return isSubsetSum(set, n - 1, sum);
    
    // Check by including or excluding last element
    return isSubsetSum(set, n - 1, sum) ||
           isSubsetSum(set, n - 1, sum - set[n - 1]);
}

int main() {
    int set[] = {3, 34, 4, 12, 5, 2};
    int sum = 9;
    int n = sizeof(set) / sizeof(set[0]);
    
    if (isSubsetSum(set, n, sum))
        printf("Found subset with given sum\n");
    else
        printf("No subset with given sum\n");
    
    return 0;
}
```

### 5. Generate All Permutations

```c
#include <stdio.h>

void swap(char *x, char *y) {
    char temp = *x;
    *x = *y;
    *y = temp;
}

/**
 * Generate all permutations - Backtracking
 * Time: O(n!)
 */
void permute(char *str, int l, int r) {
    if (l == r) {
        printf("%s\n", str);
    } else {
        for (int i = l; i <= r; i++) {
            swap(&str[l], &str[i]);
            permute(str, l + 1, r);
            swap(&str[l], &str[i]);  // Backtrack
        }
    }
}

int main() {
    char str[] = "ABC";
    int n = sizeof(str) / sizeof(str[0]) - 1;
    
    printf("All permutations:\n");
    permute(str, 0, n - 1);
    
    return 0;
}
```

---

## Optimization Techniques

### 1. Pruning

Cut branches that can't lead to solution

### 2. Constraint Propagation

Deduce consequences of each choice

### 3. Intelligent Ordering

Try most promising options first

---

## Practice Problems

1. **Generate all subsets (power set)**
2. **Word search in grid**
3. **Combination sum**
4. **Palindrome partitioning**
5. **Knight's tour**
6. **Hamiltonian path**
7. **Graph coloring**
8. **Cryptarithmetic puzzles**

---

**Previous**: [← Greedy](10_Greedy_Algorithms.md)

*📌 Backtracking explores all possibilities—use pruning to optimize!*
