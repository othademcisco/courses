# Linked Lists - Data Structures in C

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Real-Life Analogies](#real-life-analogies)
3. [Types of Linked Lists](#types-of-linked-lists)
4. [Memory Representation](#memory-representation)
5. [Time Complexity Analysis](#time-complexity-analysis)
6. [Implementation in C](#implementation-in-c)
7. [Algorithm Flowcharts](#algorithm-flowcharts)
8. [Step-by-Step Tracing](#step-by-step-tracing)
9. [Memory Tips & Mnemonics](#memory-tips--mnemonics)
10. [Practice Problems](#practice-problems)
11. [Knowledge Checkpoints](#knowledge-checkpoints)
12. [References](#references)

---

## Introduction

A **Linked List** is a linear data structure where elements are stored in nodes. Each node contains data and a pointer/reference to the next node in the sequence.

### Key Characteristics

- **Dynamic Size**: Can grow or shrink at runtime
- **Non-Contiguous Memory**: Nodes scattered in memory
- **Sequential Access**: Must traverse from head
- **No Wasted Space**: Allocate only what's needed
- **Efficient Insertion/Deletion**: O(1) at known positions

---

## Real-Life Analogies

### 🎓 Student Life Example: Treasure Hunt

Imagine a campus treasure hunt with clues:

- **Node**: Each clue location
- **Data**: The clue message
- **Next Pointer**: "Go to the library" (points to next location)
- **Head**: Starting point (first clue)
- **NULL**: Final clue says "TREASURE HERE!"
- You must follow clues sequentially, can't jump to the middle

### 💼 Employee Life Example: Email Thread

Email conversation chain:

- **Node**: Each email in the thread
- **Data**: Email content
- **Next Pointer**: "Reply to this email" link
- **Head**: Original email that started the thread
- **Traversal**: Reading emails from first to last
- Can insert reply anywhere in the chain

### 📚 Other Real-World Examples

1. **Music Playlist**: Songs linked in sequence, next button
2. **Train Coaches**: Each coach connected to next
3. **Blockchain**: Each block points to the next
4. **Browser History**: Back/Forward navigation
5. **Undo/Redo**: Chain of operations

---

## Types of Linked Lists

### 1. Singly Linked List

Each node has data and pointer to next node.

```text
HEAD → [10|●] → [20|●] → [30|●] → [40|NULL]
       data next
```

### 2. Doubly Linked List

Each node has data, pointer to next AND previous node.

```text
NULL ← [●|10|●] ↔ [●|20|●] ↔ [●|30|●] → NULL
      prev data next
```

### 3. Circular Linked List

Last node points back to first node (forms a circle).

```text
       ┌─────────────────────┐
       ↓                     │
HEAD → [10|●] → [20|●] → [30|●]
```

### 4. Circular Doubly Linked List

Doubly linked with circular connection.

```text
       ┌──────────────────────────┐
       ↓                          │
     [●|10|●] ↔ [●|20|●] ↔ [●|30|●]
     │                          ↑
     └──────────────────────────┘
```

---

## Memory Representation

### Singly Linked List in Memory

```text
Node Structure:
┌──────────┬──────────┐
│   data   │   next   │
└──────────┴──────────┘

Memory Layout:
Address    Data    Next
1000:     [10]  →  2500
2500:     [20]  →  3100
3100:     [30]  →  NULL

HEAD = 1000

Note: Nodes are NOT contiguous!
```

### Array vs Linked List Memory

```text
Array: [10][20][30][40]
       Contiguous block

Linked List:
[10]→   ...memory...   [20]→   ...   [30]→   [40]→NULL
 ↑                      ↑            ↑        ↑
1000                   3500         2000     4100

Scattered across memory
```

---

## Time Complexity Analysis

| Operation | Singly LL | Doubly LL | Array |
|-----------|-----------|-----------|-------|
| **Access** | O(n) | O(n) | O(1) |
| **Search** | O(n) | O(n) | O(n) |
| **Insert at Head** | O(1) | O(1) | O(n) |
| **Insert at Tail** | O(n)* | O(1)** | O(1) |
| **Insert at Middle** | O(n) | O(n) | O(n) |
| **Delete at Head** | O(1) | O(1) | O(n) |
| **Delete at Tail** | O(n) | O(1)** | O(1) |
| **Delete at Middle** | O(n) | O(n) | O(n) |
| **Space** | O(n) + ptrs | O(n) + 2×ptrs | O(n) |

*O(1) with tail pointer  
**With tail pointer

---

## Implementation in C

### 1. Singly Linked List - Basic Structure

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/**
 * Node structure for singly linked list
 */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

/**
 * Create a new node
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

/**
 * Insert at beginning
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
Node* insertAtHead(Node *head, int data) {
    Node *newNode = createNode(data);
    if (newNode == NULL) return head;
    
    newNode->next = head;  // Point new node to current head
    return newNode;        // New node becomes head
}

/**
 * Insert at end
 * Time Complexity: O(n) - Must traverse to end
 * Space Complexity: O(1)
 */
Node* insertAtTail(Node *head, int data) {
    Node *newNode = createNode(data);
    if (newNode == NULL) return head;
    
    // If list is empty, new node becomes head
    if (head == NULL) {
        return newNode;
    }
    
    // Traverse to last node
    Node *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    
    // Link last node to new node
    current->next = newNode;
    return head;
}

/**
 * Insert at end (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
Node* insertAtTailRecursive(Node *head, int data) {
    // Base case: empty list or reached end
    if (head == NULL) {
        return createNode(data);
    }
    
    // Recursive call for next node
    head->next = insertAtTailRecursive(head->next, data);
    return head;
}

/**
 * Insert at specific position (0-indexed)
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
Node* insertAtPosition(Node *head, int data, int position) {
    // Insert at head if position is 0
    if (position == 0) {
        return insertAtHead(head, data);
    }
    
    Node *newNode = createNode(data);
    if (newNode == NULL) return head;
    
    // Traverse to position-1
    Node *current = head;
    for (int i = 0; i < position - 1 && current != NULL; i++) {
        current = current->next;
    }
    
    // If position is out of bounds
    if (current == NULL) {
        printf("Position out of bounds\n");
        free(newNode);
        return head;
    }
    
    // Insert node
    newNode->next = current->next;
    current->next = newNode;
    
    return head;
}

/**
 * Insert at specific position (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
Node* insertAtPositionRecursive(Node *head, int data, int position) {
    // Base case: position is 0, insert here
    if (position == 0) {
        Node *newNode = createNode(data);
        newNode->next = head;
        return newNode;
    }
    
    // Base case: reached end before position
    if (head == NULL) {
        printf("Position out of bounds\n");
        return NULL;
    }
    
    // Recursive call for next node with position-1
    head->next = insertAtPositionRecursive(head->next, data, position - 1);
    return head;
}

/**
 * Delete first node
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
Node* deleteAtHead(Node *head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    
    Node *temp = head;
    head = head->next;  // Move head to next node
    free(temp);         // Free old head
    
    return head;
}

/**
 * Delete last node
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
Node* deleteAtTail(Node *head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    
    // If only one node
    if (head->next == NULL) {
        free(head);
        return NULL;
    }
    
    // Traverse to second-last node
    Node *current = head;
    while (current->next->next != NULL) {
        current = current->next;
    }
    
    // Delete last node
    free(current->next);
    current->next = NULL;
    
    return head;
}

/**
 * Delete last node (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
Node* deleteAtTailRecursive(Node *head) {
    // Base case: empty list
    if (head == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    
    // Base case: only one node (reached last)
    if (head->next == NULL) {
        free(head);
        return NULL;
    }
    
    // Base case: next is last node
    if (head->next->next == NULL) {
        free(head->next);
        head->next = NULL;
        return head;
    }
    
    // Recursive call for next node
    head->next = deleteAtTailRecursive(head->next);
    return head;
}

/**
 * Delete node with specific value
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
Node* deleteByValue(Node *head, int value) {
    if (head == NULL) {
        printf("List is empty!\n");
        return NULL;
    }
    
    // If head node contains the value
    if (head->data == value) {
        Node *temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    
    // Search for the value
    Node *current = head;
    while (current->next != NULL && current->next->data != value) {
        current = current->next;
    }
    
    // If value not found
    if (current->next == NULL) {
        printf("Value %d not found!\n", value);
        return head;
    }
    
    // Delete node
    Node *temp = current->next;
    current->next = current->next->next;
    free(temp);
    
    return head;
}

/**
 * Delete node by value (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
Node* deleteByValueRecursive(Node *head, int value) {
    // Base case: empty list
    if (head == NULL) {
        printf("Value %d not found!\n", value);
        return NULL;
    }
    
    // Base case: found the value at current node
    if (head->data == value) {
        Node *temp = head->next;
        free(head);
        return temp;
    }
    
    // Recursive call for next node
    head->next = deleteByValueRecursive(head->next, value);
    return head;
}

/**
 * Search for a value
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
bool search(Node *head, int value) {
    Node *current = head;
    while (current != NULL) {
        if (current->data == value) {
            return true;
        }
        current = current->next;
    }
    return false;
}

/**
 * Search for a value (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
bool searchRecursive(Node *head, int value) {
    // Base case: reached end, not found
    if (head == NULL) {
        return false;
    }
    
    // Base case: found the value
    if (head->data == value) {
        return true;
    }
    
    // Recursive call for next node
    return searchRecursive(head->next, value);
}

/**
 * Display list
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
void display(Node *head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    
    Node *current = head;
    printf("List: ");
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

/**
 * Display list (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
void displayRecursive(Node *head) {
    // Base case: reached end
    if (head == NULL) {
        printf("NULL\n");
        return;
    }
    
    // Print current node
    printf("%d -> ", head->data);
    
    // Recursive call for next node
    displayRecursive(head->next);
}

/**
 * Get list length
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
int getLength(Node *head) {
    int count = 0;
    Node *current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

/**
 * Get list length (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
int getLengthRecursive(Node *head) {
    // Base case: reached end
    if (head == NULL) {
        return 0;
    }
    
    // Count current node + count of remaining nodes
    return 1 + getLengthRecursive(head->next);
}

/**
 * Reverse linked list (iterative)
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
Node* reverse(Node *head) {
    Node *prev = NULL;
    Node *current = head;
    Node *next = NULL;
    
    while (current != NULL) {
        next = current->next;    // Save next node
        current->next = prev;    // Reverse link
        prev = current;          // Move prev forward
        current = next;          // Move current forward
    }
    
    return prev;  // New head
}

/**
 * Reverse linked list (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
Node* reverseRecursive(Node *head) {
    // Base case: empty or single node
    if (head == NULL || head->next == NULL) {
        return head;
    }
    
    // Recursively reverse rest of the list
    Node *newHead = reverseRecursive(head->next);
    
    // Make next node point back to current
    head->next->next = head;
    head->next = NULL;
    
    return newHead;
}

/**
 * Free entire list
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
void freeList(Node *head) {
    Node *current = head;
    Node *next;
    
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

/**
 * Free entire list (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
void freeListRecursive(Node *head) {
    // Base case: reached end
    if (head == NULL) {
        return;
    }
    
    // Recursively free rest of the list
    freeListRecursive(head->next);
    
    // Free current node
    free(head);
}

/**
 * Print list in reverse order (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 * Note: This prints in reverse without modifying the list
 */
void printReverse(Node *head) {
    // Base case: reached end
    if (head == NULL) {
        return;
    }
    
    // Recursively go to end
    printReverse(head->next);
    
    // Print while backtracking
    printf("%d -> ", head->data);
}

/**
 * Find maximum value (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
int findMaxRecursive(Node *head) {
    // Base case: empty list
    if (head == NULL) {
        printf("List is empty!\n");
        return -1;  // or INT_MIN
    }
    
    // Base case: last node
    if (head->next == NULL) {
        return head->data;
    }
    
    // Get max from rest of list
    int maxRest = findMaxRecursive(head->next);
    
    // Return max of current and rest
    return (head->data > maxRest) ? head->data : maxRest;
}

/**
 * Find minimum value (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
int findMinRecursive(Node *head) {
    // Base case: empty list
    if (head == NULL) {
        printf("List is empty!\n");
        return -1;  // or INT_MAX
    }
    
    // Base case: last node
    if (head->next == NULL) {
        return head->data;
    }
    
    // Get min from rest of list
    int minRest = findMinRecursive(head->next);
    
    // Return min of current and rest
    return (head->data < minRest) ? head->data : minRest;
}

/**
 * Calculate sum of all nodes (Recursive)
 * Time Complexity: O(n)
 * Space Complexity: O(n) - Recursion stack
 */
int sumRecursive(Node *head) {
    // Base case: reached end
    if (head == NULL) {
        return 0;
    }
    
    // Sum current node + sum of rest
    return head->data + sumRecursive(head->next);
}

int main() {
    Node *head = NULL;
    
    printf("=== Singly Linked List Demo ===\n\n");
    
    // Insert operations
    head = insertAtHead(head, 30);
    head = insertAtHead(head, 20);
    head = insertAtHead(head, 10);
    display(head);
    
    head = insertAtTail(head, 40);
    head = insertAtTail(head, 50);
    display(head);
    
    head = insertAtPosition(head, 25, 2);
    display(head);
    
    printf("Length: %d\n", getLength(head));
    printf("Length (Recursive): %d\n\n", getLengthRecursive(head));
    
    // Search
    int searchValue = 25;
    printf("Search %d: %s\n", searchValue, 
           search(head, searchValue) ? "Found" : "Not Found");
    printf("Search %d (Recursive): %s\n\n", searchValue, 
           searchRecursive(head, searchValue) ? "Found" : "Not Found");
    
    // Display recursive
    printf("Display (Recursive): ");
    displayRecursive(head);
    
    // Find max and min
    printf("Max value: %d\n", findMaxRecursive(head));
    printf("Min value: %d\n", findMinRecursive(head));
    printf("Sum: %d\n\n", sumRecursive(head));
    
    // Print in reverse
    printf("Print in reverse: ");
    printReverse(head);
    printf("NULL\n\n");
    
    // Delete operations
    head = deleteByValue(head, 25);
    display(head);
    
    head = deleteAtHead(head);
    display(head);
    
    head = deleteAtTail(head);
    display(head);
    
    // Reverse
    printf("\nReversing list (iterative)...\n");
    head = reverse(head);
    display(head);
    
    printf("\nReversing list (recursive)...\n");
    head = reverseRecursive(head);
    display(head);
    
    // Cleanup
    freeList(head);
    
    return 0;
}
```

### 2. Doubly Linked List

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/**
 * Node structure for doubly linked list
 */
typedef struct DNode {
    int data;
    struct DNode *prev;
    struct DNode *next;
} DNode;

/**
 * Create new node
 * Time Complexity: O(1)
 */
DNode* createNode(int data) {
    DNode *newNode = (DNode*)malloc(sizeof(DNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

/**
 * Insert at head
 * Time Complexity: O(1)
 */
DNode* insertAtHead(DNode *head, int data) {
    DNode *newNode = createNode(data);
    if (newNode == NULL) return head;
    
    if (head != NULL) {
        head->prev = newNode;
    }
    newNode->next = head;
    
    return newNode;
}

/**
 * Insert at tail
 * Time Complexity: O(n) without tail pointer
 */
DNode* insertAtTail(DNode *head, int data) {
    DNode *newNode = createNode(data);
    if (newNode == NULL) return head;
    
    if (head == NULL) {
        return newNode;
    }
    
    // Traverse to end
    DNode *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    
    // Link nodes
    current->next = newNode;
    newNode->prev = current;
    
    return head;
}

/**
 * Delete node by value
 * Time Complexity: O(n)
 */
DNode* deleteByValue(DNode *head, int value) {
    if (head == NULL) return NULL;
    
    DNode *current = head;
    
    // Find the node
    while (current != NULL && current->data != value) {
        current = current->next;
    }
    
    // If not found
    if (current == NULL) {
        printf("Value not found!\n");
        return head;
    }
    
    // If deleting head
    if (current == head) {
        head = current->next;
        if (head != NULL) {
            head->prev = NULL;
        }
    } else {
        // Link previous node to next node
        current->prev->next = current->next;
        if (current->next != NULL) {
            current->next->prev = current->prev;
        }
    }
    
    free(current);
    return head;
}

/**
 * Display forward
 * Time Complexity: O(n)
 */
void displayForward(DNode *head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    
    printf("Forward: NULL <-> ");
    DNode *current = head;
    while (current != NULL) {
        printf("%d <-> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

/**
 * Display backward
 * Time Complexity: O(n)
 */
void displayBackward(DNode *head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    
    // Go to tail
    DNode *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    
    printf("Backward: NULL <-> ");
    while (current != NULL) {
        printf("%d <-> ", current->data);
        current = current->prev;
    }
    printf("NULL\n");
}

int main() {
    DNode *head = NULL;
    
    printf("=== Doubly Linked List Demo ===\n\n");
    
    head = insertAtHead(head, 30);
    head = insertAtHead(head, 20);
    head = insertAtHead(head, 10);
    head = insertAtTail(head, 40);
    head = insertAtTail(head, 50);
    
    displayForward(head);
    displayBackward(head);
    
    printf("\nDeleting 30...\n");
    head = deleteByValue(head, 30);
    displayForward(head);
    
    return 0;
}
```

### 3. Circular Linked List

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

/**
 * Create node
 */
Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

/**
 * Insert in circular list
 * Time Complexity: O(n)
 */
Node* insertCircular(Node *head, int data) {
    Node *newNode = createNode(data);
    
    // If list is empty
    if (head == NULL) {
        newNode->next = newNode;  // Point to itself
        return newNode;
    }
    
    // Traverse to last node
    Node *current = head;
    while (current->next != head) {
        current = current->next;
    }
    
    // Insert at end
    current->next = newNode;
    newNode->next = head;
    
    return head;
}

/**
 * Display circular list
 * Time Complexity: O(n)
 */
void displayCircular(Node *head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    
    Node *current = head;
    printf("Circular List: ");
    do {
        printf("%d -> ", current->data);
        current = current->next;
    } while (current != head);
    printf("(back to %d)\n", head->data);
}

int main() {
    Node *head = NULL;
    
    printf("=== Circular Linked List Demo ===\n\n");
    
    head = insertCircular(head, 10);
    head = insertCircular(head, 20);
    head = insertCircular(head, 30);
    head = insertCircular(head, 40);
    
    displayCircular(head);
    
    return 0;
}
```

### 4. Advanced Operations

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

/**
 * Find middle element (Floyd's Tortoise and Hare)
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
Node* findMiddle(Node *head) {
    if (head == NULL) return NULL;
    
    Node *slow = head;
    Node *fast = head;
    
    // Fast moves 2 steps, slow moves 1 step
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    
    return slow;  // Slow will be at middle
}

/**
 * Detect cycle in linked list
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
bool hasCycle(Node *head) {
    if (head == NULL) return false;
    
    Node *slow = head;
    Node *fast = head;
    
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        
        if (slow == fast) {
            return true;  // Cycle detected
        }
    }
    
    return false;  // No cycle
}

/**
 * Remove duplicates from sorted list
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
Node* removeDuplicates(Node *head) {
    if (head == NULL) return NULL;
    
    Node *current = head;
    
    while (current != NULL && current->next != NULL) {
        if (current->data == current->next->data) {
            Node *temp = current->next;
            current->next = current->next->next;
            free(temp);
        } else {
            current = current->next;
        }
    }
    
    return head;
}

/**
 * Reverse in groups of k
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
Node* reverseKGroup(Node *head, int k) {
    Node *current = head;
    Node *next = NULL;
    Node *prev = NULL;
    int count = 0;
    
    // Reverse first k nodes
    while (current != NULL && count < k) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
        count++;
    }
    
    // Recursively reverse next k nodes
    if (next != NULL) {
        head->next = reverseKGroup(next, k);
    }
    
    return prev;
}

/**
 * Merge two sorted lists
 * Time Complexity: O(n + m)
 * Space Complexity: O(1)
 */
Node* mergeSorted(Node *l1, Node *l2) {
    if (l1 == NULL) return l2;
    if (l2 == NULL) return l1;
    
    Node *result = NULL;
    
    if (l1->data <= l2->data) {
        result = l1;
        result->next = mergeSorted(l1->next, l2);
    } else {
        result = l2;
        result->next = mergeSorted(l1, l2->next);
    }
    
    return result;
}

/**
 * Find nth node from end
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */
Node* nthFromEnd(Node *head, int n) {
    Node *fast = head;
    Node *slow = head;
    
    // Move fast n steps ahead
    for (int i = 0; i < n; i++) {
        if (fast == NULL) return NULL;
        fast = fast->next;
    }
    
    // Move both until fast reaches end
    while (fast != NULL) {
        slow = slow->next;
        fast = fast->next;
    }
    
    return slow;
}

void display(Node *head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    // Create test list
    Node *head = createNode(10);
    head->next = createNode(20);
    head->next->next = createNode(30);
    head->next->next->next = createNode(40);
    head->next->next->next->next = createNode(50);
    
    printf("Original list: ");
    display(head);
    
    // Find middle
    Node *mid = findMiddle(head);
    printf("Middle element: %d\n\n", mid->data);
    
    // Find nth from end
    Node *nth = nthFromEnd(head, 2);
    printf("2nd from end: %d\n", nth->data);
    
    return 0;
}
```

---

## Algorithm Flowcharts

### Insert at Head

```mermaid
flowchart TD
    Start([Start]) --> Create[Create new node]
    Create --> Point[newNode->next = head]
    Point --> Update[head = newNode]
    Update --> End([End])
```

### Delete by Value

```mermaid
flowchart TD
    Start([Start]) --> Empty{List Empty?}
    Empty -->|Yes| ReturnNull[Return NULL]
    Empty -->|No| HeadCheck{head->data == value?}
    HeadCheck -->|Yes| DelHead[Delete head<br/>head = head->next]
    HeadCheck -->|No| Traverse[Traverse to find value]
    Traverse --> Found{Value found?}
    Found -->|No| NotFound[Print Not Found]
    Found -->|Yes| Unlink[prev->next = current->next]
    Unlink --> Free[Free current node]
    DelHead --> Free
    Free --> ReturnHead[Return head]
    NotFound --> ReturnHead
    ReturnNull --> End([End])
    ReturnHead --> End
```

### Reverse Linked List

```mermaid
flowchart TD
    Start([Start]) --> Init[prev = NULL<br/>current = head]
    Init --> Loop{current != NULL?}
    Loop -->|No| Return[Return prev]
    Loop -->|Yes| Save[next = current->next]
    Save --> Reverse[current->next = prev]
    Reverse --> MovePrev[prev = current]
    MovePrev --> MoveCurr[current = next]
    MoveCurr --> Loop
    Return --> End([End])
```

---

## Step-by-Step Tracing

### Example: Reverse Linked List

**Original**: 10 → 20 → 30 → NULL

| Step | prev | current | next | Action | Result |
|------|------|---------|------|--------|--------|
| 0 | NULL | 10 | - | Initialize | - |
| 1 | NULL | 10 | 20 | Save next | - |
| 2 | NULL | 10 | 20 | Reverse link | 10 → NULL |
| 3 | 10 | 10 | 20 | Move prev | - |
| 4 | 10 | 20 | 20 | Move current | - |
| 5 | 10 | 20 | 30 | Save next | - |
| 6 | 10 | 20 | 30 | Reverse link | 20 → 10 |
| 7 | 20 | 20 | 30 | Move prev | - |
| 8 | 20 | 30 | 30 | Move current | - |
| 9 | 20 | 30 | NULL | Save next | - |
| 10 | 20 | 30 | NULL | Reverse link | 30 → 20 |
| 11 | 30 | 30 | NULL | Move prev | - |
| 12 | 30 | NULL | NULL | Move current | - |
| End | 30 | NULL | - | Return prev | 30 → 20 → 10 → NULL |

---

## Memory Tips & Mnemonics

### 🧠 Linked List Basics: "NODES"

- **N**on-contiguous memory
- **O**ne-way (singly) or two-way (doubly)
- **D**ynamic size
- **E**fficient insertion/deletion
- **S**equential access only

### 📚 Reverse Algorithm: "SRP"

- **S**ave next
- **R**everse current's pointer
- **P**roceed to next (move pointers)

### 🔧 Two Pointer Technique: "FAST"

- **F**ind middle: fast 2×, slow 1×
- **A**void cycle: fast catches slow
- **S**plit list: slow at middle
- **T**ail detection: fast reaches NULL

### 💡 When to Use Linked List: "FIDEL"

- **F**requent insertions/deletions
- **I**ndetermine size
- **D**ynamic memory needed
- **E**fficient at ends
- **L**imited random access OK

---

## Practice Problems

### Level 1: Beginner

1. **Implement all basic operations**
2. **Find length (iterative and recursive)**
3. **Print in reverse (without reversing list)**
4. **Check if list is palindrome**

### Level 2: Intermediate

5. **Remove nth node from end**
6. **Detect and remove loop**
7. **Merge two sorted lists**
8. **Intersection point of two lists**

### Level 3: Advanced

9. **Clone list with random pointer**
10. **Flatten multilevel doubly linked list**
11. **LRU Cache using linked list**
12. **Reverse in groups of k**

---

## Knowledge Checkpoints

### ✅ Checkpoint 1

- [ ] Can you explain why linked lists use scattered memory?
- [ ] What's the advantage of dynamic size?
- [ ] Why is random access O(n)?

### ✅ Checkpoint 2

- [ ] Can you implement all operations from scratch?
- [ ] Can you trace reversal step-by-step?
- [ ] When to use singly vs doubly?

---

## References

### 📚 Books

1. **"Data Structures Using C"** - Reema Thareja
2. **"Introduction to Algorithms"** - CLRS

### 🌐 Online

- GeeksforGeeks: Linked List
- Visualgo: Linked List Visualization
- LeetCode: Linked List Problems

---

**Previous**: [← Queues](03_Queues.md) | **Next**: [Pointers →](05_Pointers.md)

*📌 Master the two-pointer technique—it's the key to solving 80% of linked list problems!*
