# Graphs - Network Data Structure

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Graph Terminology](#graph-terminology)
3. [Graph Representations](#graph-representations)
4. [Graph Traversals](#graph-traversals)
5. [Common Algorithms](#common-algorithms)
6. [Practice Problems](#practice-problems)

---

## Introduction

A **Graph** is a non-linear data structure consisting of vertices (nodes) connected by edges.

### Key Characteristics

- **Vertices/Nodes**: Elements in graph
- **Edges**: Connections between vertices
- **Directed/Undirected**: Edges have/don't have direction
- **Weighted/Unweighted**: Edges have/don't have weights
- **Applications**: Social networks, maps, dependencies

---

## Graph Terminology

```text
Undirected Graph:
    A --- B
    |     |
    C --- D

Directed Graph (Digraph):
    A → B
    ↓   ↓
    C → D

Weighted Graph:
    A -5- B
    |     |
    3     2
    |     |
    C -4- D
```

- **Degree**: Number of edges connected to vertex
- **Path**: Sequence of vertices connected by edges
- **Cycle**: Path that starts and ends at same vertex
- **Connected**: Path exists between all vertex pairs
- **DAG**: Directed Acyclic Graph

---

## Graph Representations

### 1. Adjacency Matrix

```c
#include <stdio.h>
#include <stdbool.h>

#define MAX_VERTICES 10

/**
 * Adjacency Matrix Representation
 * Space: O(V²)
 * Edge lookup: O(1)
 * Adding edge: O(1)
 */
typedef struct {
    int matrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} GraphMatrix;

void initGraphMatrix(GraphMatrix *g, int vertices) {
    g->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->matrix[i][j] = 0;
        }
    }
}

void addEdge(GraphMatrix *g, int src, int dest) {
    g->matrix[src][dest] = 1;
    g->matrix[dest][src] = 1;  // For undirected graph
}

void displayMatrix(GraphMatrix *g) {
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            printf("%d ", g->matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    GraphMatrix g;
    initGraphMatrix(&g, 4);
    
    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 2);
    addEdge(&g, 2, 3);
    
    displayMatrix(&g);
    
    return 0;
}
```

### 2. Adjacency List

```c
#include <stdio.h>
#include <stdlib.h>

/**
 * Node in adjacency list
 */
typedef struct AdjListNode {
    int dest;
    struct AdjListNode *next;
} AdjListNode;

/**
 * Adjacency List
 */
typedef struct {
    AdjListNode *head;
} AdjList;

/**
 * Graph structure
 * Space: O(V + E)
 * Edge lookup: O(degree)
 * Adding edge: O(1)
 */
typedef struct {
    int numVertices;
    AdjList *array;
} GraphList;

AdjListNode* createNode(int dest) {
    AdjListNode *newNode = (AdjListNode*)malloc(sizeof(AdjListNode));
    newNode->dest = dest;
    newNode->next = NULL;
    return newNode;
}

GraphList* createGraph(int vertices) {
    GraphList *graph = (GraphList*)malloc(sizeof(GraphList));
    graph->numVertices = vertices;
    graph->array = (AdjList*)malloc(vertices * sizeof(AdjList));
    
    for (int i = 0; i < vertices; i++) {
        graph->array[i].head = NULL;
    }
    
    return graph;
}

void addEdgeList(GraphList *graph, int src, int dest) {
    // Add edge from src to dest
    AdjListNode *newNode = createNode(dest);
    newNode->next = graph->array[src].head;
    graph->array[src].head = newNode;
    
    // For undirected graph, add edge from dest to src
    newNode = createNode(src);
    newNode->next = graph->array[dest].head;
    graph->array[dest].head = newNode;
}

void displayList(GraphList *graph) {
    printf("Adjacency List:\n");
    for (int i = 0; i < graph->numVertices; i++) {
        printf("Vertex %d: ", i);
        AdjListNode *temp = graph->array[i].head;
        while (temp != NULL) {
            printf("-> %d ", temp->dest);
            temp = temp->next;
        }
        printf("\n");
    }
}

int main() {
    GraphList *graph = createGraph(4);
    
    addEdgeList(graph, 0, 1);
    addEdgeList(graph, 0, 2);
    addEdgeList(graph, 1, 2);
    addEdgeList(graph, 2, 3);
    
    displayList(graph);
    
    return 0;
}
```

---

## Graph Traversals

### 1. Depth-First Search (DFS)

```c
#include <stdio.h>
#include <stdbool.h>

#define MAX_VERTICES 10

/**
 * DFS using recursion
 * Time: O(V + E)
 * Space: O(V) for visited array
 */
void DFS(GraphList *graph, int vertex, bool visited[]) {
    // Mark current vertex as visited
    visited[vertex] = true;
    printf("%d ", vertex);
    
    // Recursively visit all adjacent vertices
    AdjListNode *temp = graph->array[vertex].head;
    while (temp != NULL) {
        int adjVertex = temp->dest;
        if (!visited[adjVertex]) {
            DFS(graph, adjVertex, visited);
        }
        temp = temp->next;
    }
}

void DFSTraversal(GraphList *graph, int startVertex) {
    bool visited[MAX_VERTICES] = {false};
    
    printf("DFS Traversal starting from vertex %d: ", startVertex);
    DFS(graph, startVertex, visited);
    printf("\n");
}
```

### 2. Breadth-First Search (BFS)

```c
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_VERTICES 10

// Simple queue for BFS
typedef struct QNode {
    int data;
    struct QNode *next;
} QNode;

typedef struct {
    QNode *front;
    QNode *rear;
} Queue;

void initQueue(Queue *q) {
    q->front = q->rear = NULL;
}

void enqueue(Queue *q, int value) {
    QNode *newNode = (QNode*)malloc(sizeof(QNode));
    newNode->data = value;
    newNode->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;
}

int dequeue(Queue *q) {
    if (q->front == NULL) {
        return -1;
    }
    QNode *temp = q->front;
    int data = temp->data;
    q->front = q->front->next;
    
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return data;
}

bool isQueueEmpty(Queue *q) {
    return q->front == NULL;
}

/**
 * BFS Traversal
 * Time: O(V + E)
 * Space: O(V) for queue
 */
void BFS(GraphList *graph, int startVertex) {
    bool visited[MAX_VERTICES] = {false};
    Queue q;
    initQueue(&q);
    
    visited[startVertex] = true;
    enqueue(&q, startVertex);
    
    printf("BFS Traversal starting from vertex %d: ", startVertex);
    
    while (!isQueueEmpty(&q)) {
        int current = dequeue(&q);
        printf("%d ", current);
        
        // Visit all adjacent vertices
        AdjListNode *temp = graph->array[current].head;
        while (temp != NULL) {
            int adjVertex = temp->dest;
            if (!visited[adjVertex]) {
                visited[adjVertex] = true;
                enqueue(&q, adjVertex);
            }
            temp = temp->next;
        }
    }
    printf("\n");
}
```

---

## Common Algorithms

### 1. Detect Cycle (Undirected Graph)

```c
/**
 * Detect cycle using DFS
 * Time: O(V + E)
 */
bool hasCycleUtil(GraphList *graph, int vertex, bool visited[], int parent) {
    visited[vertex] = true;
    
    AdjListNode *temp = graph->array[vertex].head;
    while (temp != NULL) {
        int adjVertex = temp->dest;
        
        if (!visited[adjVertex]) {
            if (hasCycleUtil(graph, adjVertex, visited, vertex)) {
                return true;
            }
        } else if (adjVertex != parent) {
            return true;  // Cycle found
        }
        temp = temp->next;
    }
    return false;
}

bool hasCycle(GraphList *graph) {
    bool visited[MAX_VERTICES] = {false};
    
    for (int i = 0; i < graph->numVertices; i++) {
        if (!visited[i]) {
            if (hasCycleUtil(graph, i, visited, -1)) {
                return true;
            }
        }
    }
    return false;
}
```

### 2. Topological Sort (DAG)

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/**
 * Topological Sort using DFS
 * Time: O(V + E)
 * Only works for DAG (Directed Acyclic Graph)
 */
void topologicalSortUtil(GraphList *graph, int vertex, bool visited[], int stack[], int *top) {
    visited[vertex] = true;
    
    // Visit all adjacent vertices
    AdjListNode *temp = graph->array[vertex].head;
    while (temp != NULL) {
        int adjVertex = temp->dest;
        if (!visited[adjVertex]) {
            topologicalSortUtil(graph, adjVertex, visited, stack, top);
        }
        temp = temp->next;
    }
    
    // Push current vertex to stack
    stack[++(*top)] = vertex;
}

void topologicalSort(GraphList *graph) {
    bool visited[MAX_VERTICES] = {false};
    int stack[MAX_VERTICES];
    int top = -1;
    
    // Call helper for all vertices
    for (int i = 0; i < graph->numVertices; i++) {
        if (!visited[i]) {
            topologicalSortUtil(graph, i, visited, stack, &top);
        }
    }
    
    // Print stack (topological order)
    printf("Topological Sort: ");
    while (top >= 0) {
        printf("%d ", stack[top--]);
    }
    printf("\n");
}
```

### 3. Shortest Path (Dijkstra's Algorithm)

```c
#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define INF INT_MAX

/**
 * Find vertex with minimum distance value
 * Used in Dijkstra's algorithm
 * Time: O(V)
 */
int minDistance(int dist[], bool visited[], int vertices) {
    int min = INF, minIndex;
    
    // Scan all vertices to find the unvisited one with minimum distance
    for (int v = 0; v < vertices; v++) {
        if (!visited[v] && dist[v] < min) {
            min = dist[v];
            minIndex = v;
        }
    }
    return minIndex;
}

/**
 * Dijkstra's Shortest Path Algorithm (Single Source)
 * Finds shortest path from source to all other vertices
 * Time: O(V²) with adjacency matrix, O((V+E)logV) with min-heap
 * Space: O(V)
 * Works only for graphs with non-negative edge weights
 */
void dijkstra(int graph[MAX_VERTICES][MAX_VERTICES], int vertices, int src) {
    int dist[MAX_VERTICES];      // Shortest distance from src to i
    bool visited[MAX_VERTICES];  // Track visited vertices
    int parent[MAX_VERTICES];    // Track path for reconstruction
    
    // Step 1: Initialize all distances as infinite and visited as false
    for (int i = 0; i < vertices; i++) {
        dist[i] = INF;           // Initially, all vertices are unreachable
        visited[i] = false;      // No vertex visited yet
        parent[i] = -1;          // No parent yet
    }
    dist[src] = 0;  // Distance from source to itself is 0
    
    // Step 2: Find shortest path for all vertices
    for (int count = 0; count < vertices - 1; count++) {
        // Pick the unvisited vertex with minimum distance
        int u = minDistance(dist, visited, vertices);
        
        // Mark picked vertex as visited
        visited[u] = true;
        
        // Step 3: Update distances of adjacent vertices of picked vertex
        for (int v = 0; v < vertices; v++) {
            // Update dist[v] if:
            // 1. v is not visited yet
            // 2. There's an edge from u to v (graph[u][v] != 0)
            // 3. Total weight of path from src to v through u is less than current dist[v]
            if (!visited[v] && graph[u][v] && 
                dist[u] != INF && 
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];  // Update distance
                parent[v] = u;                     // Update parent for path tracking
            }
        }
    }
    
    // Step 4: Print shortest distances and paths
    printf("Dijkstra's Shortest Path from vertex %d:\n", src);
    printf("Vertex\tDistance\tPath\n");
    for (int i = 0; i < vertices; i++) {
        printf("%d\t%d\t\t", i, dist[i]);
        
        // Print path by backtracking through parents
        if (dist[i] != INF) {
            int path[MAX_VERTICES];
            int pathLen = 0;
            int v = i;
            
            // Build path from destination to source
            while (v != -1) {
                path[pathLen++] = v;
                v = parent[v];
            }
            
            // Print path in reverse (source to destination)
            for (int j = pathLen - 1; j >= 0; j--) {
                printf("%d", path[j]);
                if (j > 0) printf(" -> ");
            }
        }
        printf("\n");
    }
}

/**
 * Union-Find (Disjoint Set) Data Structure
 * Used for Kruskal's MST algorithm
 */
typedef struct {
    int parent[MAX_VERTICES];
    int rank[MAX_VERTICES];
} UnionFind;

/**
 * Initialize Union-Find structure
 * Each vertex is its own parent initially
 */
void initUnionFind(UnionFind *uf, int vertices) {
    for (int i = 0; i < vertices; i++) {
        uf->parent[i] = i;  // Each element is its own parent
        uf->rank[i] = 0;    // Initial rank is 0
    }
}

/**
 * Find operation with path compression
 * Finds the representative (root) of the set containing x
 * Time: O(α(n)) - nearly constant (inverse Ackermann)
 */
int find(UnionFind *uf, int x) {
    // If x is not its own parent, recursively find root
    if (uf->parent[x] != x) {
        // Path compression: make parent point directly to root
        uf->parent[x] = find(uf, uf->parent[x]);
    }
    return uf->parent[x];
}

/**
 * Union operation by rank
 * Merges two sets containing x and y
 * Time: O(α(n))
 */
void unionSets(UnionFind *uf, int x, int y) {
    int rootX = find(uf, x);
    int rootY = find(uf, y);
    
    // If already in same set, nothing to do
    if (rootX == rootY) return;
    
    // Union by rank: attach smaller rank tree under root of higher rank tree
    if (uf->rank[rootX] < uf->rank[rootY]) {
        uf->parent[rootX] = rootY;
    } else if (uf->rank[rootX] > uf->rank[rootY]) {
        uf->parent[rootY] = rootX;
    } else {
        // Same rank: make one root and increment rank
        uf->parent[rootY] = rootX;
        uf->rank[rootX]++;
    }
}

/**
 * Edge structure for Kruskal's algorithm
 */
typedef struct {
    int src, dest, weight;
} Edge;

/**
 * Compare function for sorting edges by weight
 */
int compareEdges(const void *a, const void *b) {
    Edge *edgeA = (Edge*)a;
    Edge *edgeB = (Edge*)b;
    return edgeA->weight - edgeB->weight;
}

/**
 * Kruskal's Minimum Spanning Tree Algorithm
 * Finds MST by sorting edges and using Union-Find
 * Time: O(E log E) due to sorting
 * Space: O(V + E)
 */
void kruskalMST(Edge edges[], int numEdges, int vertices) {
    // Step 1: Sort all edges by weight in ascending order
    qsort(edges, numEdges, sizeof(Edge), compareEdges);
    
    // Step 2: Initialize Union-Find data structure
    UnionFind uf;
    initUnionFind(&uf, vertices);
    
    // Array to store MST edges
    Edge mst[MAX_VERTICES];
    int mstEdgeCount = 0;
    int totalWeight = 0;
    
    printf("Kruskal's Minimum Spanning Tree:\n");
    printf("Edge\tWeight\n");
    
    // Step 3: Process edges in sorted order
    for (int i = 0; i < numEdges && mstEdgeCount < vertices - 1; i++) {
        Edge currentEdge = edges[i];
        
        // Find sets of the two vertices
        int srcRoot = find(&uf, currentEdge.src);
        int destRoot = find(&uf, currentEdge.dest);
        
        // Step 4: If vertices are in different sets, include this edge
        // (doesn't create cycle)
        if (srcRoot != destRoot) {
            mst[mstEdgeCount++] = currentEdge;
            totalWeight += currentEdge.weight;
            printf("%d - %d\t%d\n", currentEdge.src, currentEdge.dest, currentEdge.weight);
            
            // Union the two sets
            unionSets(&uf, srcRoot, destRoot);
        }
        // If in same set, skip (would create cycle)
    }
    
    printf("Total MST Weight: %d\n", totalWeight);
}

/**
 * Check if graph is Bipartite using BFS
 * A graph is bipartite if vertices can be colored with 2 colors
 * such that no two adjacent vertices have same color
 * Time: O(V + E)
 * Space: O(V)
 */
bool isBipartite(GraphList *graph) {
    // Color array: -1 = uncolored, 0 = color 0, 1 = color 1
    int color[MAX_VERTICES];
    
    // Initialize all vertices as uncolored
    for (int i = 0; i < graph->numVertices; i++) {
        color[i] = -1;
    }
    
    // Check each component (for disconnected graphs)
    for (int start = 0; start < graph->numVertices; start++) {
        // Skip if already colored
        if (color[start] != -1) continue;
        
        // BFS from this vertex
        Queue q;
        initQueue(&q);
        
        // Color starting vertex with color 0
        color[start] = 0;
        enqueue(&q, start);
        
        while (!isQueueEmpty(&q)) {
            int u = dequeue(&q);
            
            // Check all adjacent vertices
            AdjListNode *temp = graph->array[u].head;
            while (temp != NULL) {
                int v = temp->dest;
                
                // If adjacent vertex is not colored, color it with opposite color
                if (color[v] == -1) {
                    color[v] = 1 - color[u];  // Alternate color (0->1, 1->0)
                    enqueue(&q, v);
                }
                // If adjacent vertex has same color, not bipartite
                else if (color[v] == color[u]) {
                    return false;
                }
                
                temp = temp->next;
            }
        }
    }
    
    // Successfully colored with 2 colors
    return true;
}

/**
 * DFS helper for finding connected components
 */
void dfsComponent(GraphList *graph, int vertex, bool visited[], int component) {
    // Mark current vertex as visited and assign component number
    visited[vertex] = true;
    printf("%d ", vertex);
    
    // Visit all unvisited adjacent vertices
    AdjListNode *temp = graph->array[vertex].head;
    while (temp != NULL) {
        int adjVertex = temp->dest;
        if (!visited[adjVertex]) {
            dfsComponent(graph, adjVertex, visited, component);
        }
        temp = temp->next;
    }
}

/**
 * Find and count all connected components in undirected graph
 * A connected component is a maximal set of vertices
 * where each pair is connected by a path
 * Time: O(V + E)
 * Space: O(V)
 */
int findConnectedComponents(GraphList *graph) {
    bool visited[MAX_VERTICES] = {false};
    int componentCount = 0;
    
    printf("Connected Components:\n");
    
    // Try starting DFS from each unvisited vertex
    for (int i = 0; i < graph->numVertices; i++) {
        if (!visited[i]) {
            componentCount++;
            printf("Component %d: ", componentCount);
            dfsComponent(graph, i, visited, componentCount);
            printf("\n");
        }
    }
    
    return componentCount;
}

/**
 * Floyd-Warshall Algorithm for All Pairs Shortest Paths
 * Finds shortest paths between all pairs of vertices
 * Time: O(V³)
 * Space: O(V²)
 * Works with negative edges but no negative cycles
 */
void floydWarshall(int graph[MAX_VERTICES][MAX_VERTICES], int vertices) {
    // dist[i][j] = shortest distance from i to j
    int dist[MAX_VERTICES][MAX_VERTICES];
    
    // next[i][j] = next vertex on shortest path from i to j
    int next[MAX_VERTICES][MAX_VERTICES];
    
    // Step 1: Initialize distance and next matrices
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (i == j) {
                dist[i][j] = 0;      // Distance to self is 0
                next[i][j] = i;
            } else if (graph[i][j] != 0) {
                dist[i][j] = graph[i][j];  // Direct edge exists
                next[i][j] = j;            // Next vertex is destination
            } else {
                dist[i][j] = INF;    // No direct edge
                next[i][j] = -1;     // No path yet
            }
        }
    }
    
    // Step 2: Try all intermediate vertices
    // k = intermediate vertex being considered
    for (int k = 0; k < vertices; k++) {
        // Try all source vertices
        for (int i = 0; i < vertices; i++) {
            // Try all destination vertices
            for (int j = 0; j < vertices; j++) {
                // If path through k is shorter, update
                // dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];  // Path goes through k
                }
            }
        }
    }
    
    // Step 3: Print all pairs shortest paths
    printf("\nFloyd-Warshall All Pairs Shortest Paths:\n");
    printf("==================================================\n");
    
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (i == j) continue;  // Skip self
            
            printf("From %d to %d: ", i, j);
            
            if (dist[i][j] == INF) {
                printf("No path exists\n");
            } else {
                printf("Distance = %d, Path = ", dist[i][j]);
                
                // Reconstruct path using next matrix
                int u = i;
                printf("%d", u);
                
                while (u != j) {
                    u = next[u][j];
                    if (u == -1) break;  // No path
                    printf(" -> %d", u);
                }
                printf("\n");
            }
        }
    }
}
```

---

## Complete Example with All Algorithms

```c
#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("=== Graph Algorithms Demo ===\n\n");
    
    // Create adjacency list graph
    GraphList *graph = createGraph(6);
    
    // Add edges for bipartite test
    addEdgeList(graph, 0, 1);
    addEdgeList(graph, 0, 3);
    addEdgeList(graph, 1, 2);
    addEdgeList(graph, 2, 3);
    addEdgeList(graph, 4, 5);
    
    // Test 1: Check if bipartite
    printf("1. Bipartite Check:\n");
    if (isBipartite(graph)) {
        printf("Graph IS bipartite (can be 2-colored)\n\n");
    } else {
        printf("Graph is NOT bipartite\n\n");
    }
    
    // Test 2: Find connected components
    printf("2. Connected Components:\n");
    int numComponents = findConnectedComponents(graph);
    printf("Total components: %d\n\n", numComponents);
    
    // Test 3: Kruskal's MST
    printf("3. Kruskal's Minimum Spanning Tree:\n");
    Edge edges[] = {
        {0, 1, 4}, {0, 2, 3}, {1, 2, 1},
        {1, 3, 2}, {2, 3, 4}, {3, 4, 2}, {4, 5, 6}
    };
    int numEdges = 7;
    kruskalMST(edges, numEdges, 6);
    printf("\n");
    
    // Test 4: Floyd-Warshall
    printf("4. Floyd-Warshall All Pairs Shortest Paths:\n");
    int graphMatrix[MAX_VERTICES][MAX_VERTICES] = {
        {0, 5, INF, 10, INF},
        {INF, 0, 3, INF, INF},
        {INF, INF, 0, 1, INF},
        {INF, INF, INF, 0, 2},
        {INF, INF, INF, INF, 0}
    };
    floydWarshall(graphMatrix, 5);
    
    return 0;
}
```

---

## Practice Problems

1. **Check if graph is bipartite**
2. **Find connected components**
3. **Minimum spanning tree (Prim's/Kruskal's)**
4. **Detect cycle in directed graph**
5. **All pairs shortest path (Floyd-Warshall)**
6. **Find bridges in graph**
7. **Graph coloring**
8. **Strongly connected components**

---

**Previous**: [← Trees](07_Trees.md) | **Next**: [Divide and Conquer →](09_Divide_And_Conquer.md)

*📌 Master BFS and DFS—they're the foundation for all graph algorithms!*
