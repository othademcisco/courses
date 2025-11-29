# Stacks - Data Structures in C

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Real-Life Analogies](#real-life-analogies)
3. [Memory Representation](#memory-representation)
4. [Time Complexity Analysis](#time-complexity-analysis)
5. [Implementation in C](#implementation-in-c)
6. [Algorithm Flowcharts](#algorithm-flowcharts)
7. [Step-by-Step Tracing](#step-by-step-tracing)
8. [Memory Tips & Mnemonics](#memory-tips--mnemonics)
9. [Practice Problems](#practice-problems)
10. [Knowledge Checkpoints](#knowledge-checkpoints)
11. [References](#references)

---

## Introduction

A **Stack** is a linear data structure that follows the **LIFO (Last In, First Out)** principle. The element inserted last is the first one to be removed.

### Key Characteristics

- **LIFO**: Last In, First Out
- **Two Main Operations**: Push (insert) and Pop (remove)
- **Single Access Point**: Top of the stack
- **Dynamic or Fixed Size**: Can be implemented using arrays or linked lists
- **Applications**: Function calls, undo mechanisms, expression evaluation

---

## Real-Life Analogies

### 🎓 Student Life Example: Plate Stack in Cafeteria

Imagine a stack of plates in your college cafeteria:

- **Push**: Placing a new clean plate on top
- **Pop**: Taking the topmost plate
- **Peek**: Looking at the top plate without removing it
- You always take from the top (last plate added)
- You can't access plates in the middle without removing those on top

### 💼 Employee Life Example: Browser History

Your browser's back button works like a stack:

- **Push**: Each new page visit is pushed onto the stack
- **Pop**: Clicking "Back" pops the current page, returning to the previous
- **Peek**: Seeing the current page title
- Most recent page is always on top

### 📚 Real-World Examples

1. **Undo/Redo** in text editors
2. **Function call stack** in programming
3. **Expression evaluation** (calculators)
4. **Backtracking** algorithms (maze solving)
5. **Parentheses matching** in compilers

---

## Memory Representation

### Array-Based Stack

```text
Stack with capacity 5, top = 2

┌─────┬─────┬─────┬─────┬─────┐
│ 10  │ 20  │ 30  │     │     │
└─────┴─────┴─────┴─────┴─────┘
  [0]   [1]   [2]   [3]   [4]
          ↑
         top

Operations:
- Push 40: top becomes 3, arr[3] = 40
- Pop: return arr[2], top becomes 1
- Peek: return arr[2] (no change to top)
```

### Linked List-Based Stack

```text
Stack implemented as singly linked list

    top
     ↓
  ┌────┐    ┌────┐    ┌────┐
  │ 30 │ -> │ 20 │ -> │ 10 │ -> NULL
  └────┘    └────┘    └────┘
   (top)   (middle) (bottom)

Operations:
- Push: Insert at head
- Pop: Delete from head
- Peek: Return head data
```

---

## Time Complexity Analysis

| Operation | Array Implementation | Linked List Implementation |
|-----------|---------------------|----------------------------|
| **Push** | O(1) | O(1) |
| **Pop** | O(1) | O(1) |
| **Peek/Top** | O(1) | O(1) |
| **isEmpty** | O(1) | O(1) |
| **isFull** | O(1) | N/A (dynamic) |
| **Search** | O(n) | O(n) |
| **Space** | O(n) | O(n) + pointers |

### Space Complexity

- **Array-based**: O(n) where n is maximum capacity
- **Linked List-based**: O(n) where n is current size + pointer overhead

---

## Implementation in C

### 1. Stack Using Array

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

/**
 * Stack structure using array
 */
typedef struct {
    int arr[MAX_SIZE];
    int top;  // Index of top element
} Stack;

/**
 * Initialize stack
 * Time Complexity: O(1)
 */
void initStack(Stack *s) {
    s->top = -1;  // Empty stack indicated by -1
}

/**
 * Check if stack is empty
 * Time Complexity: O(1)
 */
bool isEmpty(Stack *s) {
    return s->top == -1;
}

/**
 * Check if stack is full
 * Time Complexity: O(1)
 */
bool isFull(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

/**
 * Push element onto stack
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
bool push(Stack *s, int value) {
    // Check if stack is full
    if (isFull(s)) {
        printf("Stack Overflow! Cannot push %d\n", value);
        return false;
    }
    
    // Increment top and add element
    s->top++;
    s->arr[s->top] = value;
    printf("Pushed %d onto stack\n", value);
    return true;
}

/**
 * Pop element from stack
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
int pop(Stack *s) {
    // Check if stack is empty
    if (isEmpty(s)) {
        printf("Stack Underflow! Cannot pop\n");
        return -1;
    }
    
    // Get top element and decrement top
    int value = s->arr[s->top];
    s->top--;
    printf("Popped %d from stack\n", value);
    return value;
}

/**
 * Peek at top element without removing
 * Time Complexity: O(1)
 */
int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty!\n");
        return -1;
    }
    return s->arr[s->top];
}

/**
 * Display all stack elements
 * Time Complexity: O(n)
 */
void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty!\n");
        return;
    }
    
    printf("Stack (top to bottom): ");
    for (int i = s->top; i >= 0; i--) {
        printf("%d ", s->arr[i]);
    }
    printf("\n");
}

/**
 * Get current size of stack
 * Time Complexity: O(1)
 */
int size(Stack *s) {
    return s->top + 1;
}

int main() {
    Stack s;
    initStack(&s);
    
    // Example: Student assignment submission tracking
    printf("=== Assignment Submission Stack ===\n");
    
    push(&s, 101);  // Student ID 101
    push(&s, 102);
    push(&s, 103);
    push(&s, 104);
    
    display(&s);
    
    printf("\nTop student ID: %d\n", peek(&s));
    printf("Stack size: %d\n", size(&s));
    
    printf("\nGrading (LIFO - last submitted, first graded):\n");
    pop(&s);
    pop(&s);
    
    display(&s);
    
    return 0;
}
```

### 2. Stack Using Linked List

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/**
 * Node structure for linked list-based stack
 */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

/**
 * Stack structure
 */
typedef struct {
    Node *top;
    int count;  // Track number of elements
} Stack;

/**
 * Initialize stack
 * Time Complexity: O(1)
 */
void initStack(Stack *s) {
    s->top = NULL;
    s->count = 0;
}

/**
 * Check if stack is empty
 * Time Complexity: O(1)
 */
bool isEmpty(Stack *s) {
    return s->top == NULL;
}

/**
 * Push element onto stack
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
bool push(Stack *s, int value) {
    // Create new node
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return false;
    }
    
    // Initialize new node
    newNode->data = value;
    newNode->next = s->top;  // Point to current top
    
    // Update top
    s->top = newNode;
    s->count++;
    
    printf("Pushed %d onto stack\n", value);
    return true;
}

/**
 * Pop element from stack
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
int pop(Stack *s) {
    // Check if stack is empty
    if (isEmpty(s)) {
        printf("Stack Underflow! Cannot pop\n");
        return -1;
    }
    
    // Save top node and data
    Node *temp = s->top;
    int value = temp->data;
    
    // Update top to next node
    s->top = s->top->next;
    
    // Free memory
    free(temp);
    s->count--;
    
    printf("Popped %d from stack\n", value);
    return value;
}

/**
 * Peek at top element
 * Time Complexity: O(1)
 */
int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty!\n");
        return -1;
    }
    return s->top->data;
}

/**
 * Display all elements
 * Time Complexity: O(n)
 */
void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty!\n");
        return;
    }
    
    printf("Stack (top to bottom): ");
    Node *current = s->top;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

/**
 * Get stack size
 * Time Complexity: O(1)
 */
int size(Stack *s) {
    return s->count;
}

/**
 * Clear entire stack
 * Time Complexity: O(n)
 */
void clearStack(Stack *s) {
    while (!isEmpty(s)) {
        pop(s);
    }
    printf("Stack cleared!\n");
}

int main() {
    Stack s;
    initStack(&s);
    
    // Example: Browser history
    printf("=== Browser History Stack ===\n");
    
    push(&s, 1);  // Homepage
    push(&s, 2);  // Search page
    push(&s, 3);  // Results page
    push(&s, 4);  // Article page
    
    display(&s);
    
    printf("\nCurrent page: %d\n", peek(&s));
    printf("Pages visited: %d\n", size(&s));
    
    printf("\nGoing back (popping):\n");
    pop(&s);
    pop(&s);
    
    display(&s);
    
    clearStack(&s);
    
    return 0;
}
```

### 3. Application: Balanced Parentheses Checker

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char arr[MAX_SIZE];
    int top;
} CharStack;

void initStack(CharStack *s) {
    s->top = -1;
}

bool isEmpty(CharStack *s) {
    return s->top == -1;
}

bool isFull(CharStack *s) {
    return s->top == MAX_SIZE - 1;
}

void push(CharStack *s, char ch) {
    if (!isFull(s)) {
        s->arr[++s->top] = ch;
    }
}

char pop(CharStack *s) {
    if (!isEmpty(s)) {
        return s->arr[s->top--];
    }
    return '\0';
}

char peek(CharStack *s) {
    if (!isEmpty(s)) {
        return s->arr[s->top];
    }
    return '\0';
}

/**
 * Check if parentheses are balanced
 * Time Complexity: O(n) where n is string length
 * Space Complexity: O(n) in worst case
 */
bool isBalanced(char *expression) {
    CharStack s;
    initStack(&s);
    
    for (int i = 0; expression[i] != '\0'; i++) {
        char ch = expression[i];
        
        // Push opening brackets
        if (ch == '(' || ch == '{' || ch == '[') {
            push(&s, ch);
        }
        // Check closing brackets
        else if (ch == ')' || ch == '}' || ch == ']') {
            if (isEmpty(&s)) {
                return false;  // No matching opening bracket
            }
            
            char top = pop(&s);
            
            // Check if brackets match
            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '[')) {
                return false;
            }
        }
    }
    
    // Stack should be empty if balanced
    return isEmpty(&s);
}

int main() {
    char *expressions[] = {
        "{[()]}",           // Balanced
        "{[(])}",           // Not balanced
        "((()))",           // Balanced
        "({[}])",           // Not balanced
        "",                 // Balanced (empty)
        "((())",            // Not balanced
    };
    
    int n = sizeof(expressions) / sizeof(expressions[0]);
    
    printf("=== Parentheses Balance Checker ===\n\n");
    
    for (int i = 0; i < n; i++) {
        printf("Expression: %-15s -> %s\n", 
               expressions[i],
               isBalanced(expressions[i]) ? "BALANCED" : "NOT BALANCED");
    }
    
    return 0;
}
```

### 4. Application: Reverse a String

```c
#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char arr[MAX_SIZE];
    int top;
} CharStack;

void initStack(CharStack *s) {
    s->top = -1;
}

bool isEmpty(CharStack *s) {
    return s->top == -1;
}

void push(CharStack *s, char ch) {
    if (s->top < MAX_SIZE - 1) {
        s->arr[++s->top] = ch;
    }
}

char pop(CharStack *s) {
    if (!isEmpty(s)) {
        return s->arr[s->top--];
    }
    return '\0';
}

/**
 * Reverse a string using stack
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 */
void reverseString(char *str) {
    CharStack s;
    initStack(&s);
    
    int len = strlen(str);
    
    // Push all characters onto stack
    for (int i = 0; i < len; i++) {
        push(&s, str[i]);
    }
    
    // Pop characters back into string
    for (int i = 0; i < len; i++) {
        str[i] = pop(&s);
    }
}

int main() {
    char str1[] = "HELLO";
    char str2[] = "Student Life";
    
    printf("Original: %s\n", str1);
    reverseString(str1);
    printf("Reversed: %s\n\n", str1);
    
    printf("Original: %s\n", str2);
    reverseString(str2);
    printf("Reversed: %s\n", str2);
    
    return 0;
}
```

### 5. Application: Infix to Postfix Conversion

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    char arr[MAX_SIZE];
    int top;
} CharStack;

void initStack(CharStack *s) {
    s->top = -1;
}

bool isEmpty(CharStack *s) {
    return s->top == -1;
}

void push(CharStack *s, char ch) {
    if (s->top < MAX_SIZE - 1) {
        s->arr[++s->top] = ch;
    }
}

char pop(CharStack *s) {
    if (!isEmpty(s)) {
        return s->arr[s->top--];
    }
    return '\0';
}

char peek(CharStack *s) {
    if (!isEmpty(s)) {
        return s->arr[s->top];
    }
    return '\0';
}

/**
 * Get precedence of operators
 */
int precedence(char op) {
    switch(op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return 0;
    }
}

/**
 * Check if character is operator
 */
bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^';
}

/**
 * Convert infix expression to postfix
 * Time Complexity: O(n) where n is expression length
 * Space Complexity: O(n)
 */
void infixToPostfix(char *infix, char *postfix) {
    CharStack s;
    initStack(&s);
    
    int j = 0;  // Index for postfix
    
    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        
        // If operand, add to output
        if (isalnum(ch)) {
            postfix[j++] = ch;
        }
        // If '(', push to stack
        else if (ch == '(') {
            push(&s, ch);
        }
        // If ')', pop until '('
        else if (ch == ')') {
            while (!isEmpty(&s) && peek(&s) != '(') {
                postfix[j++] = pop(&s);
            }
            pop(&s);  // Remove '('
        }
        // If operator
        else if (isOperator(ch)) {
            // Pop operators with higher or equal precedence
            while (!isEmpty(&s) && precedence(peek(&s)) >= precedence(ch)) {
                postfix[j++] = pop(&s);
            }
            push(&s, ch);
        }
    }
    
    // Pop remaining operators
    while (!isEmpty(&s)) {
        postfix[j++] = pop(&s);
    }
    
    postfix[j] = '\0';  // Null terminate
}

int main() {
    char infix[MAX_SIZE];
    char postfix[MAX_SIZE];
    
    printf("=== Infix to Postfix Converter ===\n\n");
    
    char *examples[] = {
        "A+B*C",
        "(A+B)*C",
        "A+B*C-D",
        "A*(B+C)/D"
    };
    
    for (int i = 0; i < 4; i++) {
        strcpy(infix, examples[i]);
        infixToPostfix(infix, postfix);
        printf("Infix:    %s\n", infix);
        printf("Postfix:  %s\n\n", postfix);
    }
    
    return 0;
}
```

### 6. Application: Evaluate Postfix Expression

```c
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];
    int top;
} IntStack;

void initStack(IntStack *s) {
    s->top = -1;
}

bool isEmpty(IntStack *s) {
    return s->top == -1;
}

void push(IntStack *s, int value) {
    if (s->top < MAX_SIZE - 1) {
        s->arr[++s->top] = value;
    }
}

int pop(IntStack *s) {
    if (!isEmpty(s)) {
        return s->arr[s->top--];
    }
    return 0;
}

/**
 * Evaluate postfix expression
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 */
int evaluatePostfix(char *postfix) {
    IntStack s;
    initStack(&s);
    
    for (int i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];
        
        // If digit, push to stack
        if (isdigit(ch)) {
            push(&s, ch - '0');  // Convert char to int
        }
        // If operator, pop two operands and apply
        else {
            int operand2 = pop(&s);
            int operand1 = pop(&s);
            int result;
            
            switch(ch) {
                case '+': result = operand1 + operand2; break;
                case '-': result = operand1 - operand2; break;
                case '*': result = operand1 * operand2; break;
                case '/': result = operand1 / operand2; break;
                default: result = 0;
            }
            
            push(&s, result);
        }
    }
    
    return pop(&s);
}

int main() {
    char *postfix1 = "23*5+";      // (2*3)+5 = 11
    char *postfix2 = "234*+";      // 2+(3*4) = 14
    char *postfix3 = "53+2*";      // (5+3)*2 = 16
    
    printf("=== Postfix Expression Evaluator ===\n\n");
    
    printf("Expression: %s -> Result: %d\n", postfix1, evaluatePostfix(postfix1));
    printf("Expression: %s -> Result: %d\n", postfix2, evaluatePostfix(postfix2));
    printf("Expression: %s -> Result: %d\n", postfix3, evaluatePostfix(postfix3));
    
    return 0;
}
```

---

## Algorithm Flowcharts

### Push Operation Flowchart

```mermaid
flowchart TD
    Start([Start Push]) --> CheckFull{Is Stack Full?}
    CheckFull -->|Yes| Overflow[Print Stack Overflow]
    CheckFull -->|No| Increment[top = top + 1]
    Increment --> Insert["arr[top] = value"]
    Insert --> Success[Return True]
    Overflow --> Fail[Return False]
    Success --> End([End])
    Fail --> End
```

### Pop Operation Flowchart

```mermaid
flowchart TD
    Start([Start Pop]) --> CheckEmpty{Is Stack Empty?}
    CheckEmpty -->|Yes| Underflow[Print Stack Underflow<br/>Return -1]
    CheckEmpty -->|No| GetValue["value = arr[top]"]
    GetValue --> Decrement[top = top - 1]
    Decrement --> Return[Return value]
    Underflow --> End([End])
    Return --> End
```

### Balanced Parentheses Flowchart

```mermaid
flowchart TD
    Start([Start]) --> Init[Initialize Empty Stack]
    Init --> Loop{More chars?}
    Loop -->|No| CheckEmpty{Stack Empty?}
    Loop -->|Yes| GetChar[Get next character]
    GetChar --> IsOpening{Opening bracket?}
    IsOpening -->|Yes| PushIt[Push to stack]
    IsOpening -->|No| IsClosing{Closing bracket?}
    PushIt --> Loop
    IsClosing -->|No| Loop
    IsClosing -->|Yes| EmptyCheck{Stack Empty?}
    EmptyCheck -->|Yes| NotBalanced[Return False]
    EmptyCheck -->|No| PopTop[Pop top element]
    PopTop --> Match{Brackets match?}
    Match -->|No| NotBalanced
    Match -->|Yes| Loop
    CheckEmpty -->|Yes| Balanced[Return True]
    CheckEmpty -->|No| NotBalanced
    Balanced --> End([End])
    NotBalanced --> End
```

---

## Step-by-Step Tracing

### Example 1: Stack Operations

**Operations**: Push 10, Push 20, Push 30, Pop, Push 40, Pop, Pop

| Step | Operation | Action | top | Stack State | Returned Value |
|------|-----------|--------|-----|-------------|----------------|
| 0 | Init | - | -1 | [] | - |
| 1 | Push 10 | top++, arr[0]=10 | 0 | [10] | - |
| 2 | Push 20 | top++, arr[1]=20 | 1 | [10, 20] | - |
| 3 | Push 30 | top++, arr[2]=30 | 2 | [10, 20, 30] | - |
| 4 | Pop | value=arr[2], top-- | 1 | [10, 20] | 30 |
| 5 | Push 40 | top++, arr[2]=40 | 2 | [10, 20, 40] | - |
| 6 | Pop | value=arr[2], top-- | 1 | [10, 20] | 40 |
| 7 | Pop | value=arr[1], top-- | 0 | [10] | 20 |

### Example 2: Balanced Parentheses Check

**Expression**: `{[()]}`

| Step | Character | Stack Before | Action | Stack After | Notes |
|------|-----------|--------------|--------|-------------|-------|
| 1 | `{` | [] | Push `{` | [`{`] | Opening bracket |
| 2 | `[` | [`{`] | Push `[` | [`{`, `[`] | Opening bracket |
| 3 | `(` | [`{`, `[`] | Push `(` | [`{`, `[`, `(`] | Opening bracket |
| 4 | `)` | [`{`, `[`, `(`] | Pop, match with `)` | [`{`, `[`] | Matched! |
| 5 | `]` | [`{`, `[`] | Pop, match with `]` | [`{`] | Matched! |
| 6 | `}` | [`{`] | Pop, match with `}` | [] | Matched! |
| 7 | End | [] | Check empty | [] | **BALANCED** ✓ |

### Example 3: Infix to Postfix Conversion

**Infix**: `A+B*C`  
**Expected Postfix**: `ABC*+`

| Step | Char | Type | Stack | Output | Explanation |
|------|------|------|-------|--------|-------------|
| 1 | A | Operand | [] | A | Add to output |
| 2 | + | Operator | [+] | A | Push operator |
| 3 | B | Operand | [+] | AB | Add to output |
| 4 | * | Operator | [+, *] | AB | * has higher precedence than + |
| 5 | C | Operand | [+, *] | ABC | Add to output |
| 6 | End | - | [] | ABC*+ | Pop all: * then + |

**Result**: `ABC*+` ✓

---

## Memory Tips & Mnemonics

### 🧠 LIFO Remember: "LAST"

- **L**ast item added
- **A**lways removed first
- **S**ingle point of access (top)
- **T**op operations only

### 📚 Stack Operations: "PPP"

- **P**ush - Add to top
- **P**op - Remove from top
- **P**eek - View top (no removal)

### 🔧 When to Use Stack: "UBER"

- **U**ndo operations
- **B**alanced parentheses
- **E**xpression evaluation
- **R**ecursion/Function calls

### 🎯 Operator Precedence: "PEMDAS"

- **P**arentheses: ()
- **E**xponents: ^
- **M**ultiplication/**D**ivision: *, /
- **A**ddition/**S**ubtraction: +, -

### 💡 Array vs Linked List Stack

**"FAST vs FLEX"**

- **Array**: FAST (fixed size, direct access)
- **Linked List**: FLEX (flexible size, extra memory)

---

## Practice Problems

### Level 1: Beginner

1. **Implement Stack Operations**
   - Create a stack and implement all basic operations
   - Test with 10 push/pop operations

2. **Reverse an Array Using Stack**
   - Input: [1, 2, 3, 4, 5]
   - Output: [5, 4, 3, 2, 1]

3. **Check for Palindrome**
   - Use stack to check if a string is a palindrome
   - Input: "RACECAR" → Output: True
   - Input: "HELLO" → Output: False

4. **Stack Min/Max**
   - Implement functions to find min and max elements in stack
   - Time: O(n), Space: O(1)

### Level 2: Intermediate

5. **Implement Two Stacks in One Array**
   - Use single array for two stacks
   - Stack 1 grows from left, Stack 2 from right

6. **Next Greater Element**
   - Find next greater element for each element in array
   - Input: [4, 5, 2, 10, 8]
   - Output: [5, 10, 10, -1, -1]

7. **Valid Parentheses Variants**
   - Check balance for: (), {}, [], <>, /* */
   - Handle nested combinations

8. **Stock Span Problem**
   - Calculate stock span for each day
   - Input: [100, 80, 60, 70, 60, 75, 85]
   - Output: [1, 1, 1, 2, 1, 4, 6]

### Level 3: Advanced

9. **Implement Min Stack**
   - Stack with O(1) push, pop, and getMin operations
   - Each operation must be constant time

10. **Largest Rectangle in Histogram**
    - Find largest rectangular area in histogram
    - Input: [2, 1, 5, 6, 2, 3]
    - Output: 10

11. **Infix Expression Evaluator**
    - Directly evaluate infix expressions
    - Handle: +, -, *, /, ^, ()
    - Input: "3 + 5 * (2 - 8)"
    - Output: -27

12. **Celebrity Problem**
    - Find celebrity in party (knows no one, known by all)
    - Use stack-based approach
    - Time: O(n), Space: O(n)

---

## Knowledge Checkpoints

### ✅ Checkpoint 1: Understanding

- [ ] Can you explain LIFO principle with a real example?
- [ ] What's the difference between push and pop?
- [ ] When is a stack overflow vs underflow?
- [ ] Why is top = -1 for empty stack?

### ✅ Checkpoint 2: Implementation

- [ ] Can you implement stack using array from scratch?
- [ ] Can you implement stack using linked list?
- [ ] Which implementation is better and when?
- [ ] How do you handle stack full condition?

### ✅ Checkpoint 3: Applications

- [ ] Can you check balanced parentheses manually?
- [ ] Can you convert infix to postfix by hand?
- [ ] How does function call stack work?
- [ ] Can you trace a recursive call using stack?

### ✅ Checkpoint 4: Problem Solving

- [ ] Can you solve problems without looking at solutions?
- [ ] Can you optimize space/time complexity?
- [ ] Can you identify when to use stack?
- [ ] Can you handle edge cases (empty, full, single element)?

---

## Comparison Table

### Stack Implementation Comparison

| Aspect | Array-Based | Linked List-Based |
|--------|-------------|-------------------|
| **Size** | Fixed (compile-time) | Dynamic (runtime) |
| **Memory** | Contiguous, pre-allocated | Scattered, allocated on demand |
| **Overflow** | Yes (fixed capacity) | No (until system memory full) |
| **Cache Performance** | Better (locality) | Worse (scattered nodes) |
| **Memory Overhead** | None | Extra pointer per node |
| **Implementation** | Simpler | More complex |
| **Best For** | Known max size | Unknown/variable size |

### Stack vs Other Data Structures

| Feature | Stack | Queue | Array | Linked List |
|---------|-------|-------|-------|-------------|
| **Access Pattern** | LIFO | FIFO | Random | Sequential |
| **Insert** | O(1) top | O(1) rear | O(n) middle | O(1) front |
| **Delete** | O(1) top | O(1) front | O(n) middle | O(1) front |
| **Search** | O(n) | O(n) | O(1)/O(n) | O(n) |
| **Use Case** | Undo, recursion | Scheduling | Direct access | Dynamic size |

---

## References for Further Exploration

### 📚 Books

1. **"Data Structures and Algorithms in C"** - Adam Drozdek
   - Chapter 4: Stacks and Queues

2. **"Introduction to Algorithms"** - CLRS
   - Section 10.1: Stacks and Queues

3. **"The Algorithm Design Manual"** - Steven Skiena
   - Chapter 3: Data Structures

### 🌐 Online Resources

1. **GeeksforGeeks**: https://www.geeksforgeeks.org/stack-data-structure/
2. **Visualgo**: https://visualgo.net/en/list (Stack visualization)
3. **Stack Overflow**: Real-world stack applications
4. **LeetCode**: Stack problems collection

### 🎥 Video Tutorials

1. **MIT OpenCourseWare**: Lecture on Stacks
2. **CS50**: Stack data structure
3. **mycodeschool** (YouTube): Stack playlist

### 📝 Practice Platforms

1. **LeetCode**: 50+ stack problems
2. **HackerRank**: Stack challenges
3. **CodeChef**: Stack problems
4. **InterviewBit**: Stack interview questions

### 🔬 Advanced Topics

- **Stack frames** in assembly language
- **Call stack** in operating systems
- **Expression parsing** in compilers
- **Backtracking algorithms** using stack
- **DFS (Depth-First Search)** using stack

---

## Summary

Stacks are essential data structures with LIFO behavior:

### ✅ Pros

- Simple and efficient O(1) operations
- Ideal for reversing, backtracking, parsing
- Natural fit for recursive algorithms
- Easy to implement

### ❌ Cons

- Limited access (only top element)
- No random access to elements
- Fixed size (array implementation)
- Memory overhead (linked list implementation)

### 🎯 Key Takeaway

Use stacks when you need **Last-In-First-Out** behavior. Common scenarios:
- Undo/Redo functionality
- Expression evaluation
- Backtracking algorithms
- Function call management

---

**Previous Topic**: [← Arrays](01_Arrays.md)  
**Next Topic**: [Queues →](03_Queues.md)

---

*📌 Practice Tip: Implement each application from scratch. Understand why stack is the natural choice for these problems!*
