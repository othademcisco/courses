# Lab 6: Josephus Problem Using Circular Linked List

## 📚 Learning Objectives

- Master circular linked list implementation
- Understand mathematical problem-solving
- Learn simulation algorithms
- Apply modular arithmetic

## 🎯 Real-Life Application

**Student Life Example**: Group project where students eliminate each other in a game until one winner remains - who should you choose to be to win?

**Employee Life Example**: Round-robin scheduling, load balancing across servers, fair resource allocation.

## 🧠 Memory Tip (Mnemonic)

**"Circle, Count, Cut"**
- **Circle**: Arrange people in circular list
- **Count**: Skip k-1 people
- **Cut**: Eliminate kth person
- Repeat until one survivor

---

## 📊 Problem Visualization

```mermaid
graph LR
    A[1] --> B[2]
    B --> C[3]
    C --> D[4]
    D --> E[5]
    E --> F[6]
    F --> G[7]
    G --> A
    
    style D fill:#f99
```

**Example:** n=7, k=3
Elimination order: 3, 6, 2, 7, 5, 1
Survivor: 4

---

## 💻 Implementation

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

/*
 * Function: createCircularList
 * Purpose: Create circular linked list with n nodes
 * Time Complexity: O(n)
 */
Node* createCircularList(int n) {
    Node *head = NULL, *temp = NULL, *prev = NULL;
    
    for (int i = 1; i <= n; i++) {
        temp = (Node*)malloc(sizeof(Node));
        temp->data = i;
        temp->next = NULL;
        
        if (head == NULL) {
            head = temp;
        } else {
            prev->next = temp;
        }
        prev = temp;
    }
    
    // Make it circular
    if (prev != NULL) {
        prev->next = head;
    }
    
    return head;
}

/*
 * Function: josephus
 * Purpose: Find the survivor in Josephus problem
 * Time Complexity: O(n*k)
 */
int josephus(int n, int k) {
    Node *head = createCircularList(n);
    Node *current = head;
    Node *prev = NULL;
    
    printf("\n--- ELIMINATION SEQUENCE ---\n");
    printf("Total people: %d, Step: %d\n\n", n, k);
    
    int round = 1;
    while (current->next != current) {
        // Count k-1 steps
        for (int count = 1; count < k; count++) {
            prev = current;
            current = current->next;
        }
        
        // Eliminate current
        printf("Round %d: Eliminate person %d\n", round++, current->data);
        
        prev->next = current->next;
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    
    int survivor = current->data;
    free(current);
    
    return survivor;
}

/*
 * Function: josephusFormula
 * Purpose: Mathematical solution using recursion
 * Time Complexity: O(n)
 * 
 * Formula: J(n, k) = (J(n-1, k) + k) % n
 * Base case: J(1, k) = 0
 */
int josephusFormula(int n, int k) {
    if (n == 1) return 0;
    return (josephusFormula(n - 1, k) + k) % n;
}

int main() {
    printf("=================================================\n");
    printf("         JOSEPHUS PROBLEM SOLVER                \n");
    printf("=================================================\n");
    
    int n, k;
    printf("\nEnter number of people (n): ");
    scanf("%d", &n);
    printf("Enter step count (k): ");
    scanf("%d", &k);
    
    // Simulation approach
    int survivor1 = josephus(n, k);
    
    // Formula approach
    int survivor2 = josephusFormula(n, k) + 1;  // +1 for 1-based indexing
    
    printf("\n=================================================\n");
    printf("SURVIVOR (Simulation): Person %d\n", survivor1);
    printf("SURVIVOR (Formula):    Person %d\n", survivor2);
    printf("=================================================\n");
    
    return 0;
}
```

---

## 🔍 Step-by-Step Trace

**Example: n=7, k=3**

```
Initial: 1 → 2 → 3 → 4 → 5 → 6 → 7 → (back to 1)

Round 1: Start at 1, count 3 → Eliminate 3
Circle:  1 → 2 → 4 → 5 → 6 → 7 → (back to 1)

Round 2: Start at 4, count 3 → Eliminate 6
Circle:  1 → 2 → 4 → 5 → 7 → (back to 1)

Round 3: Start at 7, count 3 → Eliminate 2
Circle:  1 → 4 → 5 → 7 → (back to 1)

Round 4: Start at 4, count 3 → Eliminate 7
Circle:  1 → 4 → 5 → (back to 1)

Round 5: Start at 1, count 3 → Eliminate 5
Circle:  1 → 4 → (back to 1)

Round 6: Start at 1, count 3 → Eliminate 1
Circle:  4 (only one left)

SURVIVOR: 4
```

---

## ⏱️ Complexity Analysis

| Approach   | Time      | Space | Advantage           |
|------------|-----------|-------|---------------------|
| Simulation | O(n*k)    | O(n)  | Easy to understand  |
| Formula    | O(n)      | O(n)  | Faster, elegant     |
| Iterative  | O(n)      | O(1)  | Most efficient      |

---

## 🎓 Practice Problems

1. Modify for k=2 (every second person)
2. Find position to stand to be last survivor
3. Find elimination order for all n people
4. Variant: bidirectional elimination
5. Find first person eliminated

---

## 📝 Lab Checklist

- [ ] Implement circular linked list
- [ ] Test Josephus simulation
- [ ] Verify with formula
- [ ] Handle edge cases
- [ ] Trace manually for small n
- [ ] Optimize solution

**Happy Coding! 🚀**
