# Lab 8: Floyd-Warshall Algorithm - All Pairs Shortest Path

## 📚 Learning Objectives

- Master dynamic programming for graphs
- Understand all-pairs shortest path
- Learn path reconstruction
- Apply matrix-based algorithms

## 🎯 Real-Life Application

**Student Life Example**: Finding shortest travel time between any two campus buildings, considering all possible routes and transfers.

**Employee Life Example**: Network routing - finding optimal paths between all pairs of servers, minimizing latency.

## 🧠 Memory Tip

**"Try Every vertex as Intermediate"**
- **T**ry vertex k as intermediate
- **E**ither use k or don't
- **I**terate through all pairs (i,j)

**Formula:** `dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])`

---

## 📊 Algorithm Visualization

```mermaid
graph LR
    A((1)) -->|5| B((2))
    A -->|10| C((3))
    B -->|3| C
    B -->|1| D((4))
    C -->|2| D
```

---

## 💻 Complete Implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF 99999
#define MAX 10

/*
 * Function: printMatrix
 * Purpose: Display matrix in formatted way
 */
void printMatrix(int matrix[][MAX], int V, const char *title) {
    printf("\n%s:\n", title);
    printf("     ");
    for (int i = 0; i < V; i++) {
        printf("%5d", i + 1);
    }
    printf("\n");
    
    for (int i = 0; i < V; i++) {
        printf("%3d: ", i + 1);
        for (int j = 0; j < V; j++) {
            if (matrix[i][j] == INF) {
                printf("  INF");
            } else {
                printf("%5d", matrix[i][j]);
            }
        }
        printf("\n");
    }
}

/*
 * Function: floydWarshall
 * Purpose: Find shortest paths between all pairs of vertices
 * Time Complexity: O(V³)
 * Space Complexity: O(V²)
 * 
 * Algorithm:
 * For each vertex k (potential intermediate vertex):
 *   For each pair of vertices (i, j):
 *     If path through k is shorter than direct path:
 *       Update distance[i][j]
 *       Update next[i][j] for path reconstruction
 */
void floydWarshall(int graph[][MAX], int V) {
    int dist[MAX][MAX];    // Distance matrix
    int next[MAX][MAX];    // Next vertex in path (for reconstruction)
    
    // Initialize distance and next matrices
    printf("\n--- INITIALIZATION ---\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            dist[i][j] = graph[i][j];
            
            if (graph[i][j] != INF && i != j) {
                next[i][j] = j;
            } else {
                next[i][j] = -1;
            }
        }
    }
    
    printMatrix(dist, V, "Initial Distance Matrix");
    
    // Floyd-Warshall algorithm
    printf("\n--- FLOYD-WARSHALL ITERATIONS ---\n");
    
    for (int k = 0; k < V; k++) {
        printf("\nIteration %d (using vertex %d as intermediate):\n", 
               k + 1, k + 1);
        
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                // Check if path through k is shorter
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    int newDist = dist[i][k] + dist[k][j];
                    
                    if (newDist < dist[i][j]) {
                        printf("  Updated dist[%d][%d]: %d -> %d (via %d)\n",
                               i + 1, j + 1, 
                               dist[i][j] == INF ? -1 : dist[i][j], 
                               newDist, k + 1);
                        
                        dist[i][j] = newDist;
                        next[i][j] = next[i][k];
                    }
                }
            }
        }
    }
    
    // Print final results
    printf("\n=================================================\n");
    printf("           FINAL RESULTS                         \n");
    printf("=================================================\n");
    
    printMatrix(dist, V, "Shortest Distance Matrix");
    
    // Check for negative cycles
    printf("\n--- NEGATIVE CYCLE CHECK ---\n");
    bool hasNegativeCycle = false;
    for (int i = 0; i < V; i++) {
        if (dist[i][i] < 0) {
            printf("Negative cycle detected at vertex %d!\n", i + 1);
            hasNegativeCycle = true;
        }
    }
    if (!hasNegativeCycle) {
        printf("No negative cycles detected.\n");
    }
    
    // Print all shortest paths
    printf("\n=================================================\n");
    printf("           SHORTEST PATHS                        \n");
    printf("=================================================\n");
    
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (i != j && dist[i][j] != INF) {
                printf("\nPath from %d to %d (cost: %d):\n", 
                       i + 1, j + 1, dist[i][j]);
                printf("  Route: %d", i + 1);
                
                int at = i;
                while (at != j) {
                    at = next[at][j];
                    if (at == -1) break;
                    printf(" → %d", at + 1);
                }
                printf("\n");
            }
        }
    }
}

/*
 * Function: demonstrateFloydWarshall
 * Purpose: Demo with example graph
 */
void demonstrateFloydWarshall() {
    int V = 4;  // Number of vertices
    
    // Initialize graph with INF (no edge)
    int graph[MAX][MAX] = {
        {0,     5,     INF,   10},
        {INF,   0,     3,     INF},
        {INF,   INF,   0,     1},
        {INF,   INF,   INF,   0}
    };
    
    printf("=================================================\n");
    printf("      FLOYD-WARSHALL ALL-PAIRS SHORTEST PATH    \n");
    printf("=================================================\n");
    
    printf("\nGraph representation:\n");
    printf("Vertex 1 → Vertex 2 (weight: 5)\n");
    printf("Vertex 1 → Vertex 4 (weight: 10)\n");
    printf("Vertex 2 → Vertex 3 (weight: 3)\n");
    printf("Vertex 3 → Vertex 4 (weight: 1)\n");
    
    floydWarshall(graph, V);
}

/*
 * Function: demonstrateNegativeCycle
 * Purpose: Show detection of negative cycle
 */
void demonstrateNegativeCycle() {
    printf("\n\n=================================================\n");
    printf("      NEGATIVE CYCLE DETECTION EXAMPLE          \n");
    printf("=================================================\n");
    
    int V = 3;
    int graph[MAX][MAX] = {
        {0,     1,     INF},
        {INF,   0,     -3},
        {-2,    INF,   0}
    };
    
    printf("\nGraph with negative cycle:\n");
    printf("1 → 2 (weight: 1)\n");
    printf("2 → 3 (weight: -3)\n");
    printf("3 → 1 (weight: -2)\n");
    printf("Cycle: 1 → 2 → 3 → 1 (total: 1 + (-3) + (-2) = -4)\n");
    
    floydWarshall(graph, V);
}

/*
 * Main function
 */
int main() {
    demonstrateFloydWarshall();
    
    char choice;
    printf("\n\nTest negative cycle detection? (y/n): ");
    scanf(" %c", &choice);
    
    if (choice == 'y' || choice == 'Y') {
        demonstrateNegativeCycle();
    }
    
    return 0;
}
```

---

## 🔍 Step-by-Step Trace

**Example Graph:**
```
1 --5--> 2
|        |
10       3
|        |
v        v
4 <--1-- 3
```

**Initial Matrix:**
```
     1    2    3    4
1:   0    5  INF   10
2: INF    0    3  INF
3: INF  INF    0    1
4: INF  INF  INF    0
```

**After k=1 (via vertex 1):**
```
No changes (vertex 1 has no incoming edges)
```

**After k=2 (via vertex 2):**
```
dist[1][3] = min(INF, 5+3) = 8
     1    2    3    4
1:   0    5    8   10
```

**After k=3 (via vertex 3):**
```
dist[1][4] = min(10, 8+1) = 9
dist[2][4] = min(INF, 3+1) = 4
     1    2    3    4
1:   0    5    8    9
2: INF    0    3    4
```

**Final Matrix:**
```
     1    2    3    4
1:   0    5    8    9
2: INF    0    3    4
3: INF  INF    0    1
4: INF  INF  INF    0
```

---

## ⏱️ Complexity Analysis

| Metric           | Value      | Explanation                    |
|------------------|------------|--------------------------------|
| Time Complexity  | O(V³)      | Three nested loops             |
| Space Complexity | O(V²)      | Distance and next matrices     |
| Best Case        | O(V³)      | Always same complexity         |
| Worst Case       | O(V³)      | Always same complexity         |

**Comparison with other algorithms:**

| Algorithm     | Problem Type    | Time       | Space  | Negative Edges |
|---------------|-----------------|------------|--------|----------------|
| Dijkstra      | Single Source   | O(V²)      | O(V)   | No             |
| Bellman-Ford  | Single Source   | O(VE)      | O(V)   | Yes            |
| Floyd-Warshall| All Pairs       | O(V³)      | O(V²)  | Yes            |

---

## 🎓 Practice Problems

1. Modify to handle undirected graphs
2. Find diameter of graph (longest shortest path)
3. Detect negative cycles and print them
4. Find transitive closure
5. Count number of shortest paths between each pair
6. Implement path compression optimization
7. Handle disconnected graphs
8. Find center of graph (vertex minimizing max distance)

---

## ✅ Knowledge Check

1. **Q:** Why three nested loops?
   **A:** Try every vertex k as intermediate for every pair (i,j).

2. **Q:** How to detect negative cycle?
   **A:** If dist[i][i] < 0 for any i, negative cycle exists.

3. **Q:** When to use Floyd-Warshall vs Dijkstra?
   **A:** Floyd-Warshall for all-pairs; Dijkstra for single-source.

4. **Q:** Can it handle negative edges?
   **A:** Yes, but not negative cycles (will detect them).

5. **Q:** How is path reconstructed?
   **A:** Use next[][] matrix to track intermediate vertices.

---

## 📝 Lab Checklist

- [ ] Implement basic Floyd-Warshall
- [ ] Add path reconstruction
- [ ] Test with sample graphs
- [ ] Implement negative cycle detection
- [ ] Print distance matrices at each step
- [ ] Handle disconnected graphs
- [ ] Optimize space if needed
- [ ] Create comprehensive test cases

---

**Happy Coding! 🚀**

*"In graphs, as in life, sometimes the shortest path goes through unexpected intermediate stops!"*
