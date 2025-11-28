# Chapter 6: Minimum Spanning Trees and Union-Find

## 🎯 Learning Objectives
- Understand Minimum Spanning Tree (MST) properties and applications
- Master Kruskal's algorithm and its implementation
- Implement Union-Find data structure with optimizations
- Analyze Prim's algorithm and compare MST algorithms
- Apply MST concepts to real-world network problems

---

## 6.1 Minimum Spanning Tree Fundamentals

### 📚 **Definitions and Properties**

**Spanning Tree:** A subgraph that connects all vertices with exactly n-1 edges (no cycles)
**Minimum Spanning Tree:** Spanning tree with minimum total edge weight

```mermaid
graph TD
    subgraph "Original Graph"
    A((A)) -->|4| B((B))
    A -->|2| C((C))
    A -->|1| D((D))
    B -->|3| C
    B -->|5| E((E))
    C -->|6| D
    C -->|7| E
    D -->|8| E
    end
    
    subgraph "MST (weight=15)"
    F((A)) -->|1| G((D))
    F -->|2| H((C))
    F -->|4| I((B))
    I -->|3| H
    I -->|5| J((E))
    end
```

### 🔬 **MST Properties**

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Edge structure for MST algorithms
typedef struct {
    int src, dest, weight;
} Edge;

typedef struct {
    int vertices, edges;
    Edge* edge_list;
} Graph;

Graph* create_graph(int vertices, int edges) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->vertices = vertices;
    graph->edges = edges;
    graph->edge_list = (Edge*)malloc(edges * sizeof(Edge));
    return graph;
}

void add_edge(Graph* graph, int index, int src, int dest, int weight) {
    graph->edge_list[index].src = src;
    graph->edge_list[index].dest = dest;
    graph->edge_list[index].weight = weight;
}

// Fundamental MST properties
void demonstrate_mst_properties() {
    printf("=== MST Properties ===\n\n");
    
    printf("1. UNIQUENESS:\n");
    printf("   • If all edge weights are distinct → MST is unique\n");
    printf("   • If some edges have same weight → multiple MSTs possible\n\n");
    
    printf("2. CUT PROPERTY (Foundation of MST algorithms):\n");
    printf("   • For any cut (S, V-S), the minimum weight edge crossing\n");
    printf("     the cut is in some MST\n");
    printf("   • This justifies both Kruskal's and Prim's algorithms\n\n");
    
    printf("3. CYCLE PROPERTY:\n");
    printf("   • For any cycle, the maximum weight edge in the cycle\n");
    printf("     is NOT in any MST (can be safely removed)\n\n");
    
    printf("4. MST WEIGHT BOUNDS:\n");
    printf("   • If graph has n vertices: MST has exactly n-1 edges\n");
    printf("   • MST weight ≤ weight of any other spanning tree\n");
    printf("   • In complete graph: MST uses O(V) edges from O(V²) available\n");
}
```

---

## 6.2 Union-Find Data Structure

### 📚 **Basic Union-Find Implementation**

```c
#include <stdio.h>

// Basic Union-Find structure
typedef struct {
    int* parent;
    int* rank;      // For union by rank optimization
    int* size;      // For union by size optimization  
    int num_sets;   // Number of disjoint sets
    int capacity;   // Maximum number of elements
} UnionFind;

UnionFind* create_union_find(int n) {
    UnionFind* uf = (UnionFind*)malloc(sizeof(UnionFind));
    uf->parent = (int*)malloc(n * sizeof(int));
    uf->rank = (int*)malloc(n * sizeof(int));
    uf->size = (int*)malloc(n * sizeof(int));
    uf->num_sets = n;
    uf->capacity = n;
    
    // Initialize: each element is its own parent (disjoint sets)
    for (int i = 0; i < n; i++) {
        uf->parent[i] = i;
        uf->rank[i] = 0;
        uf->size[i] = 1;
    }
    
    return uf;
}

// Basic find operation
int find_basic(UnionFind* uf, int x) {
    if (uf->parent[x] != x) {
        uf->parent[x] = find_basic(uf, uf->parent[x]); // Path compression
    }
    return uf->parent[x];
}

// Union by rank optimization
void union_by_rank(UnionFind* uf, int x, int y) {
    int root_x = find_basic(uf, x);
    int root_y = find_basic(uf, y);
    
    if (root_x == root_y) return; // Already in same set
    
    // Union by rank: attach shorter tree under root of taller tree
    if (uf->rank[root_x] < uf->rank[root_y]) {
        uf->parent[root_x] = root_y;
    } else if (uf->rank[root_x] > uf->rank[root_y]) {
        uf->parent[root_y] = root_x;
    } else {
        uf->parent[root_y] = root_x;
        uf->rank[root_x]++; // Increase rank only when trees have equal rank
    }
    
    uf->num_sets--;
}

// Union by size optimization  
void union_by_size(UnionFind* uf, int x, int y) {
    int root_x = find_basic(uf, x);
    int root_y = find_basic(uf, y);
    
    if (root_x == root_y) return;
    
    // Attach smaller tree under root of larger tree
    if (uf->size[root_x] < uf->size[root_y]) {
        uf->parent[root_x] = root_y;
        uf->size[root_y] += uf->size[root_x];
    } else {
        uf->parent[root_y] = root_x;
        uf->size[root_x] += uf->size[root_y];
    }
    
    uf->num_sets--;
}

// Check if two elements are in same set
bool is_connected(UnionFind* uf, int x, int y) {
    return find_basic(uf, x) == find_basic(uf, y);
}

void print_union_find_state(UnionFind* uf) {
    printf("Union-Find State:\n");
    printf("Element: ");
    for (int i = 0; i < uf->capacity; i++) {
        printf("%2d ", i);
    }
    printf("\nParent:  ");
    for (int i = 0; i < uf->capacity; i++) {
        printf("%2d ", uf->parent[i]);
    }
    printf("\nRank:    ");
    for (int i = 0; i < uf->capacity; i++) {
        printf("%2d ", uf->rank[i]);
    }
    printf("\nSets: %d\n\n", uf->num_sets);
}
```

### 📊 **Union-Find Analysis and Optimizations**

```c
void analyze_union_find_optimizations() {
    printf("=== Union-Find Optimizations Analysis ===\n\n");
    
    printf("WITHOUT OPTIMIZATIONS:\n");
    printf("• Union: O(1) - just set parent\n");
    printf("• Find: O(n) - worst case linear chain\n");
    printf("• Total for m operations: O(mn)\n\n");
    
    printf("PATH COMPRESSION:\n");
    printf("• During find(x), make every node on path point directly to root\n");
    printf("• Flattens tree structure over time\n");
    printf("• Find becomes nearly O(1) amortized\n\n");
    
    printf("UNION BY RANK:\n");
    printf("• Always attach shorter tree under taller tree\n");
    printf("• Keeps trees balanced (height ≤ log n)\n");
    printf("• Without path compression: O(log n) per operation\n\n");
    
    printf("BOTH OPTIMIZATIONS:\n");
    printf("• Time complexity: O(α(n)) per operation\n");
    printf("• α(n) = inverse Ackermann function\n");
    printf("• α(n) ≤ 4 for all practical values of n\n");
    printf("• Effectively O(1) amortized time!\n\n");
    
    printf("Inverse Ackermann Values:\n");
    printf("n\t\tα(n)\n");
    printf("1-2\t\t1\n");
    printf("3-7\t\t2\n");
    printf("8-2047\t\t3\n");
    printf("2048-2^65536\t4\n");
    printf(">2^65536\t5\n");
}

// Demonstrate path compression effect
void demonstrate_path_compression() {
    printf("=== Path Compression Demonstration ===\n");
    
    UnionFind* uf = create_union_find(6);
    
    // Create a chain: 0->1->2->3->4->5
    printf("Creating chain structure:\n");
    for (int i = 1; i < 6; i++) {
        uf->parent[i-1] = i;
    }
    print_union_find_state(uf);
    
    printf("Before path compression - find(0):\n");
    printf("Path: 0 -> 1 -> 2 -> 3 -> 4 -> 5\n");
    printf("Steps: 5\n\n");
    
    // Perform find(0) with path compression
    int root = find_basic(uf, 0);
    printf("After path compression - find(0):\n");
    print_union_find_state(uf);
    printf("Now all elements point directly to root %d\n", root);
    printf("Future find operations: O(1)\n\n");
    
    free(uf->parent);
    free(uf->rank);
    free(uf->size);
    free(uf);
}
```

### 🔬 **Mathematical Analysis of Union-Find**

```c
void mathematical_analysis_union_find() {
    printf("=== Mathematical Analysis ===\n\n");
    
    printf("RANK PROPERTY:\n");
    printf("If node x has rank r, then subtree rooted at x has ≥ 2^r nodes\n\n");
    
    printf("Proof by induction:\n");
    printf("• Base: New nodes have rank 0, subtree size = 1 = 2^0 ✓\n");
    printf("• Inductive step: rank increases only when merging equal-rank trees\n");
    printf("  - If rank(x) = r increases to r+1\n");
    printf("  - Both subtrees had rank r, so size ≥ 2^r each\n");  
    printf("  - New subtree size ≥ 2^r + 2^r = 2^(r+1) ✓\n\n");
    
    printf("CONSEQUENCE:\n");
    printf("• Maximum rank in n-element set ≤ log₂(n)\n");
    printf("• Tree height ≤ log₂(n)\n");
    printf("• Without path compression: O(log n) per operation\n\n");
    
    printf("AMORTIZED ANALYSIS WITH BOTH OPTIMIZATIONS:\n");
    printf("• Uses potential method and Ackermann hierarchy\n");
    printf("• Key insight: path compression reduces future costs\n");
    printf("• Total cost of m operations on n elements: O(m·α(n))\n");
    printf("• Amortized cost per operation: O(α(n))\n");
}
```

---

## 6.3 Kruskal's Algorithm

### 📚 **Algorithm Overview**

**Kruskal's Strategy:** 
1. Sort all edges by weight
2. Process edges in order, adding edge if it doesn't create cycle
3. Use Union-Find to detect cycles efficiently

```mermaid
graph TD
    A[Sort edges by weight] --> B[Initialize Union-Find]
    B --> C[Process next edge]
    C --> D{Creates cycle?}
    D -->|No| E[Add to MST, Union endpoints]
    D -->|Yes| F[Skip edge]
    E --> G{MST complete?}
    F --> G
    G -->|No| C
    G -->|Yes| H[Return MST]
```

### 💻 **Complete Kruskal's Implementation**

```c
#include <stdio.h>
#include <stdlib.h>

// Edge comparison for sorting
int compare_edges(const void* a, const void* b) {
    Edge* edge1 = (Edge*)a;
    Edge* edge2 = (Edge*)b;
    return edge1->weight - edge2->weight;
}

void kruskals_mst(Graph* graph) {
    printf("=== Kruskal's MST Algorithm ===\n");
    
    // Step 1: Sort edges by weight
    qsort(graph->edge_list, graph->edges, sizeof(Edge), compare_edges);
    
    printf("Sorted edges:\n");
    printf("Edge\tSrc\tDest\tWeight\n");
    printf("----\t---\t----\t------\n");
    for (int i = 0; i < graph->edges; i++) {
        printf("%d\t%d\t%d\t%d\n", i, 
               graph->edge_list[i].src, 
               graph->edge_list[i].dest, 
               graph->edge_list[i].weight);
    }
    printf("\n");
    
    // Step 2: Initialize Union-Find
    UnionFind* uf = create_union_find(graph->vertices);
    
    // Step 3: Process edges and build MST
    Edge mst[graph->vertices - 1]; // MST will have V-1 edges
    int mst_edges = 0;
    int total_weight = 0;
    
    printf("MST Construction:\n");
    printf("Step\tEdge\tWeight\tDecision\tSets\tReason\n");
    printf("----\t----\t------\t--------\t----\t------\n");
    
    for (int i = 0; i < graph->edges && mst_edges < graph->vertices - 1; i++) {
        Edge current_edge = graph->edge_list[i];
        int src_root = find_basic(uf, current_edge.src);
        int dest_root = find_basic(uf, current_edge.dest);
        
        printf("%d\t(%d,%d)\t%d\t", i+1, current_edge.src, current_edge.dest, current_edge.weight);
        
        if (src_root != dest_root) {
            // No cycle - add edge to MST
            mst[mst_edges++] = current_edge;
            total_weight += current_edge.weight;
            union_by_rank(uf, current_edge.src, current_edge.dest);
            
            printf("ACCEPT\t\t%d\tNo cycle\n", uf->num_sets);
        } else {
            // Cycle detected - skip edge
            printf("REJECT\t\t%d\tCreates cycle\n", uf->num_sets);
        }
    }
    
    // Output results
    printf("\n=== MST Result ===\n");
    printf("MST Edges:\n");
    for (int i = 0; i < mst_edges; i++) {
        printf("(%d, %d) weight: %d\n", mst[i].src, mst[i].dest, mst[i].weight);
    }
    printf("Total MST weight: %d\n", total_weight);
    printf("Number of edges in MST: %d\n", mst_edges);
    
    // Cleanup
    free(uf->parent);
    free(uf->rank);
    free(uf->size);
    free(uf);
}

// Demonstration with specific graph
void demonstrate_kruskals() {
    // Create example graph
    Graph* graph = create_graph(5, 8);
    
    // Add edges: (src, dest, weight)
    add_edge(graph, 0, 0, 1, 4);
    add_edge(graph, 1, 0, 2, 2);
    add_edge(graph, 2, 0, 3, 1);
    add_edge(graph, 3, 1, 2, 3);
    add_edge(graph, 4, 1, 4, 5);
    add_edge(graph, 5, 2, 3, 6);
    add_edge(graph, 6, 2, 4, 7);
    add_edge(graph, 7, 3, 4, 8);
    
    printf("Graph:\n");
    printf("Vertices: 0, 1, 2, 3, 4\n");
    printf("Edges with weights:\n");
    for (int i = 0; i < graph->edges; i++) {
        printf("  %d -- %d (weight: %d)\n", 
               graph->edge_list[i].src, 
               graph->edge_list[i].dest, 
               graph->edge_list[i].weight);
    }
    printf("\n");
    
    kruskals_mst(graph);
    
    free(graph->edge_list);
    free(graph);
}
```

### 📊 **Kruskal's Time Complexity Analysis**

```c
void analyze_kruskals_complexity() {
    printf("=== Kruskal's Time Complexity Analysis ===\n\n");
    
    printf("STEP-BY-STEP BREAKDOWN:\n");
    printf("1. Sort edges: O(E log E)\n");
    printf("2. Initialize Union-Find: O(V)\n");
    printf("3. Process each edge:\n");
    printf("   • Find operations: 2 × O(α(V)) per edge\n");
    printf("   • Union operations: At most V-1 × O(α(V))\n");
    printf("   • Total for step 3: O(E · α(V))\n\n");
    
    printf("OVERALL COMPLEXITY:\n");
    printf("T(V,E) = O(E log E) + O(V) + O(E · α(V))\n");
    printf("       = O(E log E)  [dominant term]\n\n");
    
    printf("SINCE E ≤ V² IN SIMPLE GRAPH:\n");
    printf("O(E log E) = O(E log V²) = O(2E log V) = O(E log V)\n\n");
    
    printf("SPACE COMPLEXITY:\n");
    printf("• Edge list: O(E)\n");
    printf("• Union-Find: O(V) \n");
    printf("• MST result: O(V)\n");
    printf("• Total: O(E + V) = O(E) for connected graphs\n\n");
    
    printf("COMPARISON WITH OTHER ALGORITHMS:\n");
    printf("• Kruskal's: O(E log V) - good for sparse graphs\n");
    printf("• Prim's (binary heap): O((V+E) log V) - good for dense graphs\n");
    printf("• Prim's (Fibonacci heap): O(E + V log V) - theoretical optimum\n");
}
```

---

## 6.4 Prim's Algorithm

### 📚 **Algorithm Overview**

**Prim's Strategy:**
1. Start with arbitrary vertex
2. Repeatedly add minimum weight edge connecting MST to non-MST vertex
3. Use priority queue to efficiently find minimum edge

```mermaid
graph TD
    A[Choose starting vertex] --> B[Add to MST set]
    B --> C[Update priorities of neighbors]
    C --> D[Extract minimum edge from priority queue]
    D --> E[Add vertex and edge to MST]
    E --> F{All vertices in MST?}
    F -->|No| C
    F -->|Yes| G[Return MST]
```

### 💻 **Prim's Algorithm Implementation**

```c
#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

// Adjacency list representation for Prim's
typedef struct AdjListNode {
    int vertex;
    int weight;
    struct AdjListNode* next;
} AdjListNode;

typedef struct {
    AdjListNode** array;
    int vertices;
} AdjList;

AdjList* create_adj_list(int vertices) {
    AdjList* graph = (AdjList*)malloc(sizeof(AdjList));
    graph->vertices = vertices;
    graph->array = (AdjListNode**)malloc(vertices * sizeof(AdjListNode*));
    
    for (int i = 0; i < vertices; i++) {
        graph->array[i] = NULL;
    }
    
    return graph;
}

void add_edge_adj_list(AdjList* graph, int src, int dest, int weight) {
    // Add edge from src to dest
    AdjListNode* node = (AdjListNode*)malloc(sizeof(AdjListNode));
    node->vertex = dest;
    node->weight = weight;
    node->next = graph->array[src];
    graph->array[src] = node;
    
    // Add edge from dest to src (undirected graph)
    node = (AdjListNode*)malloc(sizeof(AdjListNode));
    node->vertex = src;
    node->weight = weight;
    node->next = graph->array[dest];
    graph->array[dest] = node;
}

// Min-heap for Prim's algorithm
typedef struct {
    int vertex;
    int key;
} MinHeapNode;

typedef struct {
    MinHeapNode* array;
    int* pos;      // Position of vertices in heap
    int size;
    int capacity;
} MinHeap;

MinHeap* create_min_heap(int capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->array = (MinHeapNode*)malloc(capacity * sizeof(MinHeapNode));
    heap->pos = (int*)malloc(capacity * sizeof(int));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void swap_min_heap_nodes(MinHeapNode* a, MinHeapNode* b) {
    MinHeapNode temp = *a;
    *a = *b;
    *b = temp;
}

void min_heapify(MinHeap* heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;
    
    if (left < heap->size && 
        heap->array[left].key < heap->array[smallest].key) {
        smallest = left;
    }
    
    if (right < heap->size && 
        heap->array[right].key < heap->array[smallest].key) {
        smallest = right;
    }
    
    if (smallest != idx) {
        // Update position tracking
        heap->pos[heap->array[smallest].vertex] = idx;
        heap->pos[heap->array[idx].vertex] = smallest;
        
        swap_min_heap_nodes(&heap->array[smallest], &heap->array[idx]);
        min_heapify(heap, smallest);
    }
}

MinHeapNode extract_min(MinHeap* heap) {
    MinHeapNode root = heap->array[0];
    MinHeapNode last = heap->array[heap->size - 1];
    
    heap->array[0] = last;
    heap->pos[last.vertex] = 0;
    heap->pos[root.vertex] = heap->size - 1;
    
    heap->size--;
    min_heapify(heap, 0);
    
    return root;
}

void decrease_key(MinHeap* heap, int vertex, int key) {
    int i = heap->pos[vertex];
    heap->array[i].key = key;
    
    // Bubble up
    while (i && heap->array[i].key < heap->array[(i-1)/2].key) {
        heap->pos[heap->array[i].vertex] = (i-1)/2;
        heap->pos[heap->array[(i-1)/2].vertex] = i;
        
        swap_min_heap_nodes(&heap->array[i], &heap->array[(i-1)/2]);
        i = (i-1)/2;
    }
}

bool is_in_min_heap(MinHeap* heap, int vertex) {
    return heap->pos[vertex] < heap->size;
}

void prims_mst(AdjList* graph) {
    int vertices = graph->vertices;
    int parent[vertices];     // MST edges
    int key[vertices];       // Key values for minimum edge weights
    
    MinHeap* heap = create_min_heap(vertices);
    
    printf("=== Prim's MST Algorithm ===\n");
    
    // Initialize all vertices
    for (int v = 0; v < vertices; v++) {
        parent[v] = -1;
        key[v] = INT_MAX;
        heap->array[v].vertex = v;
        heap->array[v].key = key[v];
        heap->pos[v] = v;
    }
    
    // Start from vertex 0
    key[0] = 0;
    heap->array[0].key = 0;
    heap->size = vertices;
    
    printf("Starting from vertex 0\n");
    printf("Step\tExtract\tKey\tAdd Edge\tUpdate Keys\n");
    printf("----\t-------\t---\t--------\t-----------\n");
    
    int step = 0;
    while (heap->size > 0) {
        MinHeapNode min_node = extract_min(heap);
        int u = min_node.vertex;
        
        printf("%d\t%d\t%d\t", ++step, u, key[u]);
        
        if (parent[u] != -1) {
            printf("(%d,%d)\t\t", parent[u], u);
        } else {
            printf("start\t\t");
        }
        
        // Process all neighbors of u
        AdjListNode* neighbor = graph->array[u];
        bool updated_any = false;
        
        while (neighbor) {
            int v = neighbor->vertex;
            int weight = neighbor->weight;
            
            // Update key if v is in heap and weight is smaller than current key
            if (is_in_min_heap(heap, v) && weight < key[v]) {
                if (updated_any) printf(", ");
                printf("%d:%d->%d", v, key[v], weight);
                
                key[v] = weight;
                parent[v] = u;
                decrease_key(heap, v, key[v]);
                updated_any = true;
            }
            
            neighbor = neighbor->next;
        }
        
        if (!updated_any) printf("none");
        printf("\n");
    }
    
    // Print MST
    printf("\n=== MST Result ===\n");
    printf("Edge\tWeight\n");
    printf("----\t------\n");
    
    int total_weight = 0;
    for (int i = 1; i < vertices; i++) {
        printf("(%d, %d)\t%d\n", parent[i], i, key[i]);
        total_weight += key[i];
    }
    
    printf("Total MST weight: %d\n", total_weight);
    
    // Cleanup
    free(heap->array);
    free(heap->pos);
    free(heap);
}

void demonstrate_prims() {
    AdjList* graph = create_adj_list(5);
    
    // Same graph as Kruskal's example
    add_edge_adj_list(graph, 0, 1, 4);
    add_edge_adj_list(graph, 0, 2, 2);
    add_edge_adj_list(graph, 0, 3, 1);
    add_edge_adj_list(graph, 1, 2, 3);
    add_edge_adj_list(graph, 1, 4, 5);
    add_edge_adj_list(graph, 2, 3, 6);
    add_edge_adj_list(graph, 2, 4, 7);
    add_edge_adj_list(graph, 3, 4, 8);
    
    prims_mst(graph);
    
    // Cleanup
    for (int i = 0; i < 5; i++) {
        AdjListNode* current = graph->array[i];
        while (current) {
            AdjListNode* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(graph->array);
    free(graph);
}
```

---

## 6.5 MST Algorithm Comparison

### 📊 **Detailed Comparison**

```c
void compare_mst_algorithms() {
    printf("=== MST Algorithms Comparison ===\n\n");
    
    printf("ALGORITHM CHARACTERISTICS:\n");
    printf("Algorithm\t\tApproach\t\tData Structure\n");
    printf("---------\t\t--------\t\t--------------\n");
    printf("Kruskal's\t\tEdge-based\t\tUnion-Find\n");
    printf("Prim's\t\t\tVertex-based\t\tPriority Queue\n\n");
    
    printf("TIME COMPLEXITY COMPARISON:\n");
    printf("Implementation\t\t\tTime Complexity\n");
    printf("--------------\t\t\t---------------\n");
    printf("Kruskal's\t\t\tO(E log V)\n");
    printf("Prim's (Binary Heap)\t\tO((V + E) log V)\n");
    printf("Prim's (Fibonacci Heap)\t\tO(E + V log V)\n");
    printf("Prim's (Array)\t\t\tO(V²)\n\n");
    
    printf("WHEN TO USE WHICH:\n");
    printf("• Sparse graphs (E ≈ V): Kruskal's is better\n");
    printf("• Dense graphs (E ≈ V²): Prim's is better\n");
    printf("• Need to process edges: Kruskal's more natural\n");
    printf("• Need specific starting vertex: Prim's more natural\n\n");
    
    printf("SPACE COMPLEXITY:\n");
    printf("• Kruskal's: O(E) for edge list + O(V) for Union-Find = O(E)\n");
    printf("• Prim's: O(V) for priority queue + O(V) for key/parent arrays = O(V)\n\n");
    
    printf("PRACTICAL CONSIDERATIONS:\n");
    printf("• Kruskal's easier to implement correctly\n");
    printf("• Prim's better cache locality (works on vertices)\n");
    printf("• Both produce same MST weight (may differ in tie-breaking)\n");
}

// Performance analysis with different graph densities
void performance_analysis_mst() {
    printf("=== Performance Analysis ===\n\n");
    
    printf("Graph Type\t\tVertices\tEdges\t\tKruskal's\tPrim's (Heap)\n");
    printf("----------\t\t--------\t-----\t\t---------\t-------------\n");
    
    int vertices[] = {100, 1000, 10000};
    
    for (int i = 0; i < 3; i++) {
        int V = vertices[i];
        
        // Sparse graph: E ≈ V
        int E_sparse = V;
        printf("Sparse\t\t\t%d\t\t%d\t\t", V, E_sparse);
        printf("O(%d)\t\t", E_sparse * (int)log2(V));
        printf("O(%d)\n", (V + E_sparse) * (int)log2(V));
        
        // Dense graph: E ≈ V²/2  
        int E_dense = V * V / 2;
        printf("Dense\t\t\t%d\t\t%d\t", V, E_dense);
        printf("O(%d)\t", E_dense * (int)log2(V));
        printf("O(%d)\n", (V + E_dense) * (int)log2(V));
        
        printf("\n");
    }
}
```

---

## 6.6 Applications and Advanced Topics

### 🌐 **Real-World Applications**

```c
void mst_applications() {
    printf("=== MST Real-World Applications ===\n\n");
    
    printf("1. NETWORK DESIGN:\n");
    printf("   • Minimum cost to connect all computers in network\n");
    printf("   • Telecommunications infrastructure\n");
    printf("   • Internet backbone design\n\n");
    
    printf("2. CLUSTERING:\n");
    printf("   • Remove k-1 heaviest edges from MST → k clusters\n");
    printf("   • Single-linkage clustering in machine learning\n");
    printf("   • Image segmentation\n\n");
    
    printf("3. APPROXIMATION ALGORITHMS:\n");
    printf("   • 2-approximation for Traveling Salesman Problem (TSP)\n");
    printf("   • Steiner tree approximation\n");
    printf("   • Facility location problems\n\n");
    
    printf("4. CIRCUIT DESIGN:\n");
    printf("   • Minimize wire length in printed circuit boards\n");
    printf("   • VLSI chip layout optimization\n");
    printf("   • Power grid distribution\n\n");
}

// TSP 2-approximation using MST
void tsp_approximation_mst() {
    printf("=== TSP 2-Approximation using MST ===\n\n");
    
    printf("Algorithm:\n");
    printf("1. Find MST of the graph\n");
    printf("2. Perform DFS on MST starting from arbitrary vertex\n");
    printf("3. Return vertices in DFS preorder (skip repeated vertices)\n\n");
    
    printf("Analysis:\n");
    printf("• MST weight ≤ OPT (optimal TSP tour)\n");
    printf("• DFS traversal visits each edge twice → weight = 2 × MST\n");
    printf("• Shortcut gives tour with weight ≤ 2 × MST ≤ 2 × OPT\n");
    printf("• Therefore: approximation ratio = 2\n\n");
    
    printf("Example:\n");
    printf("Graph: Complete graph with metric distances\n");
    printf("MST weight: 10\n");
    printf("DFS traversal: A→B→C→B→A→D→A (weight ≈ 20)\n");
    printf("After shortcuts: A→B→C→D→A (weight ≤ 20)\n");
    printf("Guarantee: TSP tour weight ≤ 2 × OPT\n");
}

// Clustering using MST
void mst_clustering() {
    printf("=== Clustering using MST ===\n\n");
    
    printf("Single-Linkage Clustering Algorithm:\n");
    printf("1. Build MST of all data points\n");
    printf("2. To get k clusters: remove k-1 heaviest edges from MST\n");
    printf("3. Connected components form clusters\n\n");
    
    printf("Properties:\n");
    printf("• Minimizes maximum intra-cluster distance\n");
    printf("• Hierarchical: can get different k values easily\n");
    printf("• Sensitive to outliers (chain effect)\n\n");
    
    printf("Example with k=3 clusters:\n");
    printf("MST edges (sorted by weight): (A,B,1), (B,C,2), (D,E,3), (C,D,7), (E,F,8)\n");
    printf("Remove 2 heaviest edges: (C,D,7) and (E,F,8)\n");
    printf("Clusters: {A,B,C}, {D,E}, {F}\n");
}
```

### 🔬 **Advanced Union-Find Applications**

```c
// Dynamic connectivity queries
void dynamic_connectivity() {
    printf("=== Dynamic Connectivity with Union-Find ===\n\n");
    
    printf("Problem: Support online queries:\n");
    printf("• union(x, y): Connect x and y\n");
    printf("• connected(x, y): Are x and y connected?\n");
    printf("• components(): Number of connected components\n\n");
    
    UnionFind* uf = create_union_find(6);
    
    printf("Operations:\n");
    printf("1. union(0, 1)\n");
    union_by_rank(uf, 0, 1);
    printf("   Components: %d\n", uf->num_sets);
    
    printf("2. union(2, 3)\n");
    union_by_rank(uf, 2, 3);
    printf("   Components: %d\n", uf->num_sets);
    
    printf("3. connected(0, 3)? %s\n", 
           is_connected(uf, 0, 3) ? "Yes" : "No");
    
    printf("4. union(1, 2)\n");
    union_by_rank(uf, 1, 2);
    printf("   Components: %d\n", uf->num_sets);
    
    printf("5. connected(0, 3)? %s\n", 
           is_connected(uf, 0, 3) ? "Yes" : "No");
    
    free(uf->parent);
    free(uf->rank);
    free(uf->size);
    free(uf);
}

// Percolation threshold simulation
void percolation_simulation() {
    printf("=== Percolation Simulation ===\n\n");
    
    printf("Problem: n×n grid, open sites randomly\n");
    printf("Question: When does top connect to bottom?\n\n");
    
    printf("Union-Find Solution:\n");
    printf("• Create virtual top and bottom sites\n");
    printf("• Connect top to first row, bottom to last row\n");
    printf("• When opening site (i,j), union with open neighbors\n");
    printf("• System percolates when top and bottom connected\n\n");
    
    printf("Applications:\n");
    printf("• Material science: electrical/fluid percolation\n");
    printf("• Social networks: information spread\n");
    printf("• Computer networks: connectivity analysis\n");
}
```

---

## 📋 Summary and Key Takeaways

### 🎯 **Core Concepts**

1. **MST Properties:**
   - Exactly V-1 edges in spanning tree
   - Cut property justifies greedy algorithms
   - Cycle property allows edge removal

2. **Union-Find Optimizations:**
   - Path compression: nearly O(1) find operations
   - Union by rank/size: balanced trees
   - Combined: O(α(n)) amortized time

3. **Algorithm Selection:**
   - Kruskal's: better for sparse graphs
   - Prim's: better for dense graphs
   - Both produce optimal MST

### 🔧 **Implementation Tips**

1. **Kruskal's Implementation:**
   - Sort edges first
   - Use Union-Find for cycle detection
   - Process exactly V-1 edges

2. **Prim's Implementation:**
   - Use priority queue for efficiency
   - Update keys when adding vertex to MST
   - Start from arbitrary vertex

3. **Union-Find Implementation:**
   - Always use path compression
   - Use union by rank or size
   - Track number of components

### 📊 **Complexity Summary**

| Algorithm | Time | Space | Best For |
|-----------|------|-------|----------|
| **Kruskal's** | O(E log V) | O(E + V) | Sparse graphs |
| **Prim's (Heap)** | O((V+E) log V) | O(V) | Dense graphs |
| **Prim's (Array)** | O(V²) | O(V) | Very dense graphs |
| **Union-Find** | O(α(n)) | O(n) | Dynamic connectivity |

---

## 🧪 Practice Problems

### Problem Set A: MST Algorithms
1. Implement both Kruskal's and Prim's for the same graph
2. Find MST when some edge weights are equal
3. Modify MST algorithms to find maximum spanning tree

### Problem Set B: Union-Find Applications
1. Implement percolation simulation
2. Use Union-Find for dynamic connectivity queries
3. Find number of connected components efficiently

### Problem Set C: Advanced Topics
1. Use MST for 2-approximation TSP algorithm
2. Implement single-linkage clustering with MST
3. Find minimum bottleneck spanning tree

---

## 📚 References and Further Reading

### Essential Textbooks
1. **Cormen, Leiserson, Rivest, Stein** - "Introduction to Algorithms" (Chapters 21, 23)
2. **Kleinberg, Tardos** - "Algorithm Design" (Chapter 4)
3. **Sedgewick, Wayne** - "Algorithms" (Chapters 1.5, 4.3)

### Research Papers
1. **Tarjan, R.E.** - "Efficiency of a Good But Not Linear Set Union Algorithm" (1975)
2. **Fredman, M.L., Tarjan, R.E.** - "Fibonacci Heaps and Their Uses" (1987)
3. **Chazelle, B.** - "A Minimum Spanning Tree Algorithm with Inverse-Ackermann Type Complexity" (2000)

### Online Resources
1. **Visualizations:** Algorithm visualization tools for MST algorithms
2. **Competitive Programming:** Practice problems on MST and Union-Find
3. **Applications:** Real-world case studies in network design

---

**Next Chapter:** [Final Exam Preparation and Practice →](08_exam_preparation.md)

---
*MST algorithms and Union-Find data structure are fundamental tools in graph theory with numerous practical applications.*