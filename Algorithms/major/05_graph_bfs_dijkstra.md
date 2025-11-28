# Lectures 5: Graph Algorithms - BFS, Dijkstra's Algorithm

**Date:** 16/09/2025  
**Reference:** [B2, Ch. 4]

---

## 📚 Overview

This lecture introduces fundamental graph algorithms including Breadth-First Search (BFS) for unweighted shortest paths and Dijkstra's algorithm for single-source shortest paths in weighted graphs. We also cover the use of heaps and priority queues.

---

## 🎯 Learning Objectives

- Understand graph representations and terminology
- Master Breadth-First Search (BFS) algorithm
- Learn Dijkstra's Single-Source Shortest Path algorithm
- Understand priority queues and their implementation using heaps
- Analyze time complexity with different data structures

---

## 1. Graph Fundamentals

### 1.1 Graph Definition

A **graph** $G = (V, E)$ consists of:
- $V$: Set of vertices (nodes)
- $E$: Set of edges connecting vertices

**Types:**
- **Undirected:** Edges have no direction
- **Directed (Digraph):** Edges have direction
- **Weighted:** Edges have associated weights/costs
- **Unweighted:** All edges have equal weight (usually 1)

### 1.2 Graph Representations

**Adjacency Matrix:** $n \times n$ matrix $A$ where $A[i][j] = 1$ if edge $(i,j)$ exists

```python
# Adjacency Matrix
graph_matrix = [
    [0, 1, 1, 0],
    [1, 0, 0, 1],
    [1, 0, 0, 1],
    [0, 1, 1, 0]
]
```

**Adjacency List:** Array of lists, each containing neighbors

```python
# Adjacency List
graph_list = {
    0: [1, 2],
    1: [0, 3],
    2: [0, 3],
    3: [1, 2]
}
```

**Comparison:**

| Aspect | Adjacency Matrix | Adjacency List |
|--------|------------------|----------------|
| Space | $\Theta(V^2)$ | $\Theta(V + E)$ |
| Check if $(u,v) \in E$ | $\Theta(1)$ | $O(deg(u))$ |
| List neighbors of $u$ | $\Theta(V)$ | $\Theta(deg(u))$ |
| Best for | Dense graphs | Sparse graphs |

---

## 2. Breadth-First Search (BFS)

### 2.1 Problem Statement

**Input:** Graph $G = (V, E)$ and source vertex $s$  
**Output:** 
- Distance from $s$ to each reachable vertex
- Shortest path tree

### 2.2 BFS Algorithm Idea

**Strategy:** Explore graph in "layers"
- Layer 0: Source vertex $s$
- Layer 1: All neighbors of $s$
- Layer 2: All vertices 2 edges away from $s$
- And so on...

**Data structure:** Queue (FIFO)

### 2.3 BFS Pseudocode

```python
from collections import deque

def bfs(graph, source):
    """
    Breadth-First Search from source vertex
    
    Args:
        graph: Adjacency list representation
        source: Starting vertex
    
    Returns:
        distances: Dict mapping vertex to distance from source
        parents: Dict mapping vertex to parent in BFS tree
    """
    # Initialize
    distances = {source: 0}
    parents = {source: None}
    visited = {source}
    queue = deque([source])
    
    # BFS main loop
    while queue:
        u = queue.popleft()
        
        for v in graph[u]:
            if v not in visited:
                visited.add(v)
                distances[v] = distances[u] + 1
                parents[v] = u
                queue.append(v)
    
    return distances, parents

def shortest_path(parents, source, target):
    """Reconstruct shortest path from source to target"""
    if target not in parents:
        return None  # No path exists
    
    path = []
    current = target
    while current is not None:
        path.append(current)
        current = parents[current]
    
    return path[::-1]  # Reverse to get source -> target
```

### 2.4 BFS Example

**Graph:**
```
    0 --- 1
    |     |
    2 --- 3 --- 4
```

**BFS from vertex 0:**

| Step | Queue | Current | Neighbors | Distances | Parents |
|------|-------|---------|-----------|-----------|---------|
| 0 | `[0]` | - | - | `{0: 0}` | `{0: None}` |
| 1 | `[1, 2]` | 0 | [1, 2] | `{0:0, 1:1, 2:1}` | `{0:None, 1:0, 2:0}` |
| 2 | `[2, 3]` | 1 | [3] | `{0:0, 1:1, 2:1, 3:2}` | `{..., 3:1}` |
| 3 | `[3]` | 2 | [3] (visited) | No change | No change |
| 4 | `[4]` | 3 | [4] | `{..., 4:3}` | `{..., 4:3}` |
| 5 | `[]` | 4 | [] | Final | Final |

**Result:**
- Distances: `{0: 0, 1: 1, 2: 1, 3: 2, 4: 3}`
- BFS Tree: `0 → {1, 2}`, `1 → {3}`, `3 → {4}`

### 2.5 BFS Flowchart

```mermaid
flowchart TD
    A[Start: source s] --> B[Initialize: distance s = 0, queue = s]
    B --> C{Queue empty?}
    C -->|Yes| D[Done: All reachable vertices explored]
    C -->|No| E[u = dequeue]
    E --> F[For each neighbor v of u]
    F --> G{v visited?}
    G -->|Yes| H[Skip v]
    G -->|No| I[Mark v visited, distance v = distance u + 1]
    I --> J[Enqueue v, set parent v = u]
    J --> K{More neighbors?}
    K -->|Yes| F
    K -->|No| C
    H --> K
```

### 2.6 BFS Properties

**Correctness:**
- BFS finds shortest path in **unweighted** graphs
- Each vertex visited exactly once

**Time Complexity:**
- Each vertex enqueued/dequeued once: $O(V)$
- Each edge examined at most twice: $O(E)$
- **Total: $O(V + E)$**

**Space Complexity:** $O(V)$ for queue and visited set

### 2.7 BFS Applications

1. **Shortest path in unweighted graph**
2. **Connected components**
3. **Bipartiteness testing**
4. **Web crawling**
5. **Social network analysis** (degrees of separation)
6. **GPS navigation** (unweighted roads)

---

## 3. Dijkstra's Algorithm (Single-Source Shortest Paths)

### 3.1 Problem Statement

**Input:** 
- Weighted directed graph $G = (V, E)$ 
- Weight function $w: E \to \mathbb{R}^+$ (non-negative weights)
- Source vertex $s$

**Output:** Shortest path distances from $s$ to all vertices

### 3.2 Dijkstra's Algorithm Idea

**Greedy strategy:**
1. Maintain set $S$ of vertices whose shortest distance is known
2. Repeatedly select vertex $u \notin S$ with minimum distance estimate
3. Add $u$ to $S$ and "relax" all outgoing edges from $u$

**Key insight:** Once we select a vertex, we've found its shortest path!

### 3.3 Edge Relaxation

**Relaxation** of edge $(u, v)$ with weight $w(u, v)$:

```python
def relax(u, v, w, dist, parent):
    """
    Relax edge (u, v) with weight w
    """
    if dist[v] > dist[u] + w:
        dist[v] = dist[u] + w
        parent[v] = u
        return True  # Distance improved
    return False
```

**Meaning:** If going through $u$ gives shorter path to $v$, update distance to $v$.

### 3.4 Dijkstra's Algorithm Pseudocode

```python
import heapq

def dijkstra(graph, source):
    """
    Dijkstra's single-source shortest path algorithm
    
    Args:
        graph: Dict of dicts {u: {v: weight, ...}, ...}
        source: Starting vertex
    
    Returns:
        distances: Dict of shortest distances from source
        parents: Dict for reconstructing paths
    """
    # Initialize
    distances = {vertex: float('inf') for vertex in graph}
    distances[source] = 0
    parents = {vertex: None for vertex in graph}
    
    # Priority queue: (distance, vertex)
    pq = [(0, source)]
    visited = set()
    
    while pq:
        current_dist, u = heapq.heappop(pq)
        
        if u in visited:
            continue
        
        visited.add(u)
        
        # Relax all edges from u
        for v, weight in graph[u].items():
            if v not in visited:
                new_dist = distances[u] + weight
                
                if new_dist < distances[v]:
                    distances[v] = new_dist
                    parents[v] = u
                    heapq.heappush(pq, (new_dist, v))
    
    return distances, parents
```

### 3.5 Dijkstra's Example

**Graph:**
```
       1
    A --- B
    |     |
  4 |     | 2
    |     |
    C --- D
       1
```

**Edges with weights:**
- A-B: 1, A-C: 4, B-D: 2, C-D: 1

**Dijkstra from A:**

| Step | PQ (dist, vertex) | Current | Distances | Parents | Relaxations |
|------|-------------------|---------|-----------|---------|-------------|
| 0 | `[(0, A)]` | - | `{A:0, B:∞, C:∞, D:∞}` | All None | - |
| 1 | `[(1, B), (4, C)]` | A | `{A:0, B:1, C:4, D:∞}` | `{A:None, B:A, C:A}` | A→B, A→C |
| 2 | `[(3, D), (4, C)]` | B | `{A:0, B:1, C:4, D:3}` | `{..., D:B}` | B→D |
| 3 | `[(4, C)]` | D | `{A:0, B:1, C:4, D:3}` | No change | D→C (4 not better) |
| 4 | `[]` | C | Final | Final | - |

**Final distances:** `{A: 0, B: 1, C: 4, D: 3}`  
**Shortest paths:**
- A → B: [A, B] (distance 1)
- A → C: [A, C] (distance 4)
- A → D: [A, B, D] (distance 3)

### 3.6 Dijkstra's Flowchart

```mermaid
flowchart TD
    A[Initialize: dist s = 0, all others = ∞] --> B[Add s, 0 to priority queue]
    B --> C{PQ empty?}
    C -->|Yes| D[Done: Shortest paths found]
    C -->|No| E[Extract min: u, dist u from PQ]
    E --> F{u already visited?}
    F -->|Yes| C
    F -->|No| G[Mark u as visited]
    G --> H[For each neighbor v of u]
    H --> I{dist u + weight u,v < dist v?}
    I -->|Yes| J[Update dist v, parent v]
    J --> K[Add v, dist v to PQ]
    I -->|No| L[Skip]
    K --> M{More neighbors?}
    L --> M
    M -->|Yes| H
    M -->|No| C
```

### 3.7 Correctness Proof (Sketch)

**Invariant:** When vertex $u$ is removed from priority queue, $dist[u]$ is the shortest path distance from $s$ to $u$.

**Proof by contradiction:**
- Suppose first violation: $u$ extracted with $dist[u] >$ true shortest distance $\delta(s, u)$
- Let $P$ be actual shortest path $s \rightsquigarrow u$
- Let $y$ be first vertex on $P$ not yet extracted
- Let $x$ be predecessor of $y$ on $P$
- When $x$ extracted, edge $(x, y)$ relaxed → $dist[y] = \delta(s, y)$
- Since all weights non-negative: $\delta(s, y) \leq \delta(s, u)$
- But $y$ still in queue → $dist[y] \leq dist[u]$
- Therefore $\delta(s, y) \leq dist[u] < \delta(s, u)$ — contradiction!

**Conclusion:** Algorithm is correct when all weights non-negative.

---

## 4. Priority Queues and Heaps

### 4.1 Priority Queue ADT

**Operations:**
- `insert(element, priority)`: Add element with priority
- `extract_min()`: Remove and return element with minimum priority
- `decrease_key(element, new_priority)`: Decrease element's priority

### 4.2 Binary Heap Implementation

**Binary Min-Heap:** Complete binary tree where parent ≤ children

**Array representation:** For node at index $i$:
- Parent: $\lfloor (i-1)/2 \rfloor$
- Left child: $2i + 1$
- Right child: $2i + 2$

**Operations:**

```python
class MinHeap:
    def __init__(self):
        self.heap = []
        self.position = {}  # Maps element to index
    
    def parent(self, i):
        return (i - 1) // 2
    
    def left_child(self, i):
        return 2 * i + 1
    
    def right_child(self, i):
        return 2 * i + 2
    
    def swap(self, i, j):
        self.position[self.heap[i][1]] = j
        self.position[self.heap[j][1]] = i
        self.heap[i], self.heap[j] = self.heap[j], self.heap[i]
    
    def heapify_up(self, i):
        """Restore heap property upward"""
        while i > 0 and self.heap[i][0] < self.heap[self.parent(i)][0]:
            self.swap(i, self.parent(i))
            i = self.parent(i)
    
    def heapify_down(self, i):
        """Restore heap property downward"""
        min_index = i
        l = self.left_child(i)
        r = self.right_child(i)
        
        if l < len(self.heap) and self.heap[l][0] < self.heap[min_index][0]:
            min_index = l
        
        if r < len(self.heap) and self.heap[r][0] < self.heap[min_index][0]:
            min_index = r
        
        if min_index != i:
            self.swap(i, min_index)
            self.heapify_down(min_index)
    
    def insert(self, priority, element):
        """Insert element with given priority"""
        self.heap.append((priority, element))
        index = len(self.heap) - 1
        self.position[element] = index
        self.heapify_up(index)
    
    def extract_min(self):
        """Remove and return minimum element"""
        if not self.heap:
            return None
        
        min_element = self.heap[0]
        last_element = self.heap.pop()
        
        if self.heap:
            self.heap[0] = last_element
            self.position[last_element[1]] = 0
            self.heapify_down(0)
        
        del self.position[min_element[1]]
        return min_element
    
    def decrease_key(self, element, new_priority):
        """Decrease priority of element"""
        if element not in self.position:
            return False
        
        i = self.position[element]
        if new_priority >= self.heap[i][0]:
            return False
        
        self.heap[i] = (new_priority, element)
        self.heapify_up(i)
        return True
```

### 4.3 Heap Operation Complexities

| Operation | Time Complexity |
|-----------|-----------------|
| `insert` | $O(\log n)$ |
| `extract_min` | $O(\log n)$ |
| `decrease_key` | $O(\log n)$ |
| `build_heap` | $O(n)$ |
| `peek_min` | $O(1)$ |

---

## 5. Dijkstra's Time Complexity Analysis

### 5.1 With Different Data Structures

**Using Array (Linear Search):**
- Extract-min: $O(V)$ → done $V$ times → $O(V^2)$
- Decrease-key: $O(1)$ → done $O(E)$ times → $O(E)$
- **Total: $O(V^2)$**
- Good for dense graphs

**Using Binary Heap:**
- Extract-min: $O(\log V)$ → done $V$ times → $O(V \log V)$
- Decrease-key: $O(\log V)$ → done $O(E)$ times → $O(E \log V)$
- **Total: $O((V + E) \log V) = O(E \log V)$** for connected graph
- Good for sparse graphs

**Using Fibonacci Heap (theoretical):**
- Extract-min: $O(\log V)$ amortized
- Decrease-key: $O(1)$ amortized
- **Total: $O(V \log V + E)$**
- Optimal but complex implementation

### 5.2 Comparison Table

| Data Structure | Extract-Min | Decrease-Key | Total Time | Best For |
|----------------|-------------|--------------|------------|----------|
| Array | $O(V)$ | $O(1)$ | $O(V^2)$ | Dense graphs |
| Binary Heap | $O(\log V)$ | $O(\log V)$ | $O(E \log V)$ | Sparse graphs |
| Fibonacci Heap | $O(\log V)$ | $O(1)$ | $O(V \log V + E)$ | Theory |

---

## Knowledge Checkpoints

### ✅ Checkpoint 1: BFS

**Q:** Does BFS find shortest paths in weighted graphs?

**A:** No, only in unweighted graphs (or equal-weight edges).

### ✅ Checkpoint 2: Dijkstra

**Q:** Why does Dijkstra fail with negative edge weights?

**A:** Greedy choice may be wrong - a later path through negative edge might be shorter.

### ✅ Checkpoint 3: Time Complexity

**Q:** What's Dijkstra's time with binary heap for graph with $V = 1000, E = 10000$?

**A:** $O(E \log V) = O(10000 \log 1000) \approx O(100000)$

### ✅ Checkpoint 4: Heap

**Q:** What's the height of a complete binary heap with $n$ elements?

**A:** $\lfloor \log_2 n \rfloor$

---

## Practice Problems

### Problem 1: BFS
Run BFS on a graph and find shortest paths from vertex A to all others.

### Problem 2: Dijkstra
Apply Dijkstra's algorithm to find shortest paths in a weighted graph. Show priority queue states.

### Problem 3: Heap Operations
Insert elements [5, 3, 7, 1, 9, 2] into a min-heap. Show heap after each insertion.

### Problem 4: Complexity
For a graph with $|E| = |V|^{1.5}$, which is better: array or heap for Dijkstra?

---

## Key Takeaways

1. 🔍 **BFS finds shortest paths** in unweighted graphs in $O(V + E)$
2. 🎯 **Dijkstra's algorithm** finds SSSP with non-negative weights
3. ⏱️ **Time complexity depends on priority queue** implementation
4. 📊 **Binary heap** gives $O(E \log V)$ - good for sparse graphs
5. ✅ **Greedy algorithms** can be optimal with right problem structure

---

## References

- **[B2] DPV, Chapter 4** - Graph algorithms
- **[B3] CLRS, Chapters 22-24** - Graph algorithms and shortest paths
- **[B1] Kleinberg & Tardos, Ch. 4** - Greedy algorithms

---

**Next Lecture:** Greedy vs Dynamic Programming - Interval Scheduling
