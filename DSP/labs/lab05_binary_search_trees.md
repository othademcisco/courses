# Lab 5: Binary Search Trees - All Operations

## 📚 Learning Objectives

- Master Binary Search Tree (BST) properties
- Implement all BST operations (insert, delete, search, traverse)
- Understand tree recursion
- Learn balance and optimization concepts

## 🎯 Real-Life Application

**Student Life Example**: Library catalog system where books are organized by call numbers - quick search, efficient insertion of new books, easy to find predecessors/successors.

**Employee Life Example**: Employee database sorted by ID - fast lookups, hierarchical organization charts, salary range queries.

## 🧠 Memory Tip (Mnemonic)

**BST Property: "LEFT less, RIGHT rest"**
- **LEFT** subtree: All values < root
- **RIGHT** subtree: All values ≥ root

**Traversals: "In-Pre-Post → LNR-NLR-LRN"**
- **In**order: Left-Node-Right (sorted output)
- **Pre**order: Node-Left-Right (copy tree)
- **Post**order: Left-Right-Node (delete tree)

---

## 📊 BST Structure Visualization

```mermaid
graph TD
    50((50)) --> 30((30))
    50 --> 70((70))
    30 --> 20((20))
    30 --> 40((40))
    70 --> 60((60))
    70 --> 80((80))
```

---

## 💻 Complete Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/*
 * BST Node Structure
 */
typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

/*
 * Function: createNode
 * Time Complexity: O(1)
 */
Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

/*
 * Function: insert
 * Purpose: Insert a new value into BST
 * Time Complexity: O(h) where h is height
 * Best Case: O(log n) for balanced tree
 * Worst Case: O(n) for skewed tree
 */
Node* insert(Node *root, int data) {
    // Base case: found insertion point
    if (root == NULL) {
        printf("  Inserting %d\n", data);
        return createNode(data);
    }
    
    // Recursive case
    if (data < root->data) {
        printf("  %d < %d, go left\n", data, root->data);
        root->left = insert(root->left, data);
    } else if (data > root->data) {
        printf("  %d >= %d, go right\n", data, root->data);
        root->right = insert(root->right, data);
    } else {
        printf("  Duplicate value %d, skipping\n", data);
    }
    
    return root;
}

/*
 * Function: search
 * Time Complexity: O(h)
 */
bool search(Node *root, int key) {
    if (root == NULL) {
        return false;
    }
    
    if (key == root->data) {
        return true;
    } else if (key < root->data) {
        return search(root->left, key);
    } else {
        return search(root->right, key);
    }
}

/*
 * Function: findMin
 * Purpose: Find minimum value in BST
 * Time Complexity: O(h)
 */
Node* findMin(Node *root) {
    if (root == NULL) return NULL;
    
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

/*
 * Function: findMax
 * Purpose: Find maximum value in BST
 * Time Complexity: O(h)
 */
Node* findMax(Node *root) {
    if (root == NULL) return NULL;
    
    while (root->right != NULL) {
        root = root->right;
    }
    return root;
}

/*
 * Function: deleteNode
 * Purpose: Delete a node from BST
 * Time Complexity: O(h)
 * 
 * Cases:
 * 1. Node is leaf: simply remove
 * 2. Node has one child: replace with child
 * 3. Node has two children: replace with inorder successor
 */
Node* deleteNode(Node *root, int key) {
    if (root == NULL) {
        return NULL;
    }
    
    // Find the node to delete
    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        // Found the node to delete
        
        // Case 1: Leaf node or node with one child
        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }
        
        // Case 2: Node with two children
        // Get inorder successor (minimum in right subtree)
        Node *temp = findMin(root->right);
        
        // Copy successor's data to this node
        root->data = temp->data;
        
        // Delete the successor
        root->right = deleteNode(root->right, temp->data);
    }
    
    return root;
}

/*
 * TRAVERSAL FUNCTIONS
 */

/*
 * Function: inorder
 * Purpose: Left-Node-Right (gives sorted order)
 * Time Complexity: O(n)
 */
void inorder(Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

/*
 * Function: preorder
 * Purpose: Node-Left-Right (useful for copying tree)
 * Time Complexity: O(n)
 */
void preorder(Node *root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

/*
 * Function: postorder
 * Purpose: Left-Right-Node (useful for deleting tree)
 * Time Complexity: O(n)
 */
void postorder(Node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

/*
 * UTILITY FUNCTIONS
 */

/*
 * Function: height
 * Time Complexity: O(n)
 */
int height(Node *root) {
    if (root == NULL) return -1;
    
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

/*
 * Function: countNodes
 * Time Complexity: O(n)
 */
int countNodes(Node *root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

/*
 * Function: countLeaves
 * Time Complexity: O(n)
 */
int countLeaves(Node *root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

/*
 * Function: isBST
 * Purpose: Verify if tree satisfies BST property
 * Time Complexity: O(n)
 */
bool isBSTUtil(Node *root, int min, int max) {
    if (root == NULL) return true;
    
    if (root->data < min || root->data > max) return false;
    
    return isBSTUtil(root->left, min, root->data - 1) &&
           isBSTUtil(root->right, root->data + 1, max);
}

bool isBST(Node *root) {
    return isBSTUtil(root, -2147483648, 2147483647);
}

/*
 * Function: printTree
 * Purpose: Visual representation of tree
 */
void printTreeHelper(Node *root, int space) {
    if (root == NULL) return;
    
    space += 5;
    printTreeHelper(root->right, space);
    
    printf("\n");
    for (int i = 5; i < space; i++) printf(" ");
    printf("%d\n", root->data);
    
    printTreeHelper(root->left, space);
}

void printTree(Node *root) {
    printTreeHelper(root, 0);
}

/*
 * Main demonstration
 */
int main() {
    Node *root = NULL;
    
    printf("=================================================\n");
    printf("      BINARY SEARCH TREE - ALL OPERATIONS       \n");
    printf("=================================================\n\n");
    
    // Insert elements
    printf("--- INSERTION ---\n");
    int elements[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 65};
    int n = sizeof(elements) / sizeof(elements[0]);
    
    for (int i = 0; i < n; i++) {
        printf("\nInserting %d:\n", elements[i]);
        root = insert(root, elements[i]);
    }
    
    printf("\n--- TREE STRUCTURE ---\n");
    printTree(root);
    
    // Traversals
    printf("\n--- TRAVERSALS ---\n");
    printf("Inorder (sorted):   ");
    inorder(root);
    printf("\n");
    
    printf("Preorder:           ");
    preorder(root);
    printf("\n");
    
    printf("Postorder:          ");
    postorder(root);
    printf("\n");
    
    // Statistics
    printf("\n--- STATISTICS ---\n");
    printf("Height: %d\n", height(root));
    printf("Total nodes: %d\n", countNodes(root));
    printf("Leaf nodes: %d\n", countLeaves(root));
    printf("Is valid BST: %s\n", isBST(root) ? "Yes" : "No");
    
    // Search
    printf("\n--- SEARCH ---\n");
    int searchKeys[] = {40, 90, 10};
    for (int i = 0; i < 3; i++) {
        printf("Search %d: %s\n", searchKeys[i],
               search(root, searchKeys[i]) ? "Found" : "Not Found");
    }
    
    // Find Min/Max
    printf("\n--- MIN/MAX ---\n");
    Node *minNode = findMin(root);
    Node *maxNode = findMax(root);
    printf("Minimum value: %d\n", minNode->data);
    printf("Maximum value: %d\n", maxNode->data);
    
    // Delete
    printf("\n--- DELETION ---\n");
    printf("Deleting 20 (leaf node):\n");
    root = deleteNode(root, 20);
    printf("Inorder: ");
    inorder(root);
    printf("\n");
    
    printf("\nDeleting 30 (node with two children):\n");
    root = deleteNode(root, 30);
    printf("Inorder: ");
    inorder(root);
    printf("\n");
    
    printf("\n--- FINAL TREE ---\n");
    printTree(root);
    
    return 0;
}
```

---

## ⏱️ Time Complexity Summary

| Operation    | Average  | Worst Case | Space   |
|--------------|----------|------------|---------|
| Insert       | O(log n) | O(n)       | O(h)    |
| Delete       | O(log n) | O(n)       | O(h)    |
| Search       | O(log n) | O(n)       | O(h)    |
| Find Min/Max | O(log n) | O(n)       | O(1)    |
| Inorder      | O(n)     | O(n)       | O(h)    |
| Height       | O(n)     | O(n)       | O(h)    |

**Note:** h = height of tree. For balanced BST, h = O(log n). For skewed BST, h = O(n).

---

## 🎓 Practice Problems

1. Implement level order traversal
2. Find kth smallest element
3. Check if two BSTs are identical
4. Find lowest common ancestor
5. Convert BST to sorted doubly linked list
6. Print all paths from root to leaves
7. Find diameter of BST
8. Check if BST is balanced

---

## 📝 Lab Exercise Checklist

- [ ] Implement all BST operations
- [ ] Test insertion in various orders
- [ ] Verify BST property
- [ ] Test all three deletion cases
- [ ] Implement all traversals
- [ ] Calculate tree statistics
- [ ] Handle edge cases
- [ ] Visualize tree structure

**Happy Coding! 🚀**
