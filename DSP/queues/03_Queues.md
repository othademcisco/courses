# Queues - Data Structures in C

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Real-Life Analogies](#real-life-analogies)
3. [Types of Queues](#types-of-queues)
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

A **Queue** is a linear data structure that follows the **FIFO (First In, First Out)** principle. The element inserted first is the first one to be removed.

### Key Characteristics

- **FIFO**: First In, First Out
- **Two Main Operations**: Enqueue (insert at rear) and Dequeue (remove from front)
- **Two Pointers**: Front and Rear
- **Fixed or Dynamic Size**: Can be implemented using arrays or linked lists
- **Applications**: CPU scheduling, printer queues, breadth-first search

---

## Real-Life Analogies

### 🎓 Student Life Example: Cafeteria Line

Imagine students waiting in line at the college cafeteria:

- **Enqueue**: New student joins the end of the line
- **Dequeue**: First student in line gets served and leaves
- **Front**: Student at the counter (being served)
- **Rear**: Last student in line
- Fair system: First come, first served!

### 💼 Employee Life Example: Print Queue

Office printer queue system:

- **Enqueue**: Employee sends document to print queue
- **Dequeue**: Printer finishes current job and removes it from queue
- **Front**: Document currently being printed
- **Rear**: Most recently submitted print job
- Jobs processed in order they were submitted

### 📚 Other Real-World Examples

1. **Customer service** - First caller gets served first
2. **Airport check-in** - First in line checks in first
3. **Operating system** - Process scheduling (FCFS)
4. **Ticketing systems** - First to book gets the seat
5. **BFS algorithm** - Level-by-level tree traversal

---

## Types of Queues

### 1. Simple Queue (Linear Queue)

Standard FIFO queue with front and rear pointers.

```text
Front → [10][20][30][40] ← Rear
```

### 2. Circular Queue

Last position connects back to first position, eliminating wasted space.

```text
        [20][30]
       /        \
    [10]        [40]
       \        /
        [ 0][ 0]
         ↑    ↑
       Front Rear
```

### 3. Priority Queue

Elements have priorities; higher priority elements are dequeued first.

```text
Priority 1 (High): [Task A]
Priority 2 (Med):  [Task B][Task C]
Priority 3 (Low):  [Task D][Task E][Task F]
```

### 4. Double-Ended Queue (Deque)

Insertion and deletion possible at both ends.

```text
← [10][20][30][40] →
  Both ends allow insert/delete
```

---

## Memory Representation

### Simple Queue (Array-Based)

```text
Queue with capacity 5, front = 0, rear = 2

┌─────┬─────┬─────┬─────┬─────┐
│ 10  │ 20  │ 30  │     │     │
└─────┴─────┴─────┴─────┴─────┘
  [0]   [1]   [2]   [3]   [4]
  ↑           ↑
Front        Rear

Enqueue 40: rear++, arr[3] = 40
Dequeue:    value = arr[0], front++
```

### Circular Queue (Array-Based)

```text
Circular Queue: capacity = 5

┌─────┬─────┬─────┬─────┬─────┐
│ 40  │ 50  │     │     │ 30  │
└─────┴─────┴─────┴─────┴─────┘
  [0]   [1]   [2]   [3]   [4]
  ↑                       ↑
Rear                    Front

Next position: (rear + 1) % capacity
```

### Linked List-Based Queue

```text
Front                           Rear
  ↓                               ↓
┌────┐    ┌────┐    ┌────┐    ┌────┐
│ 10 │ -> │ 20 │ -> │ 30 │ -> │ 40 │ -> NULL
└────┘    └────┘    └────┘    └────┘

Enqueue: Insert at rear
Dequeue: Delete from front
```

---

## Time Complexity Analysis

| Operation | Array (Simple) | Array (Circular) | Linked List |
|-----------|---------------|------------------|-------------|
| **Enqueue** | O(1) | O(1) | O(1) |
| **Dequeue** | O(1)* | O(1) | O(1) |
| **Front/Peek** | O(1) | O(1) | O(1) |
| **isEmpty** | O(1) | O(1) | O(1) |
| **isFull** | O(1) | O(1) | N/A |
| **Size** | O(1) | O(1) | O(1) |
| **Space** | O(n) fixed | O(n) fixed | O(n) dynamic |

*Simple queue may waste space; circular queue is preferred

---

## Implementation in C

### 1. Simple Queue Using Array

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

/**
 * Simple Queue structure
 */
typedef struct {
    int arr[MAX_SIZE];
    int front;
    int rear;
    int size;
} Queue;

/**
 * Initialize queue
 * Time Complexity: O(1)
 */
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

/**
 * Check if queue is empty
 * Time Complexity: O(1)
 */
bool isEmpty(Queue *q) {
    return q->size == 0;
}

/**
 * Check if queue is full
 * Time Complexity: O(1)
 */
bool isFull(Queue *q) {
    return q->size == MAX_SIZE;
}

/**
 * Enqueue - Add element to rear
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
bool enqueue(Queue *q, int value) {
    // Check if queue is full
    if (isFull(q)) {
        printf("Queue Overflow! Cannot enqueue %d\n", value);
        return false;
    }
    
    // Increment rear and add element
    q->rear++;
    q->arr[q->rear] = value;
    q->size++;
    
    printf("Enqueued %d\n", value);
    return true;
}

/**
 * Dequeue - Remove element from front
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
int dequeue(Queue *q) {
    // Check if queue is empty
    if (isEmpty(q)) {
        printf("Queue Underflow! Cannot dequeue\n");
        return -1;
    }
    
    // Get front element
    int value = q->arr[q->front];
    q->front++;
    q->size--;
    
    // Reset queue when empty
    if (isEmpty(q)) {
        q->front = 0;
        q->rear = -1;
    }
    
    printf("Dequeued %d\n", value);
    return value;
}

/**
 * Peek at front element
 * Time Complexity: O(1)
 */
int peek(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return -1;
    }
    return q->arr[q->front];
}

/**
 * Display queue elements
 * Time Complexity: O(n)
 */
void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return;
    }
    
    printf("Queue (front to rear): ");
    for (int i = q->front; i <= q->rear; i++) {
        printf("%d ", q->arr[i]);
    }
    printf("\n");
}

/**
 * Get queue size
 * Time Complexity: O(1)
 */
int getSize(Queue *q) {
    return q->size;
}

int main() {
    Queue q;
    initQueue(&q);
    
    printf("=== Student Registration Queue ===\n\n");
    
    // Students arrive for registration
    enqueue(&q, 101);  // Student ID 101
    enqueue(&q, 102);
    enqueue(&q, 103);
    enqueue(&q, 104);
    
    display(&q);
    printf("Queue size: %d\n", getSize(&q));
    printf("Front student: %d\n\n", peek(&q));
    
    // Process registrations (FIFO)
    printf("Processing registrations:\n");
    dequeue(&q);
    dequeue(&q);
    
    display(&q);
    
    // More students arrive
    enqueue(&q, 105);
    enqueue(&q, 106);
    
    display(&q);
    
    return 0;
}
```

### 2. Circular Queue Using Array

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 5

/**
 * Circular Queue structure
 */
typedef struct {
    int arr[MAX_SIZE];
    int front;
    int rear;
    int size;
} CircularQueue;

/**
 * Initialize circular queue
 * Time Complexity: O(1)
 */
void initQueue(CircularQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

/**
 * Check if queue is empty
 * Time Complexity: O(1)
 */
bool isEmpty(CircularQueue *q) {
    return q->size == 0;
}

/**
 * Check if queue is full
 * Time Complexity: O(1)
 */
bool isFull(CircularQueue *q) {
    return q->size == MAX_SIZE;
}

/**
 * Enqueue - Add element to circular queue
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
bool enqueue(CircularQueue *q, int value) {
    // Check if queue is full
    if (isFull(q)) {
        printf("Queue is full! Cannot enqueue %d\n", value);
        return false;
    }
    
    // Circular increment: (rear + 1) % MAX_SIZE
    q->rear = (q->rear + 1) % MAX_SIZE;
    q->arr[q->rear] = value;
    q->size++;
    
    printf("Enqueued %d at position %d\n", value, q->rear);
    return true;
}

/**
 * Dequeue - Remove element from circular queue
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
int dequeue(CircularQueue *q) {
    // Check if queue is empty
    if (isEmpty(q)) {
        printf("Queue is empty! Cannot dequeue\n");
        return -1;
    }
    
    // Get front element
    int value = q->arr[q->front];
    
    // Circular increment: (front + 1) % MAX_SIZE
    q->front = (q->front + 1) % MAX_SIZE;
    q->size--;
    
    printf("Dequeued %d\n", value);
    return value;
}

/**
 * Peek at front element
 * Time Complexity: O(1)
 */
int peek(CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return -1;
    }
    return q->arr[q->front];
}

/**
 * Display circular queue
 * Time Complexity: O(n)
 */
void display(CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return;
    }
    
    printf("Circular Queue: ");
    int i = q->front;
    int count = 0;
    
    while (count < q->size) {
        printf("%d ", q->arr[i]);
        i = (i + 1) % MAX_SIZE;
        count++;
    }
    printf("\n");
}

int main() {
    CircularQueue q;
    initQueue(&q);
    
    printf("=== Circular Queue Demo ===\n\n");
    
    // Fill the queue
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    enqueue(&q, 40);
    enqueue(&q, 50);
    
    display(&q);
    
    // Try to add when full
    enqueue(&q, 60);
    
    // Remove some elements
    dequeue(&q);
    dequeue(&q);
    
    display(&q);
    
    // Now we can add (circular behavior)
    enqueue(&q, 60);
    enqueue(&q, 70);
    
    display(&q);
    
    return 0;
}
```

### 3. Queue Using Linked List

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/**
 * Node structure for linked list
 */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

/**
 * Queue structure with front and rear pointers
 */
typedef struct {
    Node *front;
    Node *rear;
    int size;
} Queue;

/**
 * Initialize queue
 * Time Complexity: O(1)
 */
void initQueue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}

/**
 * Check if queue is empty
 * Time Complexity: O(1)
 */
bool isEmpty(Queue *q) {
    return q->front == NULL;
}

/**
 * Enqueue - Add element at rear
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
bool enqueue(Queue *q, int value) {
    // Create new node
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return false;
    }
    
    newNode->data = value;
    newNode->next = NULL;
    
    // If queue is empty
    if (isEmpty(q)) {
        q->front = newNode;
        q->rear = newNode;
    } else {
        // Add at rear
        q->rear->next = newNode;
        q->rear = newNode;
    }
    
    q->size++;
    printf("Enqueued %d\n", value);
    return true;
}

/**
 * Dequeue - Remove element from front
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
int dequeue(Queue *q) {
    // Check if queue is empty
    if (isEmpty(q)) {
        printf("Queue is empty! Cannot dequeue\n");
        return -1;
    }
    
    // Save front node
    Node *temp = q->front;
    int value = temp->data;
    
    // Move front pointer
    q->front = q->front->next;
    
    // If queue becomes empty
    if (q->front == NULL) {
        q->rear = NULL;
    }
    
    // Free memory
    free(temp);
    q->size--;
    
    printf("Dequeued %d\n", value);
    return value;
}

/**
 * Peek at front element
 * Time Complexity: O(1)
 */
int peek(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return -1;
    }
    return q->front->data;
}

/**
 * Display queue
 * Time Complexity: O(n)
 */
void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return;
    }
    
    printf("Queue (front to rear): ");
    Node *current = q->front;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

/**
 * Get queue size
 * Time Complexity: O(1)
 */
int getSize(Queue *q) {
    return q->size;
}

/**
 * Clear entire queue
 * Time Complexity: O(n)
 */
void clearQueue(Queue *q) {
    while (!isEmpty(q)) {
        dequeue(q);
    }
    printf("Queue cleared!\n");
}

int main() {
    Queue q;
    initQueue(&q);
    
    printf("=== Ticket Booking Queue ===\n\n");
    
    // Customers arrive
    enqueue(&q, 201);  // Customer ID 201
    enqueue(&q, 202);
    enqueue(&q, 203);
    enqueue(&q, 204);
    
    display(&q);
    printf("Current size: %d\n", getSize(&q));
    printf("Next customer: %d\n\n", peek(&q));
    
    // Serve customers (FIFO)
    printf("Serving customers:\n");
    dequeue(&q);
    dequeue(&q);
    
    display(&q);
    
    // More customers arrive
    enqueue(&q, 205);
    enqueue(&q, 206);
    
    display(&q);
    
    clearQueue(&q);
    
    return 0;
}
```

### 4. Priority Queue (Simple Implementation)

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

/**
 * Element with priority
 */
typedef struct {
    int data;
    int priority;  // Lower number = higher priority
} Element;

/**
 * Priority Queue structure
 */
typedef struct {
    Element arr[MAX_SIZE];
    int size;
} PriorityQueue;

/**
 * Initialize priority queue
 * Time Complexity: O(1)
 */
void initQueue(PriorityQueue *pq) {
    pq->size = 0;
}

/**
 * Check if queue is empty
 * Time Complexity: O(1)
 */
bool isEmpty(PriorityQueue *pq) {
    return pq->size == 0;
}

/**
 * Check if queue is full
 * Time Complexity: O(1)
 */
bool isFull(PriorityQueue *pq) {
    return pq->size == MAX_SIZE;
}

/**
 * Enqueue with priority
 * Time Complexity: O(n) - Need to find correct position
 * Space Complexity: O(1)
 */
bool enqueue(PriorityQueue *pq, int value, int priority) {
    // Check if queue is full
    if (isFull(pq)) {
        printf("Priority Queue is full!\n");
        return false;
    }
    
    // Find correct position based on priority
    int i = pq->size - 1;
    
    // Shift elements with lower priority
    while (i >= 0 && pq->arr[i].priority > priority) {
        pq->arr[i + 1] = pq->arr[i];
        i--;
    }
    
    // Insert element
    pq->arr[i + 1].data = value;
    pq->arr[i + 1].priority = priority;
    pq->size++;
    
    printf("Enqueued %d with priority %d\n", value, priority);
    return true;
}

/**
 * Dequeue highest priority element
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 */
int dequeue(PriorityQueue *pq) {
    // Check if queue is empty
    if (isEmpty(pq)) {
        printf("Priority Queue is empty!\n");
        return -1;
    }
    
    // Remove element at index 0 (highest priority)
    int value = pq->arr[0].data;
    
    // Shift all elements left
    for (int i = 0; i < pq->size - 1; i++) {
        pq->arr[i] = pq->arr[i + 1];
    }
    
    pq->size--;
    printf("Dequeued %d\n", value);
    return value;
}

/**
 * Peek at highest priority element
 * Time Complexity: O(1)
 */
int peek(PriorityQueue *pq) {
    if (isEmpty(pq)) {
        printf("Priority Queue is empty!\n");
        return -1;
    }
    return pq->arr[0].data;
}

/**
 * Display priority queue
 * Time Complexity: O(n)
 */
void display(PriorityQueue *pq) {
    if (isEmpty(pq)) {
        printf("Priority Queue is empty!\n");
        return;
    }
    
    printf("Priority Queue (highest to lowest priority):\n");
    for (int i = 0; i < pq->size; i++) {
        printf("  Data: %d, Priority: %d\n", 
               pq->arr[i].data, pq->arr[i].priority);
    }
}

int main() {
    PriorityQueue pq;
    initQueue(&pq);
    
    printf("=== Hospital Emergency Queue ===\n");
    printf("Priority: 1=Critical, 2=Urgent, 3=Normal\n\n");
    
    // Patients arrive with different priorities
    enqueue(&pq, 101, 3);  // Normal case
    enqueue(&pq, 102, 1);  // Critical case
    enqueue(&pq, 103, 2);  // Urgent case
    enqueue(&pq, 104, 1);  // Critical case
    enqueue(&pq, 105, 3);  // Normal case
    
    printf("\n");
    display(&pq);
    
    printf("\nTreating patients (by priority):\n");
    dequeue(&pq);  // Should be patient 102 (first critical)
    dequeue(&pq);  // Should be patient 104 (second critical)
    dequeue(&pq);  // Should be patient 103 (urgent)
    
    printf("\n");
    display(&pq);
    
    return 0;
}
```

### 5. Deque (Double-Ended Queue)

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 10

/**
 * Deque structure
 */
typedef struct {
    int arr[MAX_SIZE];
    int front;
    int rear;
    int size;
} Deque;

/**
 * Initialize deque
 * Time Complexity: O(1)
 */
void initDeque(Deque *dq) {
    dq->front = -1;
    dq->rear = -1;
    dq->size = 0;
}

/**
 * Check if deque is empty
 * Time Complexity: O(1)
 */
bool isEmpty(Deque *dq) {
    return dq->size == 0;
}

/**
 * Check if deque is full
 * Time Complexity: O(1)
 */
bool isFull(Deque *dq) {
    return dq->size == MAX_SIZE;
}

/**
 * Insert at front
 * Time Complexity: O(1)
 */
bool insertFront(Deque *dq, int value) {
    if (isFull(dq)) {
        printf("Deque is full!\n");
        return false;
    }
    
    // If deque is empty
    if (isEmpty(dq)) {
        dq->front = 0;
        dq->rear = 0;
    } else {
        // Circular decrement
        dq->front = (dq->front - 1 + MAX_SIZE) % MAX_SIZE;
    }
    
    dq->arr[dq->front] = value;
    dq->size++;
    printf("Inserted %d at front\n", value);
    return true;
}

/**
 * Insert at rear
 * Time Complexity: O(1)
 */
bool insertRear(Deque *dq, int value) {
    if (isFull(dq)) {
        printf("Deque is full!\n");
        return false;
    }
    
    // If deque is empty
    if (isEmpty(dq)) {
        dq->front = 0;
        dq->rear = 0;
    } else {
        // Circular increment
        dq->rear = (dq->rear + 1) % MAX_SIZE;
    }
    
    dq->arr[dq->rear] = value;
    dq->size++;
    printf("Inserted %d at rear\n", value);
    return true;
}

/**
 * Delete from front
 * Time Complexity: O(1)
 */
int deleteFront(Deque *dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty!\n");
        return -1;
    }
    
    int value = dq->arr[dq->front];
    
    // If only one element
    if (dq->front == dq->rear) {
        dq->front = -1;
        dq->rear = -1;
    } else {
        // Circular increment
        dq->front = (dq->front + 1) % MAX_SIZE;
    }
    
    dq->size--;
    printf("Deleted %d from front\n", value);
    return value;
}

/**
 * Delete from rear
 * Time Complexity: O(1)
 */
int deleteRear(Deque *dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty!\n");
        return -1;
    }
    
    int value = dq->arr[dq->rear];
    
    // If only one element
    if (dq->front == dq->rear) {
        dq->front = -1;
        dq->rear = -1;
    } else {
        // Circular decrement
        dq->rear = (dq->rear - 1 + MAX_SIZE) % MAX_SIZE;
    }
    
    dq->size--;
    printf("Deleted %d from rear\n", value);
    return value;
}

/**
 * Get front element
 * Time Complexity: O(1)
 */
int getFront(Deque *dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty!\n");
        return -1;
    }
    return dq->arr[dq->front];
}

/**
 * Get rear element
 * Time Complexity: O(1)
 */
int getRear(Deque *dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty!\n");
        return -1;
    }
    return dq->arr[dq->rear];
}

/**
 * Display deque
 * Time Complexity: O(n)
 */
void display(Deque *dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty!\n");
        return;
    }
    
    printf("Deque: ");
    int i = dq->front;
    int count = 0;
    
    while (count < dq->size) {
        printf("%d ", dq->arr[i]);
        i = (i + 1) % MAX_SIZE;
        count++;
    }
    printf("\n");
}

int main() {
    Deque dq;
    initDeque(&dq);
    
    printf("=== Deque Operations Demo ===\n\n");
    
    // Insert at both ends
    insertRear(&dq, 10);
    insertRear(&dq, 20);
    insertFront(&dq, 5);
    insertFront(&dq, 1);
    insertRear(&dq, 30);
    
    display(&dq);
    printf("Front: %d, Rear: %d\n\n", getFront(&dq), getRear(&dq));
    
    // Delete from both ends
    deleteFront(&dq);
    deleteRear(&dq);
    
    display(&dq);
    
    return 0;
}
```

---

## Algorithm Flowcharts

### Enqueue Operation (Simple Queue)

```mermaid
flowchart TD
    Start([Start Enqueue]) --> CheckFull{Is Queue Full?}
    CheckFull -->|Yes| Overflow[Print Queue Overflow]
    CheckFull -->|No| Increment[rear++]
    Increment --> Insert["arr[rear] = value"]
    Insert --> IncSize[size++]
    IncSize --> Success[Return True]
    Overflow --> Fail[Return False]
    Success --> End([End])
    Fail --> End
```

### Dequeue Operation (Simple Queue)

```mermaid
flowchart TD
    Start([Start Dequeue]) --> CheckEmpty{Is Queue Empty?}
    CheckEmpty -->|Yes| Underflow[Print Queue Underflow<br/>Return -1]
    CheckEmpty -->|No| GetValue["value = arr[front]"]
    GetValue --> Increment[front++]
    Increment --> DecSize[size--]
    DecSize --> CheckReset{Queue Empty?}
    CheckReset -->|Yes| Reset[front = 0<br/>rear = -1]
    CheckReset -->|No| Return[Return value]
    Reset --> Return
    Underflow --> End([End])
    Return --> End
```

### Circular Queue Enqueue

```mermaid
flowchart TD
    Start([Start]) --> Full{Is Full?}
    Full -->|Yes| Error[Return False]
    Full -->|No| CalcRear[rear = rear + 1 % MAX_SIZE]
    CalcRear --> Insert["arr[rear] = value"]
    Insert --> IncSize[size++]
    IncSize --> Success[Return True]
    Error --> End([End])
    Success --> End
```

---

## Step-by-Step Tracing

### Example 1: Simple Queue Operations

**Operations**: Enqueue 10, Enqueue 20, Dequeue, Enqueue 30, Dequeue

| Step | Operation | front | rear | size | Queue State | Returned |
|------|-----------|-------|------|------|-------------|----------|
| 0 | Init | 0 | -1 | 0 | [] | - |
| 1 | Enqueue 10 | 0 | 0 | 1 | [10] | - |
| 2 | Enqueue 20 | 0 | 1 | 2 | [10, 20] | - |
| 3 | Dequeue | 1 | 1 | 1 | [_, 20] | 10 |
| 4 | Enqueue 30 | 1 | 2 | 2 | [_, 20, 30] | - |
| 5 | Dequeue | 2 | 2 | 1 | [_, _, 30] | 20 |

### Example 2: Circular Queue Operations

**Capacity**: 5  
**Operations**: Enqueue 5 times, Dequeue 2 times, Enqueue 2 more times

| Step | Operation | front | rear | size | Indices Used | Notes |
|------|-----------|-------|------|------|--------------|-------|
| 0 | Init | 0 | -1 | 0 | [] | Empty |
| 1-5 | Enqueue 10,20,30,40,50 | 0 | 4 | 5 | [0,1,2,3,4] | Full |
| 6 | Dequeue → 10 | 1 | 4 | 4 | [1,2,3,4] | - |
| 7 | Dequeue → 20 | 2 | 4 | 3 | [2,3,4] | - |
| 8 | Enqueue 60 | 2 | 0 | 4 | [0,2,3,4] | Wrapped! |
| 9 | Enqueue 70 | 2 | 1 | 5 | [0,1,2,3,4] | Full again |

**Circular wrapping**: rear = (4 + 1) % 5 = 0

### Example 3: Priority Queue Operations

**Elements**: (101,3), (102,1), (103,2), (104,1)

| Step | Operation | Queue State (data, priority) | Explanation |
|------|-----------|------------------------------|-------------|
| 1 | Enqueue(101,3) | [(101,3)] | First element |
| 2 | Enqueue(102,1) | [(102,1), (101,3)] | Higher priority, inserted at front |
| 3 | Enqueue(103,2) | [(102,1), (103,2), (101,3)] | Inserted in middle |
| 4 | Enqueue(104,1) | [(102,1), (104,1), (103,2), (101,3)] | Same priority as first |
| 5 | Dequeue | [(104,1), (103,2), (101,3)] | Removed 102 (highest priority) |

---

## Memory Tips & Mnemonics

### 🧠 FIFO Remember: "FIRST"

- **F**irst item added
- **I**s always removed first
- **R**ear for insertion
- **S**tart (front) for deletion
- **T**wo pointers needed

### 📚 Queue Operations: "EFPD"

- **E**nqueue - Add at rear
- **F**ront - View front element
- **P**eek - Same as Front
- **D**equeue - Remove from front

### 🔧 Queue Types: "SCPD"

- **S**imple - Basic FIFO
- **C**ircular - Space efficient
- **P**riority - Order by priority
- **D**eque - Both ends

### 🎯 Circular Queue Formula

**"REM helps wrap"** - Use **REM**ainder (modulo %)
- Next position: `(index + 1) % capacity`
- Previous position: `(index - 1 + capacity) % capacity`

### 💡 When to Use Which Queue

**"SCOPED"**

- **S**imple: Fixed operations, predictable size
- **C**ircular: Reuse space, continuous operations
- **O**rdered (Priority): Task scheduling
- **P**riority: Emergency systems
- **E**nds (Deque): Undo/Redo, sliding window
- **D**ynamic: Unknown size → Use Linked List

---

## Practice Problems

### Level 1: Beginner

1. **Implement All Queue Types**
   - Simple, Circular, Priority, Deque
   - Test each with 10 operations

2. **Reverse Queue**
   - Reverse elements of a queue using stack
   - Input: [10, 20, 30, 40]
   - Output: [40, 30, 20, 10]

3. **Queue Using Two Stacks**
   - Implement queue operations using two stacks
   - All operations should work correctly

4. **Generate Binary Numbers**
   - Generate binary numbers from 1 to N using queue
   - Input: N = 5
   - Output: 1, 10, 11, 100, 101

### Level 2: Intermediate

5. **Sliding Window Maximum**
   - Find maximum in each window of size k
   - Input: [1,3,-1,-3,5,3,6,7], k=3
   - Output: [3,3,5,5,6,7]

6. **First Non-Repeating Character**
   - Find first non-repeating character in stream
   - Use queue to track order
   - Input: "aabccxb"
   - Output: b

7. **Queue Reversal Using Recursion**
   - Reverse queue using recursive approach
   - No extra data structures

8. **Interleave Queue**
   - Interleave first half with second half
   - Input: [1,2,3,4,5,6]
   - Output: [1,4,2,5,3,6]

### Level 3: Advanced

9. **LRU Cache Implementation**
   - Implement LRU cache using queue and hash map
   - O(1) get and put operations

10. **Rotten Oranges Problem**
    - Use BFS with queue to find minimum time
    - Input: Grid with fresh and rotten oranges
    - Output: Minutes to rot all oranges

11. **Task Scheduler**
    - Schedule tasks with cooldown period
    - Use priority queue
    - Minimize total time

12. **Maximum of All Subarrays of Size K**
    - Find maximum element in every subarray of size k
    - Use deque for O(n) solution
    - Input: [1,2,3,1,4,5,2,3,6], k=3
    - Output: [3,3,4,5,5,5,6]

---

## Knowledge Checkpoints

### ✅ Checkpoint 1: Understanding

- [ ] Can you explain FIFO with a real-world example?
- [ ] What's the difference between front and rear?
- [ ] Why use circular queue over simple queue?
- [ ] How does priority queue differ from simple queue?

### ✅ Checkpoint 2: Implementation

- [ ] Can you implement all queue types from scratch?
- [ ] Can you explain circular queue index calculation?
- [ ] When to use array vs linked list implementation?
- [ ] How to handle queue full/empty conditions?

### ✅ Checkpoint 3: Complexity

- [ ] What's the time complexity of all operations?
- [ ] Why is circular queue space efficient?
- [ ] What's the overhead of priority queue?
- [ ] How does deque achieve O(1) at both ends?

### ✅ Checkpoint 4: Applications

- [ ] Can you identify when to use each queue type?
- [ ] How is BFS implemented using queue?
- [ ] Can you solve sliding window problems?
- [ ] Can you implement queue using stacks?

---

## Comparison Table

### Queue Implementation Comparison

| Aspect | Simple Array | Circular Array | Linked List |
|--------|-------------|----------------|-------------|
| **Space Efficiency** | Poor (wasted) | Excellent | Good |
| **Size** | Fixed | Fixed | Dynamic |
| **Enqueue** | O(1) | O(1) | O(1) |
| **Dequeue** | O(1) | O(1) | O(1) |
| **Memory** | Contiguous | Contiguous | Scattered |
| **Complexity** | Simple | Moderate | Moderate |
| **Best For** | Learning | Production | Unknown size |

### Queue vs Stack vs Array

| Feature | Queue | Stack | Array |
|---------|-------|-------|-------|
| **Order** | FIFO | LIFO | Random Access |
| **Insert** | Rear (O(1)) | Top (O(1)) | End O(1), Mid O(n) |
| **Delete** | Front (O(1)) | Top (O(1)) | End O(1), Mid O(n) |
| **Access** | Front only | Top only | Any index O(1) |
| **Use Case** | Scheduling, BFS | Recursion, DFS | Direct access |

---

## References for Further Exploration

### 📚 Books

1. **"Data Structures Using C"** - Reema Thareja
   - Chapter 5: Queues

2. **"Introduction to Algorithms"** - CLRS
   - Section 10.1: Stacks and Queues

3. **"Fundamentals of Data Structures in C"** - Horowitz, Sahni
   - Chapter 3: Stacks and Queues

### 🌐 Online Resources

1. **GeeksforGeeks**: Queue Data Structure
2. **Visualgo**: Queue Visualization
3. **Programiz**: C Queue Tutorial
4. **TutorialsPoint**: Data Structures - Queue

### 🎥 Video Tutorials

1. **MIT OCW**: Queue Data Structure
2. **CS50**: Queues in C
3. **mycodeschool**: Queue Playlist
4. **Abdul Bari**: Queue Animations

### 📝 Practice Platforms

1. **LeetCode**: Queue Tag (100+ problems)
2. **HackerRank**: Queue Challenges
3. **CodeChef**: Queue Problems
4. **Codeforces**: Queue Practice

### 🔬 Advanced Topics

- **Deque in STL** (C++ collections)
- **Concurrent queues** (multi-threading)
- **Lock-free queues** (advanced concurrency)
- **Message queues** (distributed systems)
- **Circular buffers** (embedded systems)

---

## Summary

Queues are fundamental FIFO data structures with multiple variants:

### ✅ Pros

- Fair ordering (FIFO)
- Efficient O(1) operations
- Natural for scheduling/ordering problems
- Multiple types for different needs

### ❌ Cons

- No random access
- Simple queue wastes space
- Priority queue has O(n) enqueue
- Limited to sequential access

### 🎯 Key Takeaway

**Choose the right queue type**:

- **Simple Queue**: Learning, small fixed operations
- **Circular Queue**: Production, continuous operations
- **Priority Queue**: Task scheduling, urgent tasks
- **Deque**: Sliding window, undo/redo
- **Linked List**: Unknown/varying size

---

**Previous Topic**: [← Stacks](02_Stacks.md)  
**Next Topic**: [Linked Lists →](04_Linked_Lists.md)

---

*📌 Master Tip: Understand the circular queue index calculations—they're crucial for efficient space utilization!*
