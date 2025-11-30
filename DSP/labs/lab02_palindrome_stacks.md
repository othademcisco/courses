# Lab 2: Palindrome Checker Using Stacks

## 📚 Learning Objectives

- Master stack data structure implementation
- Understand LIFO (Last In First Out) principle
- Learn string manipulation and comparison
- Explore multiple variations of palindrome checking

## 🎯 Real-Life Application

**Student Life Example**: When your student ID is palindromic like "20177102", it's easier to remember! Palindrome checking is used in data validation systems to identify special patterns.

**Employee Life Example**: Employee codes in some companies use palindromic patterns for easy verification and error detection in attendance systems (e.g., EMP-12321-PME).

## 🧠 Memory Tip (Mnemonic)

**"PUSH Half, POP Compare"** - The palindrome strategy:
- **P**USH first half of string onto stack
- **U**se middle character as pivot (for odd length)
- **S**tart from second half
- **H**alf by half comparison
- **P**OP from stack and
- **O**bserve if characters match
- **P**erfect palindrome if all match
- **C**ompare each character

---

## 📊 Algorithm Flow

```mermaid
flowchart TD
    A[Start] --> B[Input String]
    B --> C[Remove Spaces & Convert to Lowercase]
    C --> D[Calculate Length n]
    D --> E[Initialize Stack]
    E --> F[Push First n/2 Characters]
    F --> G{Length is Odd?}
    G -->|Yes| H[Skip Middle Character]
    G -->|No| I[Start from n/2]
    H --> J[Start from n/2 + 1]
    J --> K{More Characters?}
    I --> K
    K -->|Yes| L[Pop from Stack]
    L --> M{Popped == Current?}
    M -->|Yes| N[Move to Next Character]
    M -->|No| O[Not a Palindrome]
    N --> K
    K -->|No| P[Is Palindrome]
    O --> Q[Print Result]
    P --> Q
    Q --> R[End]
```

---

## 💻 Implementation

### Method 1: Using Single Stack (Standard Approach)

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX 100

/*
 * Stack Structure
 * - data: array to store characters
 * - top: index of top element (-1 means empty)
 */
typedef struct {
    char data[MAX];
    int top;
} Stack;

/*
 * Function: initStack
 * Purpose: Initialize an empty stack
 * Time Complexity: O(1)
 */
void initStack(Stack *s) {
    s->top = -1;
}

/*
 * Function: isEmpty
 * Purpose: Check if stack is empty
 * Time Complexity: O(1)
 */
bool isEmpty(Stack *s) {
    return s->top == -1;
}

/*
 * Function: isFull
 * Purpose: Check if stack is full
 * Time Complexity: O(1)
 */
bool isFull(Stack *s) {
    return s->top == MAX - 1;
}

/*
 * Function: push
 * Purpose: Add an element to top of stack
 * Time Complexity: O(1)
 */
bool push(Stack *s, char ch) {
    if (isFull(s)) {
        printf("Stack Overflow!\n");
        return false;
    }
    s->data[++(s->top)] = ch;
    return true;
}

/*
 * Function: pop
 * Purpose: Remove and return top element from stack
 * Time Complexity: O(1)
 */
char pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow!\n");
        return '\0';
    }
    return s->data[(s->top)--];
}

/*
 * Function: peek
 * Purpose: Return top element without removing it
 * Time Complexity: O(1)
 */
char peek(Stack *s) {
    if (isEmpty(s)) {
        return '\0';
    }
    return s->data[s->top];
}

/*
 * Function: preprocessString
 * Purpose: Remove spaces and convert to lowercase
 * Time Complexity: O(n) where n is string length
 */
void preprocessString(char *str, char *result) {
    int j = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isspace(str[i])) {
            result[j++] = tolower(str[i]);
        }
    }
    result[j] = '\0';
}

/*
 * Function: isPalindromeStack
 * Purpose: Check if string is palindrome using single stack
 * Time Complexity: O(n)
 * Space Complexity: O(n/2) for stack
 * 
 * Algorithm:
 * 1. Push first half of string onto stack
 * 2. If odd length, skip middle character
 * 3. Compare second half with popped characters
 */
bool isPalindromeStack(char *str) {
    Stack s;
    initStack(&s);
    
    int len = strlen(str);
    int mid = len / 2;
    
    // Push first half onto stack
    printf("\n[TRACE] Pushing first half onto stack:\n");
    for (int i = 0; i < mid; i++) {
        push(&s, str[i]);
        printf("  Push '%c' -> Stack: ", str[i]);
        for (int j = 0; j <= s.top; j++) {
            printf("%c ", s.data[j]);
        }
        printf("\n");
    }
    
    // Skip middle character if odd length
    int start = (len % 2 == 0) ? mid : mid + 1;
    
    printf("\n[TRACE] Comparing second half:\n");
    // Compare second half with stack
    for (int i = start; i < len; i++) {
        char popped = pop(&s);
        printf("  Compare '%c' with popped '%c' -> %s\n", 
               str[i], popped, (str[i] == popped) ? "Match" : "No Match");
        
        if (str[i] != popped) {
            return false;
        }
    }
    
    return true;
}

/*
 * Main function demonstrating palindrome checking
 */
int main() {
    char input[MAX], processed[MAX];
    
    printf("=================================================\n");
    printf("        PALINDROME CHECKER USING STACK          \n");
    printf("=================================================\n\n");
    
    printf("Enter a string: ");
    fgets(input, MAX, stdin);
    input[strcspn(input, "\n")] = '\0';  // Remove trailing newline
    
    // Preprocess: remove spaces and convert to lowercase
    preprocessString(input, processed);
    
    printf("\nOriginal String: %s\n", input);
    printf("Processed String: %s\n", processed);
    printf("Length: %lu\n", strlen(processed));
    
    // Check palindrome
    bool result = isPalindromeStack(processed);
    
    printf("\n=================================================\n");
    if (result) {
        printf("✓ YES! '%s' is a PALINDROME\n", input);
    } else {
        printf("✗ NO! '%s' is NOT a palindrome\n", input);
    }
    printf("=================================================\n");
    
    return 0;
}
```

---

### Method 2: Using Three Stacks (Advanced Variation)

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX 100

typedef struct {
    char data[MAX];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

bool isEmpty(Stack *s) {
    return s->top == -1;
}

bool push(Stack *s, char ch) {
    if (s->top == MAX - 1) return false;
    s->data[++(s->top)] = ch;
    return true;
}

char pop(Stack *s) {
    if (isEmpty(s)) return '\0';
    return s->data[(s->top)--];
}

/*
 * Function: isPalindromeThreeStacks
 * Purpose: Check palindrome using three stacks
 * 
 * Strategy:
 * Stack1: Store original string (left to right)
 * Stack2: Store reversed string (right to left)
 * Stack3: Use for comparison
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(3n) = O(n)
 */
bool isPalindromeThreeStacks(char *str) {
    Stack s1, s2, s3;
    initStack(&s1);
    initStack(&s2);
    initStack(&s3);
    
    int len = strlen(str);
    
    // Stack 1: Push all characters (forward)
    printf("\n[TRACE] Stack 1 - Forward push:\n");
    for (int i = 0; i < len; i++) {
        push(&s1, str[i]);
        printf("  Push '%c'\n", str[i]);
    }
    
    // Stack 2: Push all characters (backward)
    printf("\n[TRACE] Stack 2 - Backward push:\n");
    for (int i = len - 1; i >= 0; i--) {
        push(&s2, str[i]);
        printf("  Push '%c'\n", str[i]);
    }
    
    // Stack 3: Compare by popping from both
    printf("\n[TRACE] Stack 3 - Comparison:\n");
    for (int i = 0; i < len; i++) {
        char c1 = pop(&s1);
        char c2 = pop(&s2);
        push(&s3, (c1 == c2) ? 'T' : 'F');  // T for True, F for False
        printf("  Pop s1='%c', s2='%c' -> %s\n", 
               c1, c2, (c1 == c2) ? "Match (T)" : "No Match (F)");
    }
    
    // Check if all comparisons were true
    bool result = true;
    while (!isEmpty(&s3)) {
        if (pop(&s3) == 'F') {
            result = false;
            break;
        }
    }
    
    return result;
}

void preprocessString(char *str, char *result) {
    int j = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isspace(str[i])) {
            result[j++] = tolower(str[i]);
        }
    }
    result[j] = '\0';
}

int main() {
    char input[MAX], processed[MAX];
    
    printf("=================================================\n");
    printf("   PALINDROME CHECKER USING THREE STACKS        \n");
    printf("=================================================\n\n");
    
    printf("Enter a string: ");
    fgets(input, MAX, stdin);
    input[strcspn(input, "\n")] = '\0';
    
    preprocessString(input, processed);
    
    printf("\nOriginal: %s\n", input);
    printf("Processed: %s\n", processed);
    
    bool result = isPalindromeThreeStacks(processed);
    
    printf("\n=================================================\n");
    printf("Result: %s\n", result ? "PALINDROME ✓" : "NOT PALINDROME ✗");
    printf("=================================================\n");
    
    return 0;
}
```

---

### Method 3: Using Two Stacks (Optimal Variation)

```c
/*
 * Function: isPalindromeTwoStacks
 * Purpose: Check palindrome using two stacks optimally
 * 
 * Strategy:
 * Stack1: Store first half (forward)
 * Stack2: Store second half (in reverse order)
 * Compare by popping from both simultaneously
 * Both pop in reverse → if they match, it's a palindrome
 * 
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * 
 * Example: "ABBA"
 * Stack1: [A, B] (push indices 0,1)
 * Stack2: [A, B] (push indices 3,2 - reversed)
 * Pop both: B==B ✓, A==A ✓ → Palindrome
 */
bool isPalindromeTwoStacks(char *str) {
    Stack s1, s2;
    initStack(&s1);
    initStack(&s2);
    
    int len = strlen(str);
    int mid = len / 2;
    
    // Push first half to stack1 (forward order)
    printf("\n[TRACE] Stack1 - First half:\n");
    for (int i = 0; i < mid; i++) {
        push(&s1, str[i]);
        printf("  Push '%c' at index %d\n", str[i], i);
    }
    
    // Calculate start index for second half (skip middle for odd length)
    int start = (len % 2 == 0) ? mid : mid + 1;
    
    // Push second half to stack2 (REVERSE order - from end to start)
    printf("\n[TRACE] Stack2 - Second half (reversed):\n");
    for (int i = len - 1; i >= start; i--) {
        push(&s2, str[i]);
        printf("  Push '%c' at index %d\n", str[i], i);
    }
    
    // Compare by popping from both
    printf("\n[TRACE] Comparing:\n");
    while (!isEmpty(&s1) && !isEmpty(&s2)) {
        char c1 = pop(&s1);
        char c2 = pop(&s2);
        printf("  Pop s1='%c', s2='%c' -> %s\n", 
               c1, c2, (c1 == c2) ? "Match ✓" : "No Match ✗");
        
        if (c1 != c2) {
            return false;
        }
    }
    
    return true;
}
```

---

## 🔍 Step-by-Step Tracing

### Example: Check if "MADAM" is a palindrome

**Using Single Stack Method:**

```
Input: "MADAM"
Length: 5 (odd)
Mid: 5/2 = 2

Step 1: Push first half (indices 0-1)
  Push 'M' -> Stack: [M]
  Push 'A' -> Stack: [M, A]

Step 2: Skip middle character (index 2)
  Middle character: 'D' (skipped)

Step 3: Compare second half (indices 3-4)
  Index 3: Compare 'A' with pop() = 'A' ✓
    Stack: [M]
  Index 4: Compare 'M' with pop() = 'M' ✓
    Stack: []

Step 4: All matched → PALINDROME ✓
```

### Trace Table for "RACECAR"

| Step | Action    | Index | Char | Stack State | Comparison | Result |
|------|-----------|-------|------|-------------|------------|--------|
| 1    | Push      | 0     | R    | [R]         | -          | -      |
| 2    | Push      | 1     | A    | [R,A]       | -          | -      |
| 3    | Push      | 2     | C    | [R,A,C]     | -          | -      |
| 4    | Skip Mid  | 3     | E    | [R,A,C]     | -          | -      |
| 5    | Compare   | 4     | C    | [R,A]       | C == C     | ✓      |
| 6    | Compare   | 5     | A    | [R]         | A == A     | ✓      |
| 7    | Compare   | 6     | R    | []          | R == R     | ✓      |
| 8    | Result    | -     | -    | []          | -          | PALIN  |

---

## ⏱️ Time Complexity Analysis

### Single Stack Method

**Time Complexity: O(n)**
- Preprocessing: O(n) to remove spaces and convert case
- Push first half: O(n/2)
- Compare second half: O(n/2)
- Total: O(n) + O(n/2) + O(n/2) = O(n)

**Space Complexity: O(n/2) = O(n)**
- Stack stores at most n/2 characters

### Three Stacks Method

**Time Complexity: O(n)**
- Push to Stack1: O(n)
- Push to Stack2: O(n)
- Comparison: O(n)
- Total: O(3n) = O(n)

**Space Complexity: O(3n) = O(n)**
- Three stacks each can hold up to n characters
- Less space-efficient than single stack method

### Comparison Table

| Method              | Time     | Space    | Pushes | Pops | Clarity |
|---------------------|----------|----------|--------|------|---------|
| Single Stack        | O(n)     | O(n/2)   | n/2    | n/2  | High    |
| Two Stacks          | O(n)     | O(n)     | n      | n    | Medium  |
| Three Stacks        | O(n)     | O(3n)    | 2n     | 2n   | Low     |
| Direct Comparison   | O(n)     | O(1)     | 0      | 0    | Highest |

**Best Choice:** Single Stack (optimal space, clear logic)

---

## 🎓 Practice Problems

### Level 1: Basic

1. Check if "NOON" is palindrome
2. Check if "HELLO" is palindrome
3. Check if single character "A" is palindrome
4. Check empty string

### Level 2: Intermediate

5. Ignore spaces: "A MAN A PLAN A CANAL PANAMA"
6. Ignore punctuation: "Madam, I'm Adam"
7. Case insensitive: "RaceCar"
8. Numeric palindrome: "12321"

### Level 3: Advanced

9. Find longest palindromic substring in "BANANA"
10. Count all palindromic substrings in a string
11. Check if string can be rearranged to form palindrome
12. Find minimum characters to add to make palindrome

### Level 4: Challenge

13. Implement using recursion instead of stack
14. Check palindrome in linked list using stacks
15. Find all palindromic permutations of a string
16. Implement palindrome checking for very large strings (file-based)

---

## ✅ Knowledge Check Points

1. **Q**: Why use stack for palindrome checking?
   **A**: Stack's LIFO property naturally reverses the first half, making comparison with second half straightforward.

2. **Q**: What's the advantage of single stack over direct comparison?
   **A**: Demonstrates stack operations; direct comparison is actually more efficient (O(1) space).

3. **Q**: How to handle odd-length strings?
   **A**: Skip the middle character (at index n/2) as it doesn't need comparison.

4. **Q**: Why preprocess the string?
   **A**: To handle spaces, punctuation, and case-insensitivity for practical palindrome detection.

5. **Q**: Can we use queue instead of stack?
   **A**: No, queue is FIFO (First In First Out), which doesn't reverse the order needed for comparison.

---

## 🔧 Common Errors and Solutions

### Error 1: Not Handling Odd Length

```c
// ❌ Wrong: Compares middle character twice
for (int i = mid; i < len; i++) {
    if (str[i] != pop(&s)) return false;
}

// ✅ Correct: Skip middle for odd length
int start = (len % 2 == 0) ? mid : mid + 1;
for (int i = start; i < len; i++) {
    if (str[i] != pop(&s)) return false;
}
```

### Error 2: Forgetting to Remove Newline

```c
// ❌ Wrong: Newline included in comparison
fgets(input, MAX, stdin);

// ✅ Correct: Remove trailing newline
fgets(input, MAX, stdin);
input[strcspn(input, "\n")] = '\0';
```

### Error 3: Stack Overflow/Underflow

```c
// ❌ Wrong: No bounds checking
char pop(Stack *s) {
    return s->data[(s->top)--];
}

// ✅ Correct: Check before operation
char pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow!\n");
        return '\0';
    }
    return s->data[(s->top)--];
}
```

---

## 📖 Test Cases

```c
/* Test Case 1: Simple palindrome */
Input: "MADAM"
Output: PALINDROME ✓

/* Test Case 2: Not a palindrome */
Input: "HELLO"
Output: NOT PALINDROME ✗

/* Test Case 3: Even-length palindrome */
Input: "ABBA"
Output: PALINDROME ✓

/* Test Case 4: With spaces */
Input: "A MAN A PLAN A CANAL PANAMA"
Processed: "amanaplanacanalpanama"
Output: PALINDROME ✓

/* Test Case 5: Single character */
Input: "A"
Output: PALINDROME ✓

/* Test Case 6: Empty string */
Input: ""
Output: PALINDROME ✓

/* Test Case 7: Case insensitive */
Input: "RaceCar"
Processed: "racecar"
Output: PALINDROME ✓

/* Test Case 8: Numbers */
Input: "12321"
Output: PALINDROME ✓

/* Test Case 9: Mixed characters */
Input: "A1B2C2B1A"
Output: PALINDROME ✓

/* Test Case 10: Long palindrome */
Input: "WASITACARORACATISAW"
Output: PALINDROME ✓
```

---

## 🎯 Variations to Implement

### Variation 1: Recursion Without Stack

```c
bool isPalindromeRecursive(char *str, int left, int right) {
    if (left >= right) return true;
    if (str[left] != str[right]) return false;
    return isPalindromeRecursive(str, left + 1, right - 1);
}
```

### Variation 2: Two-Pointer Direct Method

```c
bool isPalindromeTwoPointer(char *str) {
    int left = 0, right = strlen(str) - 1;
    while (left < right) {
        if (str[left++] != str[right--]) return false;
    }
    return true;
}
```

### Variation 3: Using Array as Stack

```c
// Manual stack implementation without typedef
char stack[MAX];
int top = -1;
// More control, same logic
```

---

## 📚 References for Further Exploration

1. **Stack Data Structure**
   - "Data Structures Using C" by Reema Thareja, Chapter 4
   - Stack applications and variations

2. **Palindrome Algorithms**
   - Manacher's Algorithm for longest palindrome (O(n))
   - Dynamic programming approaches

3. **Online Resources**
   - GeeksforGeeks: Stack implementation in C
   - Visualgo.net: Stack visualization

4. **Related Topics**
   - String matching algorithms
   - Reverse Polish Notation evaluation
   - Expression parsing using stacks

---

## 💡 Real-World Applications

1. **DNA Sequencing**: Identifying palindromic sequences in genetic code
2. **Compiler Design**: Syntax checking and balanced parentheses
3. **Text Editors**: Undo/Redo functionality using stacks
4. **Data Compression**: Pattern recognition for compression algorithms
5. **Cryptography**: Palindromic patterns in encryption keys

---

## 🏆 Interview Questions

1. What are the advantages and disadvantages of using stacks for palindrome checking?
2. How would you modify this to find the longest palindromic substring?
3. Can you implement this without extra space? (Hint: Two pointers)
4. How to check if a linked list is a palindrome using stacks?
5. What's the difference between palindrome and anagram checking?

---

## 📝 Lab Exercise Checklist

- [ ] Understand LIFO principle
- [ ] Implement basic stack operations
- [ ] Trace single stack method manually
- [ ] Implement three stack variation
- [ ] Test with all edge cases
- [ ] Add preprocessing (spaces, case)
- [ ] Implement recursive version
- [ ] Compare time/space complexities
- [ ] Add error handling
- [ ] Create comprehensive test suite

---

**Happy Coding! 🚀**

*"In data structures, as in life, what goes up must come down - but in stacks, it's LIFO!"*
