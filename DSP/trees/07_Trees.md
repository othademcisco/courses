# Trees - Hierarchical Data Structure

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Tree Terminology](#tree-terminology)
3. [Binary Trees](#binary-trees)
4. [Binary Search Trees](#binary-search-trees)
5. [Tree Traversals](#tree-traversals)
6. [Advanced Trees](#advanced-trees)
7. [Practice Problems](#practice-problems)

---

## Introduction

A **Tree** is a hierarchical data structure consisting of nodes connected by edges. Unlike linear structures (arrays, linked lists), trees are non-linear.

### Key Characteristics

- **Root**: Top node with no parent
- **Leaf**: Node with no children
- **Height**: Longest path from root to leaf
- **Depth**: Distance from root to node
- **Applications**: File systems, DOM, expression parsing

---

## Tree Terminology

```text
         1          ← Root (Height = 3, Depth = 0)
       /   \
      2     3       ← Internal Nodes (Height = 2, Depth = 1)
     / \     \
    4   5     6     ← Internal/Leaf Nodes (Height = 1, Depth = 2)
   /
  7                 ← Leaf (Height = 0, Depth = 3)
```

- **Parent**: Node with children (1 is parent of 2, 3)
- **Child**: Node connected below (2, 3 are children of 1)
- **Siblings**: Nodes with same parent (2, 3 are siblings)
- **Ancestor**: All nodes on path to root
- **Descendant**: All nodes in subtree

---

## Binary Trees

Each node has at most 2 children.

```c
#include <stdio.h>
#include <stdlib.h>

/**
 * Binary Tree Node
 */
typedef struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

/**
 * Create new node
 * Time: O(1)
 */
TreeNode* createNode(int data) {
    TreeNode *node = (TreeNode*)malloc(sizeof(TreeNode));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/**
 * Insert in binary tree using level order (NOT BST)
 * Inserts at first available position (left to right, top to bottom)
 * Time: O(n) - must traverse to find empty spot
 * 
 * Note: For BST with ordering property, see insertBST()
 */
TreeNode* insert(TreeNode *root, int data) {
    TreeNode *newNode = createNode(data);
    
    if (root == NULL) {
        return newNode;
    }
    
    // Use queue for level order insertion
    TreeNode *queue[100];  // Simple array-based queue
    int front = 0, rear = 0;
    
    queue[rear++] = root;
    
    while (front < rear) {
        TreeNode *current = queue[front++];
        
        // Check left child
        if (current->left == NULL) {
            current->left = newNode;
            return root;
        } else {
            queue[rear++] = current->left;
        }
        
        // Check right child
        if (current->right == NULL) {
            current->right = newNode;
            return root;
        } else {
            queue[rear++] = current->right;
        }
    }
    
    return root;
}

/**
 * Search in binary tree (NOT BST - no ordering)
 * Must check both left and right subtrees
 * Time: O(n) - may need to visit all nodes
 * 
 * Note: This is for GENERAL binary trees where nodes
 * can be in any arrangement. For BST with ordering
 * property, see searchBST() which is O(h).
 */
bool search(TreeNode *root, int data) {
    if (root == NULL) {
        return false;
    }
    if (root->data == data) {
        return true;
    }
    // Must search BOTH subtrees (no ordering to exploit)
    return search(root->left, data) || search(root->right, data);
}

/**
 * Count nodes
 * Time: O(n)
 */
int countNodes(TreeNode *root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

/**
 * Calculate height
 * Time: O(n)
 */
int height(TreeNode *root) {
    if (root == NULL) {
        return -1;  // Height of empty tree
    }
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int main() {
    // Manual construction for demonstration
    TreeNode *root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    
    printf("=== General Binary Tree ===\n");
    printf("Nodes: %d\n", countNodes(root));
    printf("Height: %d\n", height(root));
    printf("Search 5: %s\n", search(root, 5) ? "Found" : "Not Found");
    
    // Using insert (level order)
    printf("\n=== Level Order Insertion ===\n");
    TreeNode *root2 = NULL;
    root2 = insert(root2, 10);
    root2 = insert(root2, 20);
    root2 = insert(root2, 30);
    root2 = insert(root2, 40);
    root2 = insert(root2, 50);
    
    printf("After inserting 10,20,30,40,50 in level order:\n");
    printf("Nodes: %d\n", countNodes(root2));
    printf("Height: %d\n", height(root2));
    
    return 0;
}
```

---

## Binary Search Trees

Binary tree with ordering property: left < root < right

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode* createNode(int data) {
    TreeNode *node = (TreeNode*)malloc(sizeof(TreeNode));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/**
 * Insert in BST
 * Time: O(h) where h is height
 * Best: O(log n), Worst: O(n)
 */
TreeNode* insertBST(TreeNode *root, int data) {
    if (root == NULL) {
        return createNode(data);
    }
    
    if (data < root->data) {
        root->left = insertBST(root->left, data);
    } else if (data > root->data) {
        root->right = insertBST(root->right, data);
    }
    // If equal, don't insert (no duplicates)
    
    return root;
}

/**
 * Search in BST (Binary Search Tree)
 * Exploits ordering property: left < root < right
 * Time: O(h) where h is height
 * Best case: O(log n) for balanced tree
 * Worst case: O(n) for skewed tree
 */
bool searchBST(TreeNode *root, int data) {
    if (root == NULL) {
        return false;
    }
    if (root->data == data) {
        return true;
    }
    // Key optimization: discard half the tree
    if (data < root->data) {
        return searchBST(root->left, data);  // Only search left
    }
    return searchBST(root->right, data);     // Only search right
}

/**
 * Find minimum value in BST
 * In BST, minimum is the leftmost node
 * Time: O(h) where h is height
 * Space: O(1)
 */
TreeNode* findMin(TreeNode *root) {
    // Empty tree case
    if (root == NULL) {
        return NULL;
    }
    
    // Keep going left until we find leftmost node
    // This is the minimum in BST
    while (root->left != NULL) {
        root = root->left;
    }
    
    return root;
}

/**
 * Find maximum value in BST
 * In BST, maximum is the rightmost node
 * Time: O(h) where h is height
 * Space: O(1)
 */
TreeNode* findMax(TreeNode *root) {
    // Empty tree case
    if (root == NULL) {
        return NULL;
    }
    
    // Keep going right until we find rightmost node
    // This is the maximum in BST
    while (root->right != NULL) {
        root = root->right;
    }
    
    return root;
}

/**
 * Delete from BST
 * Handles three cases: leaf, one child, two children
 * Time: O(h) where h is height
 * Space: O(h) for recursion stack
 */
TreeNode* deleteBST(TreeNode *root, int data) {
    // Base case: empty tree
    if (root == NULL) {
        return NULL;
    }
    
    // Step 1: Find the node to delete using BST property
    if (data < root->data) {
        // Data is in left subtree
        root->left = deleteBST(root->left, data);
    } else if (data > root->data) {
        // Data is in right subtree
        root->right = deleteBST(root->right, data);
    } else {
        // Found the node to delete (root->data == data)
        
        // Case 1: Leaf node (no children)
        // Simply delete and return NULL
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }
        
        // Case 2a: Only right child exists
        // Replace node with right child
        if (root->left == NULL) {
            TreeNode *temp = root->right;
            free(root);
            return temp;
        }
        
        // Case 2b: Only left child exists
        // Replace node with left child
        if (root->right == NULL) {
            TreeNode *temp = root->left;
            free(root);
            return temp;
        }
        
        // Case 3: Two children exist
        // Strategy: Replace with inorder successor (smallest in right subtree)
        // This maintains BST property
        
        // Find inorder successor (minimum value in right subtree)
        TreeNode *successor = findMin(root->right);
        
        // Copy successor's data to current node
        root->data = successor->data;
        
        // Delete the successor from right subtree
        // (it will be a leaf or have only right child)
        root->right = deleteBST(root->right, successor->data);
    }
    
    return root;
}

/**
 * Check if tree is a Full Binary Tree
 * Full: Every node has either 0 or 2 children (no node has only 1 child)
 * Time: O(n)
 * Space: O(h) for recursion
 */
bool isFullBinaryTree(TreeNode *root) {
    // Empty tree is full
    if (root == NULL) {
        return true;
    }
    
    // Leaf node (0 children) is full
    if (root->left == NULL && root->right == NULL) {
        return true;
    }
    
    // Node with both children: check if both subtrees are full
    if (root->left != NULL && root->right != NULL) {
        return isFullBinaryTree(root->left) && isFullBinaryTree(root->right);
    }
    
    // Node with only one child: NOT full
    return false;
}

/**
 * Helper function to count total nodes
 * Used by isCompleteBinaryTree
 */
int countNodesHelper(TreeNode *root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countNodesHelper(root->left) + countNodesHelper(root->right);
}

/**
 * Check if tree is Complete Binary Tree
 * Complete: All levels filled except possibly last, which fills left to right
 * Time: O(n)
 * Space: O(h) for recursion
 */
bool isCompleteBinaryTreeHelper(TreeNode *root, int index, int totalNodes) {
    // Empty tree is complete
    if (root == NULL) {
        return true;
    }
    
    // If index assigned to current node is >= total nodes, not complete
    // In a complete tree, nodes are indexed 0 to n-1 in level order
    if (index >= totalNodes) {
        return false;
    }
    
    // Check recursively for left and right subtrees
    // Left child has index: 2*i + 1
    // Right child has index: 2*i + 2
    return isCompleteBinaryTreeHelper(root->left, 2 * index + 1, totalNodes) &&
           isCompleteBinaryTreeHelper(root->right, 2 * index + 2, totalNodes);
}

bool isCompleteBinaryTree(TreeNode *root) {
    // Count total nodes
    int totalNodes = countNodesHelper(root);
    
    // Check if tree is complete starting from index 0
    return isCompleteBinaryTreeHelper(root, 0, totalNodes);
}

/**
 * Check if tree is Perfect Binary Tree
 * Perfect: All internal nodes have 2 children AND all leaves at same level
 * Time: O(n)
 * Space: O(h)
 */
bool isPerfectBinaryTree(TreeNode *root, int depth, int level) {
    // Empty tree is perfect
    if (root == NULL) {
        return true;
    }
    
    // Leaf node: check if it's at the expected depth
    if (root->left == NULL && root->right == NULL) {
        return (depth == level + 1);
    }
    
    // Node with only one child: NOT perfect
    if (root->left == NULL || root->right == NULL) {
        return false;
    }
    
    // Both children exist: check both subtrees
    return isPerfectBinaryTree(root->left, depth, level + 1) &&
           isPerfectBinaryTree(root->right, depth, level + 1);
}

// Helper to calculate depth for perfect tree check
int findDepth(TreeNode *root) {
    int depth = 0;
    while (root != NULL) {
        depth++;
        root = root->left;
    }
    return depth;
}

bool isPerfect(TreeNode *root) {
    int depth = findDepth(root);
    return isPerfectBinaryTree(root, depth, 0);
}

/**
 * Check if tree is Balanced Binary Tree
 * Balanced: Height difference of left and right subtrees <= 1 for all nodes
 * Time: O(n)
 * Space: O(h)
 */
int checkBalance(TreeNode *root, bool *balanced) {
    // Empty tree has height -1 and is balanced
    if (root == NULL) {
        return -1;
    }
    
    // Get height of left subtree
    int leftHeight = checkBalance(root->left, balanced);
    
    // Get height of right subtree
    int rightHeight = checkBalance(root->right, balanced);
    
    // Check if current node is balanced
    // If height difference > 1, mark as not balanced
    if (abs(leftHeight - rightHeight) > 1) {
        *balanced = false;
    }
    
    // Return height of current tree
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

bool isBalanced(TreeNode *root) {
    bool balanced = true;
    checkBalance(root, &balanced);
    return balanced;
}

int main() {
    TreeNode *root = NULL;
    
    printf("=== Building Binary Search Tree ===\n");
    // Build BST
    //        50
    //       /  \
    //      30   70
    //     / \   / \
    //    20 40 60 80
    root = insertBST(root, 50);
    root = insertBST(root, 30);
    root = insertBST(root, 70);
    root = insertBST(root, 20);
    root = insertBST(root, 40);
    root = insertBST(root, 60);
    root = insertBST(root, 80);
    
    // Search operations
    printf("Search 40: %s\n", searchBST(root, 40) ? "Found" : "Not Found");
    printf("Search 100: %s\n", searchBST(root, 100) ? "Found" : "Not Found");
    
    // Find min and max
    TreeNode *min = findMin(root);
    TreeNode *max = findMax(root);
    printf("Min: %d, Max: %d\n", min->data, max->data);
    
    // Check tree properties
    printf("\n=== Tree Properties ===\n");
    printf("Is Full Binary Tree: %s\n", isFullBinaryTree(root) ? "Yes" : "No");
    printf("Is Complete Binary Tree: %s\n", isCompleteBinaryTree(root) ? "Yes" : "No");
    printf("Is Perfect Binary Tree: %s\n", isPerfect(root) ? "Yes" : "No");
    printf("Is Balanced Binary Tree: %s\n", isBalanced(root) ? "Yes" : "No");
    
    // Delete operation
    printf("\n=== Delete Operations ===\n");
    printf("Deleting 20 (leaf node)...\n");
    root = deleteBST(root, 20);
    
    printf("Deleting 30 (node with two children)...\n");
    root = deleteBST(root, 30);
    
    printf("Deleting 50 (root with two children)...\n");
    root = deleteBST(root, 50);
    
    // Create a Full Binary Tree example
    printf("\n=== Full Binary Tree Example ===\n");
    TreeNode *fullTree = createNode(1);
    fullTree->left = createNode(2);
    fullTree->right = createNode(3);
    fullTree->left->left = createNode(4);
    fullTree->left->right = createNode(5);
    fullTree->right->left = createNode(6);
    fullTree->right->right = createNode(7);
    
    printf("Is Full: %s\n", isFullBinaryTree(fullTree) ? "Yes" : "No");
    printf("Is Complete: %s\n", isCompleteBinaryTree(fullTree) ? "Yes" : "No");
    printf("Is Perfect: %s\n", isPerfect(fullTree) ? "Yes" : "No");
    
    return 0;
}
```

---

## Tree Traversals

### 1. Inorder (Left, Root, Right)

```c
/**
 * Inorder Traversal
 * For BST: Gives sorted order
 * Time: O(n)
 */
void inorder(TreeNode *root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}
```

### 2. Preorder (Root, Left, Right)

```c
/**
 * Preorder Traversal
 * Used for: Creating copy, prefix expression
 * Time: O(n)
 */
void preorder(TreeNode *root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}
```

### 3. Postorder (Left, Right, Root)

```c
/**
 * Postorder Traversal
 * Used for: Deletion, postfix expression
 * Time: O(n)
 */
void postorder(TreeNode *root) {
    if (root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}
```

### 4. Level Order (BFS)

```c
#include <stdio.h>
#include <stdlib.h>

// Simple queue for level order
typedef struct QueueNode {
    TreeNode *data;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
} Queue;

void initQueue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

void enqueue(Queue *q, TreeNode *node) {
    QueueNode *newNode = (QueueNode*)malloc(sizeof(QueueNode));
    newNode->data = node;
    newNode->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

TreeNode* dequeue(Queue *q) {
    if (q->front == NULL) {
        return NULL;
    }
    QueueNode *temp = q->front;
    TreeNode *node = temp->data;
    q->front = q->front->next;
    
    if (q->front == NULL) {
        q->rear = NULL;
    }
    
    free(temp);
    return node;
}

bool isQueueEmpty(Queue *q) {
    return q->front == NULL;
}

/**
 * Level Order Traversal (BFS)
 * Time: O(n)
 * Space: O(w) where w is max width
 */
void levelOrder(TreeNode *root) {
    if (root == NULL) {
        return;
    }
    
    Queue q;
    initQueue(&q);
    enqueue(&q, root);
    
    while (!isQueueEmpty(&q)) {
        TreeNode *current = dequeue(&q);
        printf("%d ", current->data);
        
        if (current->left != NULL) {
            enqueue(&q, current->left);
        }
        if (current->right != NULL) {
            enqueue(&q, current->right);
        }
    }
}
```

---

## Advanced Trees

### AVL Tree (Self-Balancing BST)

Maintains balance factor: |height(left) - height(right)| ≤ 1

### Red-Black Tree

Another self-balancing BST with color properties

### B-Tree

Multi-way tree used in databases

### Heap

Complete binary tree with heap property (min/max)

---

## Practice Problems

1. **Check if tree is BST**
2. **Find LCA (Lowest Common Ancestor)**
3. **Convert BST to sorted doubly linked list**
4. **Serialize and deserialize tree**
5. **Find diameter of tree**
6. **Check if trees are identical**
7. **Mirror a binary tree**
8. **Print all root-to-leaf paths**

---

**Previous**: [← Structures](06_Structures.md) | **Next**: [Graphs →](08_Graphs.md)

*📌 Master tree recursion—it's the key to solving tree problems!*
