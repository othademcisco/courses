# Chapter 4: Graph Algorithms and Data Structures

## 🎯 Learning Objectives
- Master Breadth-First Search (BFS) and its applications
- Understand Dijkstra's Single Source Shortest Path algorithm
- Implement heaps and priority queues efficiently
- Analyze graph algorithms using appropriate data structures
- Apply BFS for shortest paths in unweighted graphs

---

## 4.1 Graph Representation and Basics

### 📚 **Graph Terminology**

```mermaid
graph TD
    A((A)) -->|5| B((B))
    A -->|3| C((C))
    B -->|2| D((D))
    C -->|1| D
    C -->|4| E((E))
    D -->|6| E
    
    subgraph "Graph Components"
    F[Vertices: V = {A,B,C,D,E}]
    G[Edges: E = {(A,B),(A,C),(B,D),(C,D),(C,E),(D,E)}]
    H[Weights: w(A,B)=5, w(A,C)=3, ...]
    end
```

### 💻 **Graph Representation in C**

```c
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_VERTICES 100
#define INF INT_MAX

// Adjacency List representation
typedef struct EdgeNode {
    int vertex;
    int weight;
    struct EdgeNode* next;
} EdgeNode;

typedef struct {
    EdgeNode* head[MAX_VERTICES];
    int num_vertices;
    int num_edges;
} Graph;

// Create new edge node
EdgeNode* create_edge_node(int vertex, int weight) {
    EdgeNode* node = (EdgeNode*)malloc(sizeof(EdgeNode));
    node->vertex = vertex;
    node->weight = weight;
    node->next = NULL;
    return node;
}

// Initialize graph
Graph* create_graph(int vertices) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->num_vertices = vertices;
    graph->num_edges = 0;
    
    for (int i = 0; i < vertices; i++) {
        graph->head[i] = NULL;
    }
    
    return graph;
}

// Add edge to graph
void add_edge(Graph* graph, int src, int dest, int weight) {
    // Add edge from src to dest
    EdgeNode* node = create_edge_node(dest, weight);
    node->next = graph->head[src];
    graph->head[src] = node;
    
    // For undirected graph, add edge from dest to src
    node = create_edge_node(src, weight);
    node->next = graph->head[dest];  
    graph->head[dest] = node;
    
    graph->num_edges++;
}

// Print graph
void print_graph(Graph* graph) {
    printf("Graph Adjacency List:\n");
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("Vertex %d: ", i);
        EdgeNode* current = graph->head[i];
        while (current) {
            printf("-> %d(w:%d) ", current->vertex, current->weight);
            current = current->next;
        }
        printf("\n");
    }
    printf("\n");
}
```

---

## 4.2 Breadth-First Search (BFS)

### 📚 **Algorithm Overview**
BFS explores vertices level by level, discovering all vertices at distance k before discovering any vertex at distance k+1.

```mermaid
graph TD
    subgraph "BFS Tree from vertex 0"
    A[0: Level 0]
    B[1: Level 1] 
    C[2: Level 1]
    D[3: Level 2]
    E[4: Level 2] 
    F[5: Level 3]
    
    A --> B
    A --> C
    B --> D
    C --> E
    D --> F
    end
    
    subgraph "Queue State During BFS"
    G["Initial: [0]"]
    H["Step 1: [1,2] (after processing 0)"]
    I["Step 2: [2,3] (after processing 1)"]
    J["Step 3: [3,4] (after processing 2)"]
    K["Step 4: [4,5] (after processing 3)"]
    end
```

### 💻 **BFS Implementation with Complete Analysis**

```c
#include <stdio.h>
#include <stdbool.h>

// Queue implementation for BFS
typedef struct {
    int items[MAX_VERTICES];
    int front, rear;
} Queue;

void init_queue(Queue* q) {
    q->front = -1;
    q->rear = -1;
}

bool is_empty(Queue* q) {
    return q->front == -1;
}

void enqueue(Queue* q, int value) {
    if (q->front == -1) {
        q->front = 0;
    }
    q->rear++;
    q->items[q->rear] = value;
}

int dequeue(Queue* q) {
    int item = q->items[q->front];
    q->front++;
    if (q->front > q->rear) {
        q->front = q->rear = -1;
    }
    return item;
}

// BFS with detailed tracing
void bfs_trace(Graph* graph, int start_vertex) {
    bool visited[MAX_VERTICES] = {false};
    int distance[MAX_VERTICES];
    int parent[MAX_VERTICES];
    Queue q;
    
    // Initialize arrays
    for (int i = 0; i < graph->num_vertices; i++) {
        distance[i] = INF;
        parent[i] = -1;
    }
    
    init_queue(&q);
    
    // Start BFS
    visited[start_vertex] = true;
    distance[start_vertex] = 0;
    enqueue(&q, start_vertex);
    
    printf("=== BFS Trace from vertex %d ===\n", start_vertex);
    printf("Step\tQueue\t\tVertex\tNeighbors Discovered\n");
    printf("----\t-----\t\t------\t------------------\n");
    
    int step = 0;
    while (!is_empty(&q)) {
        int current_vertex = dequeue(&q);
        
        printf("%d\t", step++);
        
        // Print current queue state
        printf("[");
        if (!is_empty(&q)) {
            for (int i = q.front; i <= q.rear; i++) {
                printf("%d", q.items[i]);
                if (i < q.rear) printf(",");
            }
        }
        printf("]\t\t%d\t", current_vertex);
        
        // Explore neighbors
        EdgeNode* neighbor = graph->head[current_vertex];
        bool found_new = false;
        
        while (neighbor) {
            if (!visited[neighbor->vertex]) {
                visited[neighbor->vertex] = true;
                distance[neighbor->vertex] = distance[current_vertex] + 1;
                parent[neighbor->vertex] = current_vertex;
                enqueue(&q, neighbor->vertex);
                
                if (found_new) printf(",");
                printf("%d", neighbor->vertex);
                found_new = true;
            }
            neighbor = neighbor->next;
        }
        
        if (!found_new) printf("none");
        printf("\n");
    }
    
    printf("\n=== BFS Results ===\n");
    printf("Vertex\tDistance\tParent\tPath from %d\n", start_vertex);
    printf("------\t--------\t------\t--------\n");
    
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("%d\t", i);
        if (distance[i] == INF) {
            printf("∞\t\t-\tNo path\n");
        } else {
            printf("%d\t\t%d\t", distance[i], parent[i]);
            print_path(parent, start_vertex, i);
            printf("\n");
        }
    }
}

// Print path from source to destination using parent array
void print_path(int parent[], int source, int dest) {
    if (dest == source) {
        printf("%d", source);
        return;
    }
    
    if (parent[dest] == -1) {
        printf("No path");
        return;
    }
    
    print_path(parent, source, parent[dest]);
    printf(" -> %d", dest);
}

// BFS for shortest path in unweighted graph
int bfs_shortest_path(Graph* graph, int source, int destination) {
    if (source == destination) return 0;
    
    bool visited[MAX_VERTICES] = {false};
    int distance[MAX_VERTICES];
    Queue q;
    
    for (int i = 0; i < graph->num_vertices; i++) {
        distance[i] = INF;
    }
    
    init_queue(&q);
    visited[source] = true;
    distance[source] = 0;
    enqueue(&q, source);
    
    while (!is_empty(&q)) {
        int current = dequeue(&q);
        
        EdgeNode* neighbor = graph->head[current];
        while (neighbor) {
            if (!visited[neighbor->vertex]) {
                visited[neighbor->vertex] = true;
                distance[neighbor->vertex] = distance[current] + 1;
                enqueue(&q, neighbor->vertex);
                
                if (neighbor->vertex == destination) {
                    return distance[destination];
                }
            }
            neighbor = neighbor->next;
        }
    }
    
    return -1;  // No path found
}
```

### 📊 **BFS Time and Space Complexity Analysis**

**Time Complexity: O(V + E)**
```
- Each vertex is visited exactly once: O(V)
- Each edge is examined exactly twice (once from each endpoint): O(E)
- Queue operations (enqueue/dequeue): O(1) per operation
- Total: O(V + E)
```

**Space Complexity: O(V)**
```
- Queue: O(V) in worst case (all vertices at same level)
- Visited array: O(V)
- Distance/Parent arrays: O(V)
- Total: O(V)
```

### 🎯 **BFS Applications**

```c
// 1. Check if graph is bipartite
bool is_bipartite(Graph* graph) {
    int color[MAX_VERTICES];
    for (int i = 0; i < graph->num_vertices; i++) {
        color[i] = -1;  // Uncolored
    }
    
    Queue q;
    init_queue(&q);
    
    for (int start = 0; start < graph->num_vertices; start++) {
        if (color[start] == -1) {  // Start BFS from unvisited vertex
            color[start] = 0;
            enqueue(&q, start);
            
            while (!is_empty(&q)) {
                int current = dequeue(&q);
                
                EdgeNode* neighbor = graph->head[current];
                while (neighbor) {
                    if (color[neighbor->vertex] == -1) {
                        color[neighbor->vertex] = 1 - color[current];  // Alternate color
                        enqueue(&q, neighbor->vertex);
                    } else if (color[neighbor->vertex] == color[current]) {
                        return false;  // Same color neighbors - not bipartite
                    }
                    neighbor = neighbor->next;
                }
            }
        }
    }
    
    return true;
}

// 2. Find connected components
int find_connected_components(Graph* graph) {
    bool visited[MAX_VERTICES] = {false};
    int components = 0;
    Queue q;
    
    for (int i = 0; i < graph->num_vertices; i++) {
        if (!visited[i]) {
            components++;
            printf("Component %d: ", components);
            
            init_queue(&q);
            visited[i] = true;
            enqueue(&q, i);
            
            while (!is_empty(&q)) {
                int current = dequeue(&q);
                printf("%d ", current);
                
                EdgeNode* neighbor = graph->head[current];
                while (neighbor) {
                    if (!visited[neighbor->vertex]) {
                        visited[neighbor->vertex] = true;
                        enqueue(&q, neighbor->vertex);
                    }
                    neighbor = neighbor->next;
                }
            }
            printf("\n");
        }
    }
    
    return components;
}
```

---

## 4.3 Heaps and Priority Queues

### 📚 **Binary Heap Properties**

A binary heap is a complete binary tree that satisfies the heap property:
- **Max-heap:** Parent ≥ children
- **Min-heap:** Parent ≤ children

```mermaid
graph TD
    subgraph "Max Heap Example"
    A[16] --> B[14]
    A --> C[10]
    B --> D[8]
    B --> E[7]
    C --> F[9]
    C --> G[3]
    D --> H[2]
    D --> I[4]
    E --> J[1]
    end
    
    subgraph "Array Representation"
    K["Index: 0  1  2  3  4  5  6  7  8  9"]
    L["Value: 16 14 10 8  7  9  3  2  4  1"]
    end
```

### 💻 **Complete Heap Implementation**

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* data;
    int size;
    int capacity;
} MinHeap;

// Heap navigation macros
#define PARENT(i) ((i-1)/2)
#define LEFT(i) (2*i + 1)
#define RIGHT(i) (2*i + 2)

MinHeap* create_heap(int capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->data = (int*)malloc(capacity * sizeof(int));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Min-heapify: maintain heap property downward
void min_heapify(MinHeap* heap, int i) {
    int smallest = i;
    int left = LEFT(i);
    int right = RIGHT(i);
    
    // Find smallest among root, left child, and right child
    if (left < heap->size && heap->data[left] < heap->data[smallest]) {
        smallest = left;
    }
    
    if (right < heap->size && heap->data[right] < heap->data[smallest]) {
        smallest = right;
    }
    
    // If smallest is not root, swap and continue heapifying
    if (smallest != i) {
        printf("Swapping %d and %d\n", heap->data[i], heap->data[smallest]);
        swap(&heap->data[i], &heap->data[smallest]);
        min_heapify(heap, smallest);
    }
}

// Insert element into heap
void heap_insert(MinHeap* heap, int key) {
    if (heap->size >= heap->capacity) {
        printf("Heap overflow\n");
        return;
    }
    
    printf("Inserting %d into heap\n", key);
    
    // Insert at end
    heap->size++;
    int i = heap->size - 1;
    heap->data[i] = key;
    
    // Fix heap property upward (decrease key)
    while (i != 0 && heap->data[PARENT(i)] > heap->data[i]) {
        printf("  Bubbling up: swapping %d with parent %d\n", 
               heap->data[i], heap->data[PARENT(i)]);
        swap(&heap->data[i], &heap->data[PARENT(i)]);
        i = PARENT(i);
    }
    
    print_heap(heap);
}

// Extract minimum element
int extract_min(MinHeap* heap) {
    if (heap->size <= 0) {
        printf("Heap underflow\n");
        return -1;
    }
    
    if (heap->size == 1) {
        heap->size--;
        return heap->data[0];
    }
    
    int root = heap->data[0];
    printf("Extracting minimum: %d\n", root);
    
    // Move last element to root
    heap->data[0] = heap->data[heap->size - 1];
    heap->size--;
    
    // Restore heap property
    printf("  Moving %d to root and heapifying\n", heap->data[0]);
    min_heapify(heap, 0);
    
    print_heap(heap);
    return root;
}

// Decrease key (used in Dijkstra's algorithm)
void decrease_key(MinHeap* heap, int i, int new_key) {
    if (new_key > heap->data[i]) {
        printf("New key is larger than current key\n");
        return;
    }
    
    heap->data[i] = new_key;
    
    // Fix heap property upward
    while (i != 0 && heap->data[PARENT(i)] > heap->data[i]) {
        swap(&heap->data[i], &heap->data[PARENT(i)]);
        i = PARENT(i);
    }
}

void print_heap(MinHeap* heap) {
    printf("Heap: [");
    for (int i = 0; i < heap->size; i++) {
        printf("%d", heap->data[i]);
        if (i < heap->size - 1) printf(", ");
    }
    printf("] (size: %d)\n\n");
}

// Build heap from array in O(n) time
void build_min_heap(MinHeap* heap, int arr[], int n) {
    heap->size = n;
    
    for (int i = 0; i < n; i++) {
        heap->data[i] = arr[i];
    }
    
    printf("=== Building Min Heap ===\n");
    printf("Starting with array: ");
    print_heap(heap);
    
    // Heapify from last non-leaf node to root
    for (int i = (n/2) - 1; i >= 0; i--) {
        printf("Heapifying at index %d (value %d):\n", i, heap->data[i]);
        min_heapify(heap, i);
    }
    
    printf("Final heap: ");
    print_heap(heap);
}
```

### 📊 **Heap Operations Time Complexity**

| Operation | Time Complexity | Description |
|-----------|----------------|-------------|
| `build_heap(arr, n)` | **O(n)** | Build heap from array |
| `insert(key)` | **O(log n)** | Add new element |
| `extract_min()` | **O(log n)** | Remove and return minimum |
| `decrease_key(i, k)` | **O(log n)** | Decrease key at index i |
| `find_min()` | **O(1)** | Return minimum without removing |

### 🔬 **Build Heap Analysis: Why O(n)?**

**Intuitive Proof:**
```c
// Calculate exact number of operations
void analyze_build_heap_cost(int n) {
    printf("=== Build Heap Cost Analysis ===\n");
    printf("n = %d\n", n);
    
    int total_cost = 0;
    int height = (int)log2(n);
    
    printf("Level\tNodes\tMax swaps per node\tMax total swaps\n");
    printf("-----\t-----\t------------------\t---------------\n");
    
    for (int level = 0; level <= height; level++) {
        int nodes_at_level = n / (1 << (level + 1));  // Approximation
        int max_swaps_per_node = level;
        int level_cost = nodes_at_level * max_swaps_per_node;
        
        printf("%d\t%d\t%d\t\t\t%d\n", 
               level, nodes_at_level, max_swaps_per_node, level_cost);
        
        total_cost += level_cost;
    }
    
    printf("\nTotal cost: %d operations\n", total_cost);
    printf("n = %d, so cost is O(n)\n", n);
    
    // Mathematical proof:
    // Cost = Σ(h=0 to log n) (n/2^(h+1)) × h
    //      = n × Σ(h=0 to log n) h/2^(h+1)
    //      = n × (1/2) × Σ(h=0 to ∞) h/2^h    [bounded by infinite series]
    //      = n × (1/2) × 2                      [sum equals 2]
    //      = n
}
```

---

## 4.4 Dijkstra's Single Source Shortest Path

### 📚 **Algorithm Overview**
Dijkstra's algorithm finds shortest paths from a source vertex to all other vertices in a weighted graph with non-negative edge weights.

```mermaid
graph TD
    subgraph "Example Graph"
    A((A)) -->|4| B((B))
    A -->|2| C((C))
    B -->|1| C
    B -->|5| D((D))
    C -->|8| D
    C -->|10| E((E))
    D -->|2| E
    D -->|6| F((F))
    E -->|3| F
    end
    
    subgraph "Dijkstra's Process"
    G["Step 1: d[A]=0, all others=∞"]
    H["Step 2: Relax A's neighbors"]
    I["Step 3: Extract min, relax neighbors"]
    J["Step 4: Continue until all processed"]
    end
```

### 💻 **Dijkstra's Algorithm Implementation**

```c
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

// Priority queue element for Dijkstra's
typedef struct {
    int vertex;
    int distance;
} PQElement;

typedef struct {
    PQElement* data;
    int size;
    int capacity;
} PriorityQueue;

PriorityQueue* create_priority_queue(int capacity) {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->data = (PQElement*)malloc(capacity * sizeof(PQElement));
    pq->size = 0;
    pq->capacity = capacity;
    return pq;
}

// Min-heap operations for priority queue
void pq_swap(PQElement* a, PQElement* b) {
    PQElement temp = *a;
    *a = *b;
    *b = temp;
}

void pq_heapify(PriorityQueue* pq, int i) {
    int smallest = i;
    int left = LEFT(i);
    int right = RIGHT(i);
    
    if (left < pq->size && pq->data[left].distance < pq->data[smallest].distance) {
        smallest = left;
    }
    
    if (right < pq->size && pq->data[right].distance < pq->data[smallest].distance) {
        smallest = right;
    }
    
    if (smallest != i) {
        pq_swap(&pq->data[i], &pq->data[smallest]);
        pq_heapify(pq, smallest);
    }
}

void pq_insert(PriorityQueue* pq, int vertex, int distance) {
    if (pq->size >= pq->capacity) return;
    
    pq->size++;
    int i = pq->size - 1;
    pq->data[i].vertex = vertex;
    pq->data[i].distance = distance;
    
    // Bubble up
    while (i != 0 && pq->data[PARENT(i)].distance > pq->data[i].distance) {
        pq_swap(&pq->data[i], &pq->data[PARENT(i)]);
        i = PARENT(i);
    }
}

PQElement extract_min_pq(PriorityQueue* pq) {
    PQElement min_element = pq->data[0];
    pq->data[0] = pq->data[pq->size - 1];
    pq->size--;
    pq_heapify(pq, 0);
    return min_element;
}

bool is_pq_empty(PriorityQueue* pq) {
    return pq->size == 0;
}

// Main Dijkstra's algorithm with detailed trace
void dijkstra(Graph* graph, int source) {
    int distance[MAX_VERTICES];
    int parent[MAX_VERTICES];
    bool visited[MAX_VERTICES];
    PriorityQueue* pq = create_priority_queue(graph->num_vertices * graph->num_vertices);
    
    // Initialize distances and parent array
    for (int i = 0; i < graph->num_vertices; i++) {
        distance[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }
    
    distance[source] = 0;
    pq_insert(pq, source, 0);
    
    printf("=== Dijkstra's Algorithm Trace from vertex %d ===\n", source);
    printf("Step\tExtract\tDistance\tRelax Neighbors\t\tQueue State\n");
    printf("----\t-------\t--------\t---------------\t\t-----------\n");
    
    int step = 0;
    while (!is_pq_empty(pq)) {
        PQElement current = extract_min_pq(pq);
        int u = current.vertex;
        
        if (visited[u]) continue;  // Skip if already processed
        visited[u] = true;
        
        printf("%d\t%d\t%d\t\t", step++, u, distance[u]);
        
        // Relax all neighbors of u
        EdgeNode* neighbor = graph->head[u];
        bool relaxed_any = false;
        
        while (neighbor) {
            int v = neighbor->vertex;
            int weight = neighbor->weight;
            
            if (!visited[v] && distance[u] != INF && 
                distance[u] + weight < distance[v]) {
                
                int old_distance = distance[v];
                distance[v] = distance[u] + weight;
                parent[v] = u;
                pq_insert(pq, v, distance[v]);
                
                if (relaxed_any) printf(", ");
                printf("%d(%d->%d)", v, old_distance, distance[v]);
                relaxed_any = true;
            }
            neighbor = neighbor->next;
        }
        
        if (!relaxed_any) printf("none");
        
        // Print current queue state
        printf("\t\t[");
        for (int i = 0; i < pq->size; i++) {
            printf("%d:%d", pq->data[i].vertex, pq->data[i].distance);
            if (i < pq->size - 1) printf(", ");
        }
        printf("]\n");
    }
    
    printf("\n=== Final Shortest Paths ===\n");
    printf("Vertex\tDistance\tPath from %d\n", source);
    printf("------\t--------\t--------\n");
    
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("%d\t", i);
        if (distance[i] == INF) {
            printf("∞\t\tNo path\n");
        } else {
            printf("%d\t\t", distance[i]);
            print_path(parent, source, i);
            printf("\n");
        }
    }
    
    free(pq->data);
    free(pq);
}

// Optimized version using decrease-key operation
void dijkstra_with_decrease_key(Graph* graph, int source) {
    int distance[MAX_VERTICES];
    int parent[MAX_VERTICES];
    bool in_queue[MAX_VERTICES];
    int heap_index[MAX_VERTICES];  // Maps vertex to heap index
    
    // Custom priority queue supporting decrease-key
    typedef struct {
        int vertex;
        int distance;
    } HeapNode;
    
    HeapNode heap[MAX_VERTICES];
    int heap_size = 0;
    
    // Initialize
    for (int i = 0; i < graph->num_vertices; i++) {
        distance[i] = INF;
        parent[i] = -1;
        in_queue[i] = true;
        heap_index[i] = i;
        heap[i].vertex = i;
        heap[i].distance = INF;
    }
    
    distance[source] = 0;
    heap[source].distance = 0;
    heap_size = graph->num_vertices;
    
    // Build min-heap
    for (int i = heap_size/2 - 1; i >= 0; i--) {
        // Heapify operations with index tracking
        // (Implementation details for decrease-key support)
    }
    
    printf("=== Optimized Dijkstra with Decrease-Key ===\n");
    // Main algorithm loop with decrease-key optimization
    // (Similar to above but uses decrease-key instead of multiple insertions)
}
```

### 📊 **Dijkstra's Time Complexity Analysis**

**Implementation Variants:**

| Priority Queue | Extract-Min | Decrease-Key | Total Time |
|----------------|-------------|--------------|------------|
| **Array** | O(V) | O(1) | **O(V²)** |
| **Binary Heap** | O(log V) | O(log V) | **O((V + E) log V)** |
| **Fibonacci Heap** | O(log V) | O(1) amortized | **O(E + V log V)** |

**Detailed Analysis for Binary Heap:**
```
Extract-Min operations: V times × O(log V) = O(V log V)
Decrease-Key operations: At most E times × O(log V) = O(E log V)
Total: O((V + E) log V)
```

### 🔬 **Correctness Proof of Dijkstra's Algorithm**

**Theorem:** Dijkstra's algorithm correctly computes shortest paths from source to all vertices.

**Proof by Induction:**

**Invariant:** When a vertex u is extracted from priority queue, d[u] = δ(s, u) (optimal distance).

**Base Case:** First vertex extracted is source s with d[s] = 0 = δ(s, s). ✓

**Inductive Step:** Suppose invariant holds for all previously extracted vertices. Let u be the next vertex extracted.

- Assume for contradiction that d[u] > δ(s, u)
- Let P be a shortest path from s to u
- Let y be the first vertex on P that hasn't been extracted yet
- Let x be the predecessor of y on P

```
s ──────→ x → y ──────→ u
  (extracted)   (not extracted)
```

Since x was extracted: d[x] = δ(s, x)

When x was extracted, edge (x,y) was relaxed:
d[y] ≤ d[x] + w(x,y) = δ(s, x) + w(x,y) = δ(s, y)

Since all weights are non-negative: δ(s, y) ≤ δ(s, u)

Therefore: d[y] ≤ δ(s, y) ≤ δ(s, u) < d[u]

But this contradicts that u was extracted before y (should have smaller distance).

Therefore: d[u] = δ(s, u) ✓

### 🚫 **Why Dijkstra Fails with Negative Weights**

```c
// Example showing failure with negative edges
void demonstrate_negative_weight_failure() {
    printf("=== Why Dijkstra Fails with Negative Weights ===\n");
    printf("Graph: A --5--> B\n");
    printf("       A --2--> C --(-10)--> B\n");
    printf("\n");
    
    printf("Dijkstra's execution:\n");
    printf("1. Extract A: d[A]=0\n");
    printf("2. Relax A->B: d[B]=5, A->C: d[C]=2\n");
    printf("3. Extract C: d[C]=2 (minimum)\n");
    printf("4. Relax C->B: d[B]=2+(-10)=-8\n");
    printf("5. Extract B: d[B]=-8\n");
    printf("\n");
    printf("Problem: B was already 'finalized' with d[B]=5\n");
    printf("But optimal distance is actually -8!\n");
    printf("Dijkstra assumes once extracted, distance is final.\n");
}
```

---

## 4.5 Applications and Advanced Topics

### 🎯 **Single-Source Shortest Paths Comparison**

```c
// Comparison of SSSP algorithms
void compare_sssp_algorithms() {
    printf("=== Single-Source Shortest Path Algorithms ===\n\n");
    
    printf("Algorithm\t\tTime Complexity\t\tEdge Weights\tUse Case\n");
    printf("---------\t\t---------------\t\t------------\t--------\n");
    printf("BFS\t\t\tO(V + E)\t\tUnweighted\tShortest hops\n");
    printf("Dijkstra\t\tO((V+E) log V)\t\tNon-negative\tGPS, Networks\n");
    printf("Bellman-Ford\t\tO(VE)\t\t\tAny (detects -ve)\tCurrency arbitrage\n");
    printf("DAG Shortest Path\tO(V + E)\t\tAny\t\tProject scheduling\n");
    printf("\n");
    
    printf("When to use each:\n");
    printf("• BFS: Unweighted graphs, finding minimum hops\n");
    printf("• Dijkstra: Non-negative weights, general shortest path\n");
    printf("• Bellman-Ford: Negative weights possible, need to detect negative cycles\n");
    printf("• DAG: Directed acyclic graphs with any weights\n");
}
```

### 🌐 **Real-World Applications**

```c
// GPS Navigation system using Dijkstra's
typedef struct {
    double latitude, longitude;
    char name[50];
} Location;

typedef struct {
    int from, to;
    double distance;
    double time;  // Travel time considering traffic
    char road_type[20];
} Road;

// Simplified GPS shortest path
void gps_shortest_path(Location locations[], Road roads[], int num_locations, 
                      int num_roads, int start, int destination) {
    printf("=== GPS Navigation: %s to %s ===\n", 
           locations[start].name, locations[destination].name);
    
    // Build graph from road network
    Graph* road_network = create_graph(num_locations);
    
    for (int i = 0; i < num_roads; i++) {
        // Use travel time as weight for shortest time path
        int weight = (int)(roads[i].time * 100);  // Convert to integer
        add_edge(road_network, roads[i].from, roads[i].to, weight);
    }
    
    // Run Dijkstra's to find shortest path
    dijkstra(road_network, start);
    
    printf("Route found with minimum travel time\n");
}

// Network routing protocol
void network_routing_simulation() {
    printf("=== Network Routing Simulation ===\n");
    printf("Routers use modified Dijkstra's for OSPF protocol:\n");
    printf("• Edge weights = link costs (latency, bandwidth, etc.)\n");
    printf("• Each router maintains topology database\n");  
    printf("• Shortest path tree computed for each destination\n");
    printf("• Routing table updated based on shortest paths\n");
}
```

---

## 📋 Summary and Key Takeaways

### 🎯 **Algorithm Selection Guide**

| Problem | Algorithm | Time | When to Use |
|---------|-----------|------|-------------|
| Unweighted shortest path | BFS | O(V + E) | Simple, guaranteed optimal |
| Non-negative weighted | Dijkstra | O((V+E) log V) | Most common case |
| Negative weights | Bellman-Ford | O(VE) | Currency, arbitrage detection |
| All-pairs shortest path | Floyd-Warshall | O(V³) | Dense graphs, small V |

### 🔑 **Key Insights**

1. **BFS Properties:**
   - Explores level by level
   - Optimal for unweighted graphs
   - Can detect bipartiteness, find connected components

2. **Dijkstra's Properties:**
   - Greedy algorithm (locally optimal choices)
   - Requires non-negative weights
   - Priority queue implementation crucial for efficiency

3. **Heap Operations:**
   - Build-heap is O(n), not O(n log n)
   - Decrease-key enables efficient priority updates
   - Choice of heap affects overall algorithm complexity

### 📊 **Performance Considerations**

1. **Graph Density:**
   - Sparse graphs (E ≈ V): Binary heap Dijkstra
   - Dense graphs (E ≈ V²): Array-based Dijkstra

2. **Implementation Details:**
   - Adjacency list vs matrix
   - Priority queue implementation
   - Handling duplicate entries vs decrease-key

---

## 🧪 Practice Problems

### Problem 1: Modified BFS
Find shortest path that visits at most k edges.

### Problem 2: Dijkstra Variants
Implement Dijkstra's for finding shortest path with exactly k edges.

### Problem 3: Heap Applications
Use heap to find k closest points to origin.

### Problem 4: Graph Algorithms
Detect negative cycles using modified Dijkstra's approach.

---

**Next Chapter:** [Greedy vs Dynamic Programming →](06_greedy_vs_dynamic.md)

---
*These graph algorithms and data structures form the foundation for understanding more complex algorithmic paradigms.*