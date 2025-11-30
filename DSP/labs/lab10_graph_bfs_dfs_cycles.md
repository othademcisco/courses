# Lab 10: Graph Implementation - BFS, DFS & Cycle Detection

## 📚 Learning Objectives

- Master graph representations (adjacency matrix & list)
- Implement BFS and DFS traversals
- Detect cycles in directed and undirected graphs
- Understand graph traversal applications

## 🎯 Real-Life Application

**Student Life Example**: Course prerequisite checking (cycle = impossible to complete), finding shortest path between buildings (BFS), exploring all possible course sequences (DFS).

**Employee Life Example**: Task dependency analysis, network topology verification, detecting deadlocks in resource allocation.

## 🧠 Memory Tip

**"BFS = Queue, DFS = Stack (or Recursion)"**
- **BFS**: Breadth First = Level by level = Queue
- **DFS**: Depth First = Go deep = Stack/Recursion

**Cycle Detection:**
- **Undirected**: Use visited array + parent tracking
- **Directed**: Use color scheme (White/Gray/Black)

---

## 📊 Graph Visualization

```mermaid
graph LR
    A((0)) --> B((1))
    A --> C((2))
    B --> D((3))
    C --> D
    D --> A
```

---

## 💻 Complete Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 100

/*
 * Graph using Adjacency Matrix
 */
typedef struct {
    int matrix[MAX][MAX];
    int numVertices;
} GraphMatrix;

/*
 * Graph using Adjacency List
 */
typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

typedef struct {
    Node *head[MAX];
    int numVertices;
} GraphList;

/*
 * Queue for BFS
 */
typedef struct {
    int items[MAX];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

bool isQueueEmpty(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, int value) {
    if (q->front == -1) q->front = 0;
    q->items[++(q->rear)] = value;
}

int dequeue(Queue *q) {
    int item = q->items[q->front];
    if (q->front >= q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front++;
    }
    return item;
}

/*
 * GRAPH CREATION - Adjacency Matrix
 */
void initGraphMatrix(GraphMatrix *g, int vertices) {
    g->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->matrix[i][j] = 0;
        }
    }
}

void addEdgeMatrix(GraphMatrix *g, int src, int dest, bool directed) {
    g->matrix[src][dest] = 1;
    if (!directed) {
        g->matrix[dest][src] = 1;
    }
}

void printGraphMatrix(GraphMatrix *g) {
    printf("\nAdjacency Matrix:\n   ");
    for (int i = 0; i < g->numVertices; i++) {
        printf("%2d ", i);
    }
    printf("\n");
    
    for (int i = 0; i < g->numVertices; i++) {
        printf("%2d:", i);
        for (int j = 0; j < g->numVertices; j++) {
            printf("%2d ", g->matrix[i][j]);
        }
        printf("\n");
    }
}

/*
 * GRAPH CREATION - Adjacency List
 */
void initGraphList(GraphList *g, int vertices) {
    g->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        g->head[i] = NULL;
    }
}

void addEdgeList(GraphList *g, int src, int dest, bool directed) {
    // Add edge src -> dest
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = dest;
    newNode->next = g->head[src];
    g->head[src] = newNode;
    
    // For undirected graph, add dest -> src
    if (!directed) {
        newNode = (Node*)malloc(sizeof(Node));
        newNode->vertex = src;
        newNode->next = g->head[dest];
        g->head[dest] = newNode;
    }
}

void printGraphList(GraphList *g) {
    printf("\nAdjacency List:\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("%d: ", i);
        Node *temp = g->head[i];
        while (temp) {
            printf("-> %d ", temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
}

/*
 * BFS TRAVERSAL
 * Time Complexity: O(V + E)
 * Space Complexity: O(V)
 */
void BFS(GraphList *g, int start) {
    bool visited[MAX] = {false};
    Queue q;
    initQueue(&q);
    
    printf("\n--- BFS Traversal from vertex %d ---\n", start);
    
    visited[start] = true;
    enqueue(&q, start);
    
    printf("Order: ");
    
    while (!isQueueEmpty(&q)) {
        int current = dequeue(&q);
        printf("%d ", current);
        
        // Visit all adjacent vertices
        Node *temp = g->head[current];
        while (temp) {
            int adj = temp->vertex;
            if (!visited[adj]) {
                visited[adj] = true;
                enqueue(&q, adj);
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

/*
 * DFS TRAVERSAL (Recursive)
 * Time Complexity: O(V + E)
 * Space Complexity: O(V)
 */
void DFSUtil(GraphList *g, int vertex, bool visited[]) {
    visited[vertex] = true;
    printf("%d ", vertex);
    
    Node *temp = g->head[vertex];
    while (temp) {
        int adj = temp->vertex;
        if (!visited[adj]) {
            DFSUtil(g, adj, visited);
        }
        temp = temp->next;
    }
}

void DFS(GraphList *g, int start) {
    bool visited[MAX] = {false};
    
    printf("\n--- DFS Traversal from vertex %d ---\n", start);
    printf("Order: ");
    DFSUtil(g, start, visited);
    printf("\n");
}

/*
 * CYCLE DETECTION - Undirected Graph
 * Uses DFS with parent tracking
 */
bool isCyclicUndirectedUtil(GraphList *g, int v, bool visited[], int parent) {
    visited[v] = true;
    
    Node *temp = g->head[v];
    while (temp) {
        int adj = temp->vertex;
        
        if (!visited[adj]) {
            if (isCyclicUndirectedUtil(g, adj, visited, v)) {
                return true;
            }
        } else if (adj != parent) {
            // Visited vertex that's not parent = cycle found
            printf("  Cycle detected: %d -> %d (back edge)\n", v, adj);
            return true;
        }
        temp = temp->next;
    }
    
    return false;
}

bool hasCycleUndirected(GraphList *g) {
    bool visited[MAX] = {false};
    
    printf("\n--- Checking for cycles (Undirected Graph) ---\n");
    
    for (int i = 0; i < g->numVertices; i++) {
        if (!visited[i]) {
            if (isCyclicUndirectedUtil(g, i, visited, -1)) {
                return true;
            }
        }
    }
    return false;
}

/*
 * CYCLE DETECTION - Directed Graph
 * Uses DFS with color scheme (White/Gray/Black)
 * White = unvisited, Gray = in progress, Black = done
 */
bool isCyclicDirectedUtil(GraphList *g, int v, int visited[], int recStack[]) {
    visited[v] = 1;      // Gray (in progress)
    recStack[v] = 1;     // Add to recursion stack
    
    Node *temp = g->head[v];
    while (temp) {
        int adj = temp->vertex;
        
        if (!visited[adj]) {
            if (isCyclicDirectedUtil(g, adj, visited, recStack)) {
                return true;
            }
        } else if (recStack[adj]) {
            // Found back edge to vertex in recursion stack
            printf("  Cycle detected: %d -> %d (back edge)\n", v, adj);
            return true;
        }
        temp = temp->next;
    }
    
    recStack[v] = 0;     // Remove from recursion stack
    visited[v] = 2;      // Black (done)
    return false;
}

bool hasCycleDirected(GraphList *g) {
    int visited[MAX] = {0};     // 0=white, 1=gray, 2=black
    int recStack[MAX] = {0};    // Recursion stack
    
    printf("\n--- Checking for cycles (Directed Graph) ---\n");
    
    for (int i = 0; i < g->numVertices; i++) {
        if (visited[i] == 0) {
            if (isCyclicDirectedUtil(g, i, visited, recStack)) {
                return true;
            }
        }
    }
    return false;
}

/*
 * Main demonstration
 */
int main() {
    printf("=================================================\n");
    printf("    GRAPH IMPLEMENTATION & TRAVERSALS           \n");
    printf("=================================================\n");
    
    // Example 1: Undirected Graph
    printf("\n--- EXAMPLE 1: UNDIRECTED GRAPH ---\n");
    GraphList g1;
    initGraphList(&g1, 5);
    
    addEdgeList(&g1, 0, 1, false);
    addEdgeList(&g1, 0, 2, false);
    addEdgeList(&g1, 1, 3, false);
    addEdgeList(&g1, 2, 3, false);
    addEdgeList(&g1, 3, 4, false);
    
    printGraphList(&g1);
    BFS(&g1, 0);
    DFS(&g1, 0);
    
    bool cycle1 = hasCycleUndirected(&g1);
    printf("Has cycle: %s\n", cycle1 ? "YES" : "NO");
    
    // Example 2: Directed Graph with Cycle
    printf("\n\n--- EXAMPLE 2: DIRECTED GRAPH WITH CYCLE ---\n");
    GraphList g2;
    initGraphList(&g2, 4);
    
    addEdgeList(&g2, 0, 1, true);
    addEdgeList(&g2, 1, 2, true);
    addEdgeList(&g2, 2, 3, true);
    addEdgeList(&g2, 3, 1, true);  // Creates cycle: 1->2->3->1
    
    printGraphList(&g2);
    BFS(&g2, 0);
    DFS(&g2, 0);
    
    bool cycle2 = hasCycleDirected(&g2);
    printf("Has cycle: %s\n", cycle2 ? "YES" : "NO");
    
    // Example 3: Directed Acyclic Graph (DAG)
    printf("\n\n--- EXAMPLE 3: DIRECTED ACYCLIC GRAPH (DAG) ---\n");
    GraphList g3;
    initGraphList(&g3, 4);
    
    addEdgeList(&g3, 0, 1, true);
    addEdgeList(&g3, 0, 2, true);
    addEdgeList(&g3, 1, 3, true);
    addEdgeList(&g3, 2, 3, true);
    
    printGraphList(&g3);
    BFS(&g3, 0);
    DFS(&g3, 0);
    
    bool cycle3 = hasCycleDirected(&g3);
    printf("Has cycle: %s\n", cycle3 ? "YES" : "NO");
    
    return 0;
}
```

---

## 🔍 Complexity Analysis

| Algorithm              | Time     | Space | Use Case                |
|------------------------|----------|-------|-------------------------|
| BFS                    | O(V+E)   | O(V)  | Shortest path, levels   |
| DFS                    | O(V+E)   | O(V)  | Topological sort, paths |
| Cycle (Undirected)     | O(V+E)   | O(V)  | Detect simple cycles    |
| Cycle (Directed)       | O(V+E)   | O(V)  | Detect back edges       |

---

## 🎓 Practice Problems

1. Find shortest path using BFS
2. Count connected components
3. Implement topological sort
4. Find all paths between two vertices
5. Detect bipartite graph
6. Find bridges in graph
7. Implement Dijkstra's algorithm
8. Find strongly connected components

---

## 📝 Lab Checklist

- [ ] Implement adjacency matrix representation
- [ ] Implement adjacency list representation
- [ ] Test BFS traversal
- [ ] Test DFS traversal
- [ ] Implement cycle detection for undirected
- [ ] Implement cycle detection for directed
- [ ] Handle disconnected graphs
- [ ] Test with various graph types

---

**Happy Coding! 🚀**
