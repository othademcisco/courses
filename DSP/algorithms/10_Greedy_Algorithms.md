# Greedy Algorithms - Optimization Paradigm

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Greedy Choice Property](#greedy-choice-property)
3. [Classic Problems](#classic-problems)
4. [When Greedy Works](#when-greedy-works)
5. [Practice Problems](#practice-problems)

---

## Introduction

**Greedy Algorithm** makes locally optimal choices at each step, hoping to find a global optimum.

### Key Idea

- Make the best choice at current step
- Never reconsider previous choices
- Hope local optimum leads to global optimum

---

## Greedy Choice Property

A problem has greedy choice property if:

1. **Optimal Substructure**: Optimal solution contains optimal solutions to subproblems
2. **Greedy Choice**: Locally optimal choice leads to globally optimal solution

---

## Classic Problems

### 1. Activity Selection Problem

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int start;
    int finish;
} Activity;

int compare(const void *a, const void *b) {
    return ((Activity*)a)->finish - ((Activity*)b)->finish;
}

/**
 * Activity Selection - Greedy Algorithm
 * Select maximum number of non-overlapping activities
 * Time: O(n log n)
 */
void activitySelection(Activity arr[], int n) {
    // Sort by finish time
    qsort(arr, n, sizeof(Activity), compare);
    
    printf("Selected activities:\n");
    
    int i = 0;
    printf("Activity: (%d, %d)\n", arr[i].start, arr[i].finish);
    
    // Greedily select activities
    for (int j = 1; j < n; j++) {
        if (arr[j].start >= arr[i].finish) {
            printf("Activity: (%d, %d)\n", arr[j].start, arr[j].finish);
            i = j;
        }
    }
}

int main() {
    Activity arr[] = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, 
                      {3, 9}, {5, 9}, {6, 10}, {8, 11}, 
                      {8, 12}, {2, 14}, {12, 16}};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    activitySelection(arr, n);
    
    return 0;
}
```

### 2. Fractional Knapsack

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
    int weight;
} Item;

int compare(const void *a, const void *b) {
    double r1 = (double)((Item*)a)->value / ((Item*)a)->weight;
    double r2 = (double)((Item*)b)->value / ((Item*)b)->weight;
    return (r2 > r1) ? 1 : -1;
}

/**
 * Fractional Knapsack - Greedy Algorithm
 * Time: O(n log n)
 */
double fractionalKnapsack(int W, Item arr[], int n) {
    // Sort by value/weight ratio
    qsort(arr, n, sizeof(Item), compare);
    
    int currentWeight = 0;
    double totalValue = 0.0;
    
    for (int i = 0; i < n; i++) {
        // If can take whole item
        if (currentWeight + arr[i].weight <= W) {
            currentWeight += arr[i].weight;
            totalValue += arr[i].value;
        } else {
            // Take fraction
            int remaining = W - currentWeight;
            totalValue += arr[i].value * ((double)remaining / arr[i].weight);
            break;
        }
    }
    
    return totalValue;
}

int main() {
    Item arr[] = {{60, 10}, {100, 20}, {120, 30}};
    int n = sizeof(arr) / sizeof(arr[0]);
    int W = 50;
    
    printf("Maximum value: %.2f\n", fractionalKnapsack(W, arr, n));
    
    return 0;
}
```

### 3. Huffman Coding

```c
#include <stdio.h>
#include <stdlib.h>

#define MAX_TREE_HT 100

typedef struct MinHeapNode {
    char data;
    unsigned freq;
    struct MinHeapNode *left, *right;
} MinHeapNode;

typedef struct MinHeap {
    unsigned size;
    unsigned capacity;
    MinHeapNode **array;
} MinHeap;

MinHeapNode* createNode(char data, unsigned freq) {
    MinHeapNode *temp = (MinHeapNode*)malloc(sizeof(MinHeapNode));
    temp->left = temp->right = NULL;
    temp->data = data;
    temp->freq = freq;
    return temp;
}

MinHeap* createMinHeap(unsigned capacity) {
    MinHeap *minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (MinHeapNode**)malloc(minHeap->capacity * sizeof(MinHeapNode*));
    return minHeap;
}

void swapMinHeapNode(MinHeapNode **a, MinHeapNode **b) {
    MinHeapNode *t = *a;
    *a = *b;
    *b = t;
}

void minHeapify(MinHeap *minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;
    
    if (left < minHeap->size && 
        minHeap->array[left]->freq < minHeap->array[smallest]->freq)
        smallest = left;
    
    if (right < minHeap->size && 
        minHeap->array[right]->freq < minHeap->array[smallest]->freq)
        smallest = right;
    
    if (smallest != idx) {
        swapMinHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

MinHeapNode* extractMin(MinHeap *minHeap) {
    MinHeapNode *temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

void insertMinHeap(MinHeap *minHeap, MinHeapNode *minHeapNode) {
    ++minHeap->size;
    int i = minHeap->size - 1;
    
    while (i && minHeapNode->freq < minHeap->array[(i - 1) / 2]->freq) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = minHeapNode;
}

void buildMinHeap(MinHeap *minHeap) {
    int n = minHeap->size - 1;
    for (int i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

/**
 * Huffman Coding - Greedy Algorithm
 * Build optimal prefix code
 * Time: O(n log n)
 */
MinHeapNode* buildHuffmanTree(char data[], int freq[], int size) {
    MinHeapNode *left, *right, *top;
    MinHeap *minHeap = createMinHeap(size);
    
    for (int i = 0; i < size; ++i)
        minHeap->array[i] = createNode(data[i], freq[i]);
    
    minHeap->size = size;
    buildMinHeap(minHeap);
    
    while (minHeap->size != 1) {
        left = extractMin(minHeap);
        right = extractMin(minHeap);
        
        top = createNode('$', left->freq + right->freq);
        top->left = left;
        top->right = right;
        
        insertMinHeap(minHeap, top);
    }
    
    return extractMin(minHeap);
}

void printCodes(MinHeapNode *root, int arr[], int top) {
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1);
    }
    
    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1);
    }
    
    if (!root->left && !root->right) {
        printf("%c: ", root->data);
        for (int i = 0; i < top; ++i)
            printf("%d", arr[i]);
        printf("\n");
    }
}

void HuffmanCodes(char data[], int freq[], int size) {
    MinHeapNode *root = buildHuffmanTree(data, freq, size);
    int arr[MAX_TREE_HT], top = 0;
    printCodes(root, arr, top);
}

int main() {
    char arr[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int freq[] = {5, 9, 12, 13, 16, 45};
    int size = sizeof(arr) / sizeof(arr[0]);
    
    printf("Huffman Codes:\n");
    HuffmanCodes(arr, freq, size);
    
    return 0;
}
```

### 4. Dijkstra's Shortest Path

```c
#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define V 9

int minDistance(int dist[], bool sptSet[]) {
    int min = INT_MAX, min_index;
    
    for (int v = 0; v < V; v++) {
        if (!sptSet[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

/**
 * Dijkstra's Algorithm - Greedy Approach
 * Find shortest path from source to all vertices
 * Time: O(V²)
 */
void dijkstra(int graph[V][V], int src) {
    int dist[V];
    bool sptSet[V];
    
    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        sptSet[i] = false;
    }
    
    dist[src] = 0;
    
    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, sptSet);
        sptSet[u] = true;
        
        for (int v = 0; v < V; v++) {
            if (!sptSet[v] && graph[u][v] && 
                dist[u] != INT_MAX && 
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
    
    printf("Vertex\tDistance from Source\n");
    for (int i = 0; i < V; i++)
        printf("%d\t%d\n", i, dist[i]);
}
```

### 5. Job Sequencing Problem

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    char id;
    int deadline;
    int profit;
} Job;

int compare(const void *a, const void *b) {
    return ((Job*)b)->profit - ((Job*)a)->profit;
}

/**
 * Job Sequencing - Greedy Algorithm
 * Maximize profit with deadlines
 * Time: O(n²)
 */
void jobSequencing(Job arr[], int n) {
    // Sort by profit (descending)
    qsort(arr, n, sizeof(Job), compare);
    
    int result[n];
    bool slot[n];
    
    for (int i = 0; i < n; i++)
        slot[i] = false;
    
    int totalProfit = 0;
    
    for (int i = 0; i < n; i++) {
        // Find slot for this job
        for (int j = arr[i].deadline - 1; j >= 0; j--) {
            if (!slot[j]) {
                result[j] = i;
                slot[j] = true;
                totalProfit += arr[i].profit;
                break;
            }
        }
    }
    
    printf("Sequence of jobs: ");
    for (int i = 0; i < n; i++) {
        if (slot[i])
            printf("%c ", arr[result[i]].id);
    }
    printf("\nTotal profit: %d\n", totalProfit);
}

int main() {
    Job arr[] = {{'a', 2, 100}, {'b', 1, 19}, {'c', 2, 27},
                 {'d', 1, 25}, {'e', 3, 15}};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    jobSequencing(arr, n);
    
    return 0;
}
```

---

## When Greedy Works

Greedy algorithms work when problem has:

1. **Greedy Choice Property**: Local optimum leads to global
2. **Optimal Substructure**: Problem can be broken down

### Works For

- Activity Selection
- Fractional Knapsack
- Huffman Coding
- Minimum Spanning Tree (Prim's, Kruskal's)
- Dijkstra's Shortest Path

### Doesn't Work For

- 0/1 Knapsack (need dynamic programming)
- Longest Path (need exhaustive search)
- Traveling Salesman (NP-hard)

---

## Practice Problems

1. **Coin change (greedy doesn't always work!)**
2. **Minimum platforms needed**
3. **Minimize cash flow**
4. **Connect ropes with minimum cost**
5. **Jump game**
6. **Gas station circular tour**

---

**Previous**: [← Divide & Conquer](09_Divide_And_Conquer.md) | **Next**: [Backtracking →](11_Backtracking.md)

*📌 Greedy is fast but doesn't always give optimal solution—verify it works!*
