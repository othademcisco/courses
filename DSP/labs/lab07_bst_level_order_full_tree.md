# Lab 7: BST Level Order Traversal & Full Binary Tree Check

## 📚 Learning Objectives

- Master level order traversal using queue
- Understand BFS (Breadth-First Search)
- Learn tree property verification
- Implement queue for tree algorithms

## 🎯 Real-Life Application

**Student Life Example**: Organization chart where you want to process all students year by year (level by level).

**Employee Life Example**: Company hierarchy - process employees level by level from CEO down.

## 🧠 Memory Tip

**"Queue for Levels, Recursion for Depth"**
- Level order = Use Queue (BFS)
- Depth first = Use Recursion/Stack (DFS)

---

## 💻 Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct QueueNode {
    Node *treeNode;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
} Queue;

/*
 * QUEUE OPERATIONS
 */
void initQueue(Queue *q) {
    q->front = q->rear = NULL;
}

bool isQueueEmpty(Queue *q) {
    return q->front == NULL;
}

void enqueue(Queue *q, Node *treeNode) {
    QueueNode *newNode = (QueueNode*)malloc(sizeof(QueueNode));
    newNode->treeNode = treeNode;
    newNode->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

Node* dequeue(Queue *q) {
    if (isQueueEmpty(q)) return NULL;
    
    QueueNode *temp = q->front;
    Node *treeNode = temp->treeNode;
    q->front = q->front->next;
    
    if (q->front == NULL) {
        q->rear = NULL;
    }
    
    free(temp);
    return treeNode;
}

/*
 * BST OPERATIONS
 */
Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node *root, int data) {
    if (root == NULL) return createNode(data);
    
    if (data < root->data) {
        root->left = insert(root->left, data);
    } else {
        root->right = insert(root->right, data);
    }
    return root;
}

/*
 * Function: levelOrderTraversal
 * Purpose: Traverse tree level by level
 * Time Complexity: O(n)
 * Space Complexity: O(w) where w is maximum width
 */
void levelOrderTraversal(Node *root) {
    if (root == NULL) return;
    
    Queue q;
    initQueue(&q);
    enqueue(&q, root);
    
    printf("Level Order: ");
    
    while (!isQueueEmpty(&q)) {
        Node *current = dequeue(&q);
        printf("%d ", current->data);
        
        if (current->left != NULL) {
            enqueue(&q, current->left);
        }
        if (current->right != NULL) {
            enqueue(&q, current->right);
        }
    }
    printf("\n");
}

/*
 * Function: levelOrderByLevel
 * Purpose: Print each level on separate line
 */
void levelOrderByLevel(Node *root) {
    if (root == NULL) return;
    
    Queue q;
    initQueue(&q);
    enqueue(&q, root);
    
    int level = 0;
    
    while (!isQueueEmpty(&q)) {
        int levelSize = 0;
        QueueNode *temp = q.front;
        while (temp != NULL) {
            levelSize++;
            temp = temp->next;
        }
        
        printf("Level %d: ", level++);
        
        for (int i = 0; i < levelSize; i++) {
            Node *current = dequeue(&q);
            printf("%d ", current->data);
            
            if (current->left) enqueue(&q, current->left);
            if (current->right) enqueue(&q, current->right);
        }
        printf("\n");
    }
}

/*
 * Function: isFullBinaryTree
 * Purpose: Check if every node has 0 or 2 children
 * Time Complexity: O(n)
 * 
 * Definition: A full binary tree is a tree where every node
 * has either 0 or 2 children (no node has exactly 1 child)
 */
bool isFullBinaryTree(Node *root) {
    // Empty tree is full
    if (root == NULL) return true;
    
    // Leaf node
    if (root->left == NULL && root->right == NULL) return true;
    
    // Node with both children
    if (root->left != NULL && root->right != NULL) {
        return isFullBinaryTree(root->left) && 
               isFullBinaryTree(root->right);
    }
    
    // Node with exactly one child - NOT full
    return false;
}

/*
 * Function: isCompleteBinaryTree
 * Purpose: Check if tree is complete
 * (All levels filled except possibly last, filled left to right)
 */
bool isCompleteBinaryTree(Node *root) {
    if (root == NULL) return true;
    
    Queue q;
    initQueue(&q);
    enqueue(&q, root);
    
    bool foundNull = false;
    
    while (!isQueueEmpty(&q)) {
        Node *current = dequeue(&q);
        
        if (current == NULL) {
            foundNull = true;
        } else {
            if (foundNull) return false;  // Found node after NULL
            
            enqueue(&q, current->left);
            enqueue(&q, current->right);
        }
    }
    
    return true;
}

/*
 * Function: isPerfectBinaryTree
 * Purpose: Check if all internal nodes have 2 children
 * and all leaves are at same level
 */
int depth(Node *root) {
    int d = 0;
    while (root != NULL) {
        d++;
        root = root->left;
    }
    return d;
}

bool isPerfectUtil(Node *root, int d, int level) {
    if (root == NULL) return true;
    
    if (root->left == NULL && root->right == NULL) {
        return (d == level + 1);
    }
    
    if (root->left == NULL || root->right == NULL) {
        return false;
    }
    
    return isPerfectUtil(root->left, d, level + 1) &&
           isPerfectUtil(root->right, d, level + 1);
}

bool isPerfectBinaryTree(Node *root) {
    int d = depth(root);
    return isPerfectUtil(root, d, 0);
}

/*
 * Main demonstration
 */
int main() {
    printf("=================================================\n");
    printf("  BST LEVEL ORDER & FULL BINARY TREE CHECK      \n");
    printf("=================================================\n\n");
    
    // Test 1: General BST
    printf("--- TEST 1: General BST ---\n");
    Node *root1 = NULL;
    int elements1[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) {
        root1 = insert(root1, elements1[i]);
    }
    
    levelOrderTraversal(root1);
    levelOrderByLevel(root1);
    printf("Is Full Binary Tree: %s\n", 
           isFullBinaryTree(root1) ? "Yes" : "No");
    printf("Is Complete Binary Tree: %s\n", 
           isCompleteBinaryTree(root1) ? "Yes" : "No");
    printf("Is Perfect Binary Tree: %s\n\n", 
           isPerfectBinaryTree(root1) ? "Yes" : "No");
    
    // Test 2: Full Binary Tree
    printf("--- TEST 2: Full Binary Tree ---\n");
    Node *root2 = createNode(1);
    root2->left = createNode(2);
    root2->right = createNode(3);
    root2->left->left = createNode(4);
    root2->left->right = createNode(5);
    root2->right->left = createNode(6);
    root2->right->right = createNode(7);
    
    levelOrderTraversal(root2);
    levelOrderByLevel(root2);
    printf("Is Full Binary Tree: %s\n", 
           isFullBinaryTree(root2) ? "Yes" : "No");
    printf("Is Complete Binary Tree: %s\n", 
           isCompleteBinaryTree(root2) ? "Yes" : "No");
    printf("Is Perfect Binary Tree: %s\n\n", 
           isPerfectBinaryTree(root2) ? "Yes" : "No");
    
    // Test 3: Not Full Binary Tree
    printf("--- TEST 3: Not Full (has node with 1 child) ---\n");
    Node *root3 = createNode(1);
    root3->left = createNode(2);
    root3->right = createNode(3);
    root3->left->left = createNode(4);
    // Missing right child of node 2
    
    levelOrderTraversal(root3);
    printf("Is Full Binary Tree: %s\n", 
           isFullBinaryTree(root3) ? "Yes" : "No");
    printf("Is Complete Binary Tree: %s\n", 
           isCompleteBinaryTree(root3) ? "Yes" : "No");
    
    return 0;
}
```

---

## 📊 Tree Types Comparison

| Type     | Definition                                      | Example      |
|----------|-------------------------------------------------|--------------|
| Full     | Every node has 0 or 2 children                  | All internal nodes have 2 children |
| Complete | All levels filled except last, filled left→right | Perfect except last level |
| Perfect  | All internal nodes have 2 children, all leaves at same level | Completely balanced |

---

## ⏱️ Complexity

| Operation      | Time  | Space |
|----------------|-------|-------|
| Level Order    | O(n)  | O(w)  |
| Is Full        | O(n)  | O(h)  |
| Is Complete    | O(n)  | O(w)  |
| Is Perfect     | O(n)  | O(h)  |

w = maximum width, h = height

---

## 🎓 Practice Problems

1. Print level with maximum sum
2. Print zigzag level order
3. Find width of each level
4. Print tree level by level vertically
5. Connect nodes at same level

---

**Happy Coding! 🚀**
