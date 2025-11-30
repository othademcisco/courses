# Lab 3: Set Operations Using Bit Vectors and Ordered Linked Lists

## 📚 Learning Objectives

- Master bit manipulation techniques
- Understand set theory and operations
- Implement linked lists for ordered data
- Compare space-time tradeoffs between implementations

## 🎯 Real-Life Application

**Student Life Example**: Managing course enrollments - finding common courses between students (intersection), all courses offered (union), courses unique to a program (difference).

**Employee Life Example**: HR departments use set operations for:
- Finding employees with specific skill combinations (intersection)
- Merging department rosters (union)
- Identifying employees needing training (difference)

## 🧠 Memory Tip (Mnemonic)

**"UIDS"** - The four fundamental set operations:
- **U**nion: All elements from both sets
- **I**ntersection: Common elements only
- **D**ifference: Elements in first but not second
- **S**ymmetric Difference: Elements in either but not both

**Bit Vector Tip:** "Each bit represents membership - 1 means IN, 0 means OUT"

---

## 📊 Algorithm Flow

```mermaid
flowchart TD
    A[Start] --> B{Choose Implementation}
    B -->|Bit Vector| C[Create Bit Array]
    B -->|Linked List| D[Create Ordered List]
    C --> E[Initialize Universe Size]
    D --> F[Initialize Head Pointer]
    E --> G{Choose Operation}
    F --> G
    G -->|Union| H[Bit: OR Operation]
    G -->|Union| I[List: Merge Sorted]
    G -->|Intersection| J[Bit: AND Operation]
    G -->|Intersection| K[List: Two Pointers]
    G -->|Difference| L[Bit: AND NOT Operation]
    G -->|Difference| M[List: Skip Common]
    H --> N[Display Result]
    I --> N
    J --> N
    K --> N
    L --> N
    M --> N
    N --> O[End]
```

---

## 💻 Implementation

### Part 1: Bit Vector Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define UNIVERSE_SIZE 64  // Maximum element value (0-63)
#define WORD_SIZE 64      // Using 64-bit integers

/*
 * Bit Vector Set Structure
 * - Uses bit manipulation for compact storage
 * - Each bit represents presence/absence of an element
 * - Extremely space-efficient for dense sets
 */
typedef struct {
    unsigned long long bits;  // 64-bit vector
    int universeSize;
} BitSet;

/*
 * Function: initBitSet
 * Purpose: Initialize an empty bit set
 * Time Complexity: O(1)
 */
void initBitSet(BitSet *set) {
    set->bits = 0ULL;
    set->universeSize = UNIVERSE_SIZE;
}

/*
 * Function: addElement
 * Purpose: Add an element to the bit set
 * Time Complexity: O(1)
 * 
 * Algorithm: Set the bit at position 'element' to 1
 * Example: To add 3, set bit 3: bits |= (1 << 3)
 */
void addElement(BitSet *set, int element) {
    if (element < 0 || element >= set->universeSize) {
        printf("Element %d out of range!\n", element);
        return;
    }
    set->bits |= (1ULL << element);
    printf("  Added %d: bits = 0x%llx\n", element, set->bits);
}

/*
 * Function: removeElement
 * Purpose: Remove an element from the bit set
 * Time Complexity: O(1)
 */
void removeElement(BitSet *set, int element) {
    if (element < 0 || element >= set->universeSize) return;
    set->bits &= ~(1ULL << element);
}

/*
 * Function: contains
 * Purpose: Check if element is in the set
 * Time Complexity: O(1)
 */
bool contains(BitSet *set, int element) {
    if (element < 0 || element >= set->universeSize) return false;
    return (set->bits & (1ULL << element)) != 0;
}

/*
 * Function: unionSet
 * Purpose: Compute A ∪ B (all elements in either set)
 * Time Complexity: O(1) - single bitwise OR operation
 * 
 * Example:
 * A = {1, 2, 5}    → bits = 0b00100110
 * B = {2, 3, 4}    → bits = 0b00011100
 * A ∪ B = {1,2,3,4,5} → bits = 0b00111110
 */
BitSet unionSet(BitSet *a, BitSet *b) {
    BitSet result;
    result.bits = a->bits | b->bits;
    result.universeSize = a->universeSize;
    return result;
}

/*
 * Function: intersectionSet
 * Purpose: Compute A ∩ B (elements in both sets)
 * Time Complexity: O(1) - single bitwise AND operation
 * 
 * Example:
 * A = {1, 2, 5}    → bits = 0b00100110
 * B = {2, 3, 4}    → bits = 0b00011100
 * A ∩ B = {2}      → bits = 0b00000100
 */
BitSet intersectionSet(BitSet *a, BitSet *b) {
    BitSet result;
    result.bits = a->bits & b->bits;
    result.universeSize = a->universeSize;
    return result;
}

/*
 * Function: differenceSet
 * Purpose: Compute A - B (elements in A but not in B)
 * Time Complexity: O(1) - bitwise AND with NOT
 * 
 * Example:
 * A = {1, 2, 5}    → bits = 0b00100110
 * B = {2, 3, 4}    → bits = 0b00011100
 * A - B = {1, 5}   → bits = 0b00100010
 */
BitSet differenceSet(BitSet *a, BitSet *b) {
    BitSet result;
    result.bits = a->bits & (~b->bits);
    result.universeSize = a->universeSize;
    return result;
}

/*
 * Function: symmetricDifferenceSet
 * Purpose: Compute A △ B (elements in either but not both)
 * Time Complexity: O(1) - bitwise XOR operation
 * 
 * Example:
 * A = {1, 2, 5}    → bits = 0b00100110
 * B = {2, 3, 4}    → bits = 0b00011100
 * A △ B = {1,3,4,5}→ bits = 0b00111010
 */
BitSet symmetricDifferenceSet(BitSet *a, BitSet *b) {
    BitSet result;
    result.bits = a->bits ^ b->bits;
    result.universeSize = a->universeSize;
    return result;
}

/*
 * Function: isSubset
 * Purpose: Check if A ⊆ B (all elements of A are in B)
 * Time Complexity: O(1)
 */
bool isSubset(BitSet *a, BitSet *b) {
    return (a->bits & b->bits) == a->bits;
}

/*
 * Function: cardinality
 * Purpose: Count number of elements in set
 * Time Complexity: O(1) with built-in popcount
 */
int cardinality(BitSet *set) {
    return __builtin_popcountll(set->bits);
}

/*
 * Function: displayBitSet
 * Purpose: Print all elements in the set
 * Time Complexity: O(n) where n is universe size
 */
void displayBitSet(BitSet *set, const char *name) {
    printf("%s = { ", name);
    bool first = true;
    for (int i = 0; i < set->universeSize; i++) {
        if (contains(set, i)) {
            if (!first) printf(", ");
            printf("%d", i);
            first = false;
        }
    }
    printf(" }\n");
    printf("Binary: 0x%llx (cardinality: %d)\n\n", set->bits, cardinality(set));
}

/*
 * Demonstration of bit vector operations
 */
void demonstrateBitVector() {
    printf("=================================================\n");
    printf("        BIT VECTOR SET OPERATIONS               \n");
    printf("=================================================\n\n");
    
    BitSet A, B;
    initBitSet(&A);
    initBitSet(&B);
    
    // Create Set A = {1, 2, 5, 7, 10}
    printf("Creating Set A:\n");
    int elementsA[] = {1, 2, 5, 7, 10};
    for (int i = 0; i < 5; i++) {
        addElement(&A, elementsA[i]);
    }
    displayBitSet(&A, "Set A");
    
    // Create Set B = {2, 3, 5, 8, 10, 12}
    printf("Creating Set B:\n");
    int elementsB[] = {2, 3, 5, 8, 10, 12};
    for (int i = 0; i < 6; i++) {
        addElement(&B, elementsB[i]);
    }
    displayBitSet(&B, "Set B");
    
    // Union
    printf("--- UNION (A ∪ B) ---\n");
    BitSet unionResult = unionSet(&A, &B);
    displayBitSet(&unionResult, "A ∪ B");
    
    // Intersection
    printf("--- INTERSECTION (A ∩ B) ---\n");
    BitSet intersectResult = intersectionSet(&A, &B);
    displayBitSet(&intersectResult, "A ∩ B");
    
    // Difference
    printf("--- DIFFERENCE (A - B) ---\n");
    BitSet diffResult = differenceSet(&A, &B);
    displayBitSet(&diffResult, "A - B");
    
    // Symmetric Difference
    printf("--- SYMMETRIC DIFFERENCE (A △ B) ---\n");
    BitSet symDiffResult = symmetricDifferenceSet(&A, &B);
    displayBitSet(&symDiffResult, "A △ B");
    
    // Subset check
    printf("--- SUBSET CHECK ---\n");
    BitSet C;
    initBitSet(&C);
    addElement(&C, 2);
    addElement(&C, 5);
    displayBitSet(&C, "Set C");
    printf("C ⊆ A? %s\n", isSubset(&C, &A) ? "Yes" : "No");
    printf("A ⊆ C? %s\n\n", isSubset(&A, &C) ? "Yes" : "No");
}
```

---

### Part 2: Ordered Linked List Implementation

```c
/*
 * Node structure for ordered linked list
 * - data: the element value
 * - next: pointer to next node
 */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

/*
 * Linked List Set Structure
 * - Elements stored in ascending order
 * - No duplicates allowed
 */
typedef struct {
    Node *head;
    int size;
} LinkedSet;

/*
 * Function: initLinkedSet
 * Purpose: Initialize an empty linked set
 * Time Complexity: O(1)
 */
void initLinkedSet(LinkedSet *set) {
    set->head = NULL;
    set->size = 0;
}

/*
 * Function: createNode
 * Purpose: Create a new node
 * Time Complexity: O(1)
 */
Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

/*
 * Function: insertSorted
 * Purpose: Insert element maintaining sorted order
 * Time Complexity: O(n) - may need to traverse entire list
 * 
 * Algorithm:
 * 1. If list empty or element < head, insert at beginning
 * 2. Traverse to find correct position
 * 3. Insert maintaining order, avoid duplicates
 */
void insertSorted(LinkedSet *set, int data) {
    Node *newNode = createNode(data);
    
    // Case 1: Empty list or insert at beginning
    if (set->head == NULL || set->head->data > data) {
        newNode->next = set->head;
        set->head = newNode;
        set->size++;
        return;
    }
    
    // Case 2: Find correct position
    Node *current = set->head;
    while (current->next != NULL && current->next->data < data) {
        current = current->next;
    }
    
    // Check for duplicate
    if (current->data == data || 
        (current->next != NULL && current->next->data == data)) {
        free(newNode);
        return;
    }
    
    // Insert
    newNode->next = current->next;
    current->next = newNode;
    set->size++;
}

/*
 * Function: linkedUnion
 * Purpose: Compute A ∪ B using merge technique
 * Time Complexity: O(m + n) where m, n are set sizes
 * 
 * Algorithm: Merge two sorted lists like in merge sort
 */
LinkedSet linkedUnion(LinkedSet *a, LinkedSet *b) {
    LinkedSet result;
    initLinkedSet(&result);
    
    Node *ptrA = a->head;
    Node *ptrB = b->head;
    
    while (ptrA != NULL || ptrB != NULL) {
        if (ptrA == NULL) {
            insertSorted(&result, ptrB->data);
            ptrB = ptrB->next;
        } else if (ptrB == NULL) {
            insertSorted(&result, ptrA->data);
            ptrA = ptrA->next;
        } else if (ptrA->data < ptrB->data) {
            insertSorted(&result, ptrA->data);
            ptrA = ptrA->next;
        } else if (ptrA->data > ptrB->data) {
            insertSorted(&result, ptrB->data);
            ptrB = ptrB->next;
        } else {  // Equal - add once
            insertSorted(&result, ptrA->data);
            ptrA = ptrA->next;
            ptrB = ptrB->next;
        }
    }
    
    return result;
}

/*
 * Function: linkedIntersection
 * Purpose: Compute A ∩ B
 * Time Complexity: O(m + n)
 * 
 * Algorithm: Use two pointers, add only common elements
 */
LinkedSet linkedIntersection(LinkedSet *a, LinkedSet *b) {
    LinkedSet result;
    initLinkedSet(&result);
    
    Node *ptrA = a->head;
    Node *ptrB = b->head;
    
    while (ptrA != NULL && ptrB != NULL) {
        if (ptrA->data < ptrB->data) {
            ptrA = ptrA->next;
        } else if (ptrA->data > ptrB->data) {
            ptrB = ptrB->next;
        } else {  // Equal - add to result
            insertSorted(&result, ptrA->data);
            ptrA = ptrA->next;
            ptrB = ptrB->next;
        }
    }
    
    return result;
}

/*
 * Function: linkedDifference
 * Purpose: Compute A - B
 * Time Complexity: O(m + n)
 * 
 * Algorithm: Add elements from A that are not in B
 */
LinkedSet linkedDifference(LinkedSet *a, LinkedSet *b) {
    LinkedSet result;
    initLinkedSet(&result);
    
    Node *ptrA = a->head;
    Node *ptrB = b->head;
    
    while (ptrA != NULL) {
        if (ptrB == NULL || ptrA->data < ptrB->data) {
            insertSorted(&result, ptrA->data);
            ptrA = ptrA->next;
        } else if (ptrA->data > ptrB->data) {
            ptrB = ptrB->next;
        } else {  // Equal - skip
            ptrA = ptrA->next;
            ptrB = ptrB->next;
        }
    }
    
    return result;
}

/*
 * Function: displayLinkedSet
 * Purpose: Print all elements in the set
 * Time Complexity: O(n)
 */
void displayLinkedSet(LinkedSet *set, const char *name) {
    printf("%s = { ", name);
    Node *current = set->head;
    bool first = true;
    while (current != NULL) {
        if (!first) printf(", ");
        printf("%d", current->data);
        first = false;
        current = current->next;
    }
    printf(" } (size: %d)\n\n", set->size);
}

/*
 * Function: freeLinkedSet
 * Purpose: Free all memory allocated for the set
 * Time Complexity: O(n)
 */
void freeLinkedSet(LinkedSet *set) {
    Node *current = set->head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    set->head = NULL;
    set->size = 0;
}

/*
 * Demonstration of linked list operations
 */
void demonstrateLinkedList() {
    printf("=================================================\n");
    printf("     ORDERED LINKED LIST SET OPERATIONS         \n");
    printf("=================================================\n\n");
    
    LinkedSet A, B;
    initLinkedSet(&A);
    initLinkedSet(&B);
    
    // Create Set A = {1, 2, 5, 7, 10}
    printf("Creating Set A:\n");
    int elementsA[] = {5, 1, 10, 2, 7};  // Insert in random order
    for (int i = 0; i < 5; i++) {
        insertSorted(&A, elementsA[i]);
    }
    displayLinkedSet(&A, "Set A");
    
    // Create Set B = {2, 3, 5, 8, 10, 12}
    printf("Creating Set B:\n");
    int elementsB[] = {10, 3, 2, 12, 5, 8};
    for (int i = 0; i < 6; i++) {
        insertSorted(&B, elementsB[i]);
    }
    displayLinkedSet(&B, "Set B");
    
    // Union
    printf("--- UNION (A ∪ B) ---\n");
    LinkedSet unionResult = linkedUnion(&A, &B);
    displayLinkedSet(&unionResult, "A ∪ B");
    
    // Intersection
    printf("--- INTERSECTION (A ∩ B) ---\n");
    LinkedSet intersectResult = linkedIntersection(&A, &B);
    displayLinkedSet(&intersectResult, "A ∩ B");
    
    // Difference
    printf("--- DIFFERENCE (A - B) ---\n");
    LinkedSet diffResult = linkedDifference(&A, &B);
    displayLinkedSet(&diffResult, "A - B");
    
    // Cleanup
    freeLinkedSet(&A);
    freeLinkedSet(&B);
    freeLinkedSet(&unionResult);
    freeLinkedSet(&intersectResult);
    freeLinkedSet(&diffResult);
}

/*
 * Main function
 */
int main() {
    printf("\n");
    demonstrateBitVector();
    printf("\n\n");
    demonstrateLinkedList();
    
    return 0;
}
```

---

## 🔍 Step-by-Step Tracing

### Example: Union of A = {1, 2, 5} and B = {2, 3, 4}

**Bit Vector Approach:**

```
Set A = {1, 2, 5}
Bits:  0 0 1 0 0 1 1 0
Index: 7 6 5 4 3 2 1 0

Set B = {2, 3, 4}
Bits:  0 0 0 1 1 1 0 0
Index: 7 6 5 4 3 2 1 0

Union (OR):
       0 0 1 1 1 1 1 0
Result: {1, 2, 3, 4, 5}
```

**Linked List Approach:**

```
A: 1 -> 2 -> 5 -> NULL
B: 2 -> 3 -> 4 -> NULL

Merge Process:
Step 1: Compare 1 and 2 → Add 1, advance A
  Result: 1 -> NULL
  
Step 2: Compare 2 and 2 → Add 2, advance both
  Result: 1 -> 2 -> NULL
  
Step 3: Compare 5 and 3 → Add 3, advance B
  Result: 1 -> 2 -> 3 -> NULL
  
Step 4: Compare 5 and 4 → Add 4, advance B
  Result: 1 -> 2 -> 3 -> 4 -> NULL
  
Step 5: B exhausted → Add 5
  Result: 1 -> 2 -> 3 -> 4 -> 5 -> NULL
```

---

## ⏱️ Time Complexity Analysis

### Comparison Table

| Operation          | Bit Vector | Linked List | Winner      |
|--------------------|------------|-------------|-------------|
| Insert             | O(1)       | O(n)        | Bit Vector  |
| Delete             | O(1)       | O(n)        | Bit Vector  |
| Search             | O(1)       | O(n)        | Bit Vector  |
| Union              | O(1)       | O(m+n)      | Bit Vector  |
| Intersection       | O(1)       | O(m+n)      | Bit Vector  |
| Difference         | O(1)       | O(m+n)      | Bit Vector  |
| Display            | O(u)       | O(n)        | Linked List |
| Space (n elements) | O(u)       | O(n)        | Linked List |

**Where:**
- n = number of elements in set
- m = number of elements in other set
- u = universe size

### Space Complexity Analysis

**Bit Vector:**
- Fixed space: 8 bytes (64-bit integer) regardless of actual elements
- Best for: Dense sets, small universe
- Worst case: Sparse sets in large universe

**Linked List:**
- Dynamic space: 16 bytes per element (8 for data + 8 for pointer)
- Best for: Sparse sets, large universe
- Worst case: Dense sets, many elements

### Trade-off Example

```
Universe size: 1000
Number of elements: 5

Bit Vector: 128 bytes (1000 bits / 8)
Linked List: 80 bytes (5 nodes × 16 bytes)
Winner: Linked List

Number of elements: 800

Bit Vector: 128 bytes
Linked List: 12,800 bytes (800 × 16)
Winner: Bit Vector
```

---

## 🎓 Practice Problems

### Level 1: Basic

1. Implement set equality check for both representations
2. Find cardinality of a set
3. Check if set is empty
4. Clear all elements from a set

### Level 2: Intermediate

5. Implement power set generation (all subsets)
6. Find complement of a set
7. Check if two sets are disjoint
8. Implement Cartesian product

### Level 3: Advanced

9. Convert between bit vector and linked list representations
10. Implement set operations for universe > 64 (multiple bit vectors)
11. Optimize memory for sparse bit sets
12. Implement lazy evaluation for set operations

### Level 4: Challenge

13. Design hybrid implementation combining both approaches
14. Implement compressed bit vectors for very large sparse sets
15. Multi-set operations (allow duplicates with counts)
16. Persistent sets with version control

---

## ✅ Knowledge Check Points

1. **Q**: When is bit vector more efficient than linked list?
   **A**: For dense sets with small universe, and when frequent set operations are needed.

2. **Q**: Why maintain sorted order in linked list?
   **A**: Enables O(m+n) merge-based operations instead of O(m×n) nested loops.

3. **Q**: How does XOR compute symmetric difference?
   **A**: XOR gives 1 when bits differ (element in one set but not both).

4. **Q**: What's the maximum universe size for single bit vector?
   **A**: 64 with unsigned long long; extendable with arrays of integers.

5. **Q**: Can we use bit vector for negative numbers?
   **A**: Not directly; need offset mapping or separate handling.

---

## 📖 Test Cases

```c
/* Test Case 1: Disjoint sets */
A = {1, 2, 3}
B = {4, 5, 6}
A ∪ B = {1, 2, 3, 4, 5, 6}
A ∩ B = {}
A - B = {1, 2, 3}

/* Test Case 2: Overlapping sets */
A = {1, 2, 5, 7, 10}
B = {2, 3, 5, 8, 10, 12}
A ∪ B = {1, 2, 3, 5, 7, 8, 10, 12}
A ∩ B = {2, 5, 10}
A - B = {1, 7}

/* Test Case 3: Subset */
A = {2, 5}
B = {1, 2, 3, 5, 7}
A ⊆ B = true
A ∪ B = {1, 2, 3, 5, 7}
A ∩ B = {2, 5}

/* Test Case 4: Equal sets */
A = {1, 2, 3}
B = {1, 2, 3}
A ∪ B = {1, 2, 3}
A ∩ B = {1, 2, 3}
A - B = {}

/* Test Case 5: Empty set */
A = {}
B = {1, 2, 3}
A ∪ B = {1, 2, 3}
A ∩ B = {}
A - B = {}
```

---

## 🎯 Applications

### Academic Applications

1. **Course Prerequisites**: Intersection finds common prerequisites
2. **Student Enrollments**: Union merges class rosters
3. **Skill Assessment**: Difference identifies missing competencies

### Industry Applications

1. **Database Queries**: Set operations on query results
2. **Access Control**: Permission intersection for security
3. **Network Routing**: Path computation using graph sets
4. **Data Mining**: Finding patterns in transaction sets

---

## 📚 References

1. **Set Theory**: "Discrete Mathematics" by Kenneth Rosen
2. **Bit Manipulation**: "Hacker's Delight" by Henry S. Warren
3. **Data Structures**: "Introduction to Algorithms" by CLRS
4. **Online**: GeeksforGeeks - Set Data Structure

---

## 🏆 Interview Questions

1. How would you implement sets for universe size > 64?
2. Design a set structure that optimizes for your application
3. Implement Bloom filters for probabilistic set membership
4. Compare hash sets vs bit vectors vs linked lists
5. How to handle very large sets that don't fit in memory?

---

## 📝 Lab Exercise Checklist

- [ ] Implement basic bit operations
- [ ] Understand bit manipulation (AND, OR, XOR, NOT)
- [ ] Implement sorted linked list insertion
- [ ] Trace set operations manually
- [ ] Test both implementations
- [ ] Compare time complexities
- [ ] Measure actual performance
- [ ] Handle edge cases (empty sets, disjoint sets)
- [ ] Implement all set operations
- [ ] Create comprehensive test suite

---

**Happy Coding! 🚀**

*"In sets, as in life, membership matters - and bit vectors know it best!"*
