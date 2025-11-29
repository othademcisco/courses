# Pointers in C - Foundation for Data Structures

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Real-Life Analogies](#real-life-analogies)
3. [Memory Model](#memory-model)
4. [Pointer Operations](#pointer-operations)
5. [Implementation Examples](#implementation-examples)
6. [Common Pitfalls](#common-pitfalls)
7. [Practice Problems](#practice-problems)

---

## Introduction

A **pointer** is a variable that stores the memory address of another variable. Pointers are fundamental to C programming and essential for implementing data structures.

### Key Characteristics

- **Stores Address**: Points to memory location
- **Dereference**: Access value at address using `*`
- **Address-of**: Get address using `&`
- **Type-Specific**: `int*`, `char*`, `struct Node*`
- **Powerful**: Enable dynamic memory allocation

---

## Real-Life Analogies

### 🎓 Student Life: Room Number

- **Variable**: Student living in Room 305
- **Pointer**: "Go to Room 305" (the room number)
- **Dereferencing**: Actually going to Room 305 and meeting the student
- **Address-of (`&`)**: Asking "Which room are you in?" → "305"

### 💼 Employee Life: Employee ID Badge

- **Variable**: Employee John at desk
- **Pointer**: Employee ID "EMP12345" that locates John
- **Dereferencing**: Using ID to find John's actual desk
- **NULL pointer**: Invalid ID that doesn't point to anyone

---

## Memory Model

```c
int x = 10;
int *ptr = &x;

Memory Layout:
┌──────────┬───────────┐
│ Address  │   Value   │
├──────────┼───────────┤
│ 1000     │    10     │  ← Variable x
│ 2000     │   1000    │  ← Pointer ptr (stores address of x)
└──────────┴───────────┘

ptr → points to → x
*ptr → dereference → gets value 10
&x → gives → address 1000
```

---

## Pointer Operations

### 1. Declaration and Initialization

```c
#include <stdio.h>

int main() {
    int x = 10;
    int *ptr;       // Declaration
    
    ptr = &x;       // Initialization with address of x
    
    printf("Value of x: %d\n", x);
    printf("Address of x: %p\n", (void*)&x);
    printf("Value of ptr: %p\n", (void*)ptr);
    printf("Value at ptr: %d\n", *ptr);
    
    // Modify through pointer
    *ptr = 100;
    printf("New value of x: %d\n", x);  // x is now 100
    
    return 0;
}
```

### 2. Pointer Arithmetic

```c
#include <stdio.h>

int main() {
    int arr[] = {10, 20, 30, 40, 50};
    int *ptr = arr;  // Points to first element
    
    printf("First element: %d\n", *ptr);        // 10
    printf("Second element: %d\n", *(ptr+1));   // 20
    printf("Third element: %d\n", *(ptr+2));    // 30
    
    // Move pointer
    ptr++;
    printf("After ptr++: %d\n", *ptr);          // 20
    
    // Pointer subtraction
    printf("Difference: %ld\n", ptr - arr);     // 1
    
    return 0;
}
```

### 3. Dynamic Memory Allocation

```c
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Allocate single integer
    int *p = (int*)malloc(sizeof(int));
    if (p == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    *p = 25;
    printf("Value: %d\n", *p);
    free(p);  // Always free!
    
    // Allocate array
    int *arr = (int*)malloc(5 * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    for (int i = 0; i < 5; i++) {
        arr[i] = i * 10;
    }
    
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    free(arr);
    
    return 0;
}
```

### 4. Pointers and Functions

```c
#include <stdio.h>

/**
 * Pass by value - doesn't modify original
 */
void incrementValue(int x) {
    x++;  // Only modifies local copy
}

/**
 * Pass by reference - modifies original
 */
void incrementPointer(int *x) {
    (*x)++;  // Modifies original through pointer
}

/**
 * Swap two numbers using pointers
 */
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int num = 10;
    
    incrementValue(num);
    printf("After incrementValue: %d\n", num);      // Still 10
    
    incrementPointer(&num);
    printf("After incrementPointer: %d\n", num);    // Now 11
    
    int x = 5, y = 10;
    printf("Before swap: x=%d, y=%d\n", x, y);
    swap(&x, &y);
    printf("After swap: x=%d, y=%d\n", x, y);
    
    return 0;
}
```

### 5. Pointer to Pointer

```c
#include <stdio.h>

int main() {
    int x = 42;
    int *ptr = &x;          // Pointer to int
    int **pptr = &ptr;      // Pointer to pointer to int
    
    printf("Value of x: %d\n", x);
    printf("Value through ptr: %d\n", *ptr);
    printf("Value through pptr: %d\n", **pptr);
    
    // Modify through double pointer
    **pptr = 100;
    printf("New value: %d\n", x);  // 100
    
    return 0;
}
```

### 6. Pointers and Structures

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

int main() {
    // Stack allocation
    Student s1;
    Student *ptr1 = &s1;
    
    // Access using dot operator
    s1.age = 20;
    
    // Access using arrow operator
    ptr1->age = 21;
    strcpy(ptr1->name, "Alice");
    ptr1->gpa = 3.8;
    
    printf("Student: %s, Age: %d, GPA: %.2f\n",
           ptr1->name, ptr1->age, ptr1->gpa);
    
    // Heap allocation
    Student *ptr2 = (Student*)malloc(sizeof(Student));
    if (ptr2 != NULL) {
        strcpy(ptr2->name, "Bob");
        ptr2->age = 22;
        ptr2->gpa = 3.5;
        
        printf("Student: %s, Age: %d, GPA: %.2f\n",
               ptr2->name, ptr2->age, ptr2->gpa);
        
        free(ptr2);
    }
    
    return 0;
}
```

### 7. Function Pointers

```c
#include <stdio.h>

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

// Function that takes function pointer as parameter
int calculate(int (*operation)(int, int), int x, int y) {
    return operation(x, y);
}

int main() {
    int (*func_ptr)(int, int);
    
    // Point to add function
    func_ptr = add;
    printf("Add: %d\n", func_ptr(10, 5));
    
    // Point to subtract function
    func_ptr = subtract;
    printf("Subtract: %d\n", func_ptr(10, 5));
    
    // Using with calculate
    printf("Multiply via calculate: %d\n", calculate(multiply, 10, 5));
    
    return 0;
}
```

---

## Common Pitfalls

### 1. Dangling Pointer

```c
int *ptr;
{
    int x = 10;
    ptr = &x;
}
// ptr now points to deallocated stack memory - DANGEROUS!
```

### 2. Memory Leak

```c
int *ptr = (int*)malloc(sizeof(int));
ptr = NULL;  // Lost reference, memory leaked!
```

### 3. NULL Pointer Dereference

```c
int *ptr = NULL;
*ptr = 10;  // CRASH! Dereferencing NULL
```

### 4. Correct Pattern

```c
int *ptr = (int*)malloc(sizeof(int));
if (ptr != NULL) {
    *ptr = 10;
    free(ptr);
    ptr = NULL;  // Good practice
}
```

---

## Practice Problems

1. **Write function to swap using pointers**
2. **Implement dynamic array with resize**
3. **Create linked list node using pointers**
4. **Write function returning multiple values via pointers**
5. **Implement pointer-based matrix operations**

---

**Previous**: [← Linked Lists](04_Linked_Lists.md) | **Next**: [Structures →](06_Structures.md)

*📌 Master pointers—they're the foundation of all dynamic data structures in C!*
