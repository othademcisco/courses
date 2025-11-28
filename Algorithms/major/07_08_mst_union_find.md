# Lectures 7-8: Minimum Spanning Tree & Union-Find

**Dates:** 26/09/2025, 30/09/2025  
**References:** [B1, Ch. 4.5, 4.6], [B2, Ch. 5.1]

---

## 📚 Overview

These lectures cover minimum spanning tree algorithms (Kruskal's and Prim's) and the Union-Find data structure for efficient disjoint set operations.

---

## 🎯 Learning Objectives

- Understand minimum spanning tree problem
- Master Kruskal's algorithm
- Learn Union-Find data structure with optimizations
- Understand Prim's algorithm
- Analyze time complexity with different implementations

---

## PART A: MINIMUM SPANNING TREE

### 1.1 Problem Statement

**Input:** Connected, undirected graph $G = (V, E)$ with edge weights $w: E \to \mathbb{R}$

**Output:** Tree $T \subseteq E$ that:
1. Connects all vertices (spanning)
2. Has minimum total weight $\sum_{e \in T} w(e)$

**Applications:**
- Network design (minimize cable cost)
- Approximation algorithms
- Cluster analysis

### 1.2 MST Properties

**Cut Property:**
For any cut $(S, V-S)$, the minimum weight edge crossing the cut is in some MST.

**Cycle Property:**
For any cycle, the maximum weight edge is not in any MST.

**Uniqueness:**
If all edge weights are distinct, MST is unique.

---

## 2. Kruskal's Algorithm

### 2.1 Algorithm Idea

**Greedy strategy:** Sort edges by weight, add edges if they don't create cycles

**High-level:**
```
1. Sort all edges by increasing weight
2. Initialize empty forest (each vertex is a tree)
3. For each edge (u, v) in sorted order:
   If u and v in different trees:
      Add edge to MST
      Merge trees containing u and v
```

### 2.2 Pseudocode

```python
def kruskal(graph):
    """
    Kruskal's MST algorithm
    
    Args:
        graph: List of edges (u, v, weight)
    
    Returns:
        List of edges in MST
    """
    # Sort edges by weight
    edges = sorted(graph, key=lambda x: x[2])
    
    # Initialize Union-Find
    uf = UnionFind(num_vertices)
    
    mst = []
    
    for u, v, weight in edges:
        # Check if adding edge creates cycle
        if uf.find(u) != uf.find(v):
            mst.append((u, v, weight))
            uf.union(u, v)
            
            # Stop when we have n-1 edges
            if len(mst) == num_vertices - 1:
                break
    
    return mst
```

### 2.3 Example

**Graph:**
```
Edges with weights:
A-B: 4, A-H: 8
B-C: 8, B-H: 11
C-D: 7, C-F: 4, C-I: 2
D-E: 9, D-F: 14
E-F: 10
F-G: 2
G-H: 1, G-I: 6
H-I: 7
```

**Kruskal's execution:**

| Step | Edge | Weight | Action | MST edges |
|------|------|--------|--------|-----------|
| 1 | G-H | 1 | Add | {G-H} |
| 2 | C-I | 2 | Add | {G-H, C-I} |
| 3 | F-G | 2 | Add | {G-H, C-I, F-G} |
| 4 | A-B | 4 | Add | {..., A-B} |
| 5 | C-F | 4 | Add | {..., C-F} |
| 6 | G-I | 6 | Skip (cycle) | ... |
| 7 | C-D | 7 | Add | {..., C-D} |
| 8 | H-I | 7 | Skip (cycle) | ... |
| 9 | A-H | 8 | Add | {..., A-H} |
| 10 | B-C | 8 | Skip (cycle) | ... |
| 11 | D-E | 9 | Add | {..., D-E} |

**Total weight:** 1+2+2+4+4+7+8+9 = 37

### 2.4 Correctness

**Proof (Cut Property):**
- At each step, Kruskal adds minimum weight edge between two components
- This edge must be in some MST by cut property
- Algorithm builds MST incrementally

---

## PART B: UNION-FIND DATA STRUCTURE

### 3.1 Disjoint Set ADT

**Operations:**
- `MakeSet(x)`: Create set containing only x
- `Find(x)`: Return representative of set containing x
- `Union(x, y)`: Merge sets containing x and y

### 3.2 Naive Implementation

**Array-based:**
- Each element stores its set ID
- `Find`: O(1)
- `Union`: O(n) - update all elements

**Too slow for Kruskal's!**

### 3.3 Forest Implementation

**Idea:** Represent each set as a tree
- Each node points to parent
- Root is representative

```python
class UnionFind:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [0] * n
    
    def find(self, x):
        """Find set representative"""
        if self.parent[x] != x:
            return self.find(self.parent[x])
        return x
    
    def union(self, x, y):
        """Merge sets containing x and y"""
        root_x = self.find(x)
        root_y = self.find(y)
        
        if root_x != root_y:
            self.parent[root_y] = root_x
```

**Problem:** Trees can become unbalanced → $O(n)$ per operation

### 3.4 Union by Rank

**Optimization 1:** Always attach smaller tree under larger tree

**Rank:** Upper bound on tree height

```python
def union(self, x, y):
    """Union with union-by-rank"""
    root_x = self.find(x)
    root_y = self.find(y)
    
    if root_x == root_y:
        return
    
    # Attach smaller tree under larger
    if self.rank[root_x] < self.rank[root_y]:
        self.parent[root_x] = root_y
    elif self.rank[root_x] > self.rank[root_y]:
        self.parent[root_y] = root_x
    else:
        self.parent[root_y] = root_x
        self.rank[root_x] += 1
```

**Analysis:** With union-by-rank, tree height is $O(\log n)$

### 3.5 Path Compression

**Optimization 2:** Make found nodes point directly to root

```python
def find(self, x):
    """Find with path compression"""
    if self.parent[x] != x:
        self.parent[x] = self.find(self.parent[x])  # Compress path
    return self.parent[x]
```

**Effect:** Flattens tree structure over time

### 3.6 Combined: Union by Rank + Path Compression

```python
class UnionFind:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [0] * n
    
    def find(self, x):
        """Find with path compression"""
        if self.parent[x] != x:
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]
    
    def union(self, x, y):
        """Union by rank"""
        root_x = self.find(x)
        root_y = self.find(y)
        
        if root_x == root_y:
            return False
        
        if self.rank[root_x] < self.rank[root_y]:
            self.parent[root_x] = root_y
        elif self.rank[root_x] > self.rank[root_y]:
            self.parent[root_y] = root_x
        else:
            self.parent[root_y] = root_x
            self.rank[root_x] += 1
        
        return True
```

### 3.7 Time Complexity

**With both optimizations:**
- Amortized time per operation: $O(\alpha(n))$
- $\alpha(n)$ = inverse Ackermann function
- $\alpha(n) \leq 4$ for all practical values of $n$
- **Essentially constant time!**

---

## 4. Kruskal's Time Complexity

**Analysis:**
- Sort edges: $O(E \log E) = O(E \log V)$ (since $E \leq V^2$)
- Process edges: $O(E \cdot \alpha(V)) \approx O(E)$
- **Total: $O(E \log V)$**

---

## PART C: PRIM'S ALGORITHM

### 5.1 Algorithm Idea

**Greedy strategy:** Grow tree from single vertex, always add minimum weight edge

**Difference from Kruskal:**
- Kruskal: Forest → Tree (edge-centric)
- Prim: Single tree grows (vertex-centric)

### 5.2 Pseudocode

```python
import heapq

def prim(graph, start):
    """
    Prim's MST algorithm
    
    Args:
        graph: Adjacency list {u: {v: weight, ...}, ...}
        start: Starting vertex
    
    Returns:
        List of edges in MST and total weight
    """
    mst = []
    visited = {start}
    
    # Priority queue: (weight, u, v) where (u,v) is edge
    pq = [(weight, start, v) for v, weight in graph[start].items()]
    heapq.heapify(pq)
    
    while pq:
        weight, u, v = heapq.heappop(pq)
        
        if v in visited:
            continue
        
        # Add edge to MST
        mst.append((u, v, weight))
        visited.add(v)
        
        # Add edges from v
        for next_v, next_weight in graph[v].items():
            if next_v not in visited:
                heapq.heappush(pq, (next_weight, v, next_v))
    
    total_weight = sum(weight for _, _, weight in mst)
    return mst, total_weight
```

### 5.3 Example

Same graph as Kruskal example, starting from A:

| Step | PQ (weight, u, v) | Add edge | Visited | MST weight |
|------|-------------------|----------|---------|------------|
| 0 | - | Start at A | {A} | 0 |
| 1 | [(4,A,B), (8,A,H)] | A-B | {A,B} | 4 |
| 2 | [(8,A,H), (8,B,C), (11,B,H)] | A-H | {A,B,H} | 12 |
| 3 | [(1,H,G), ...] | H-G | {A,B,H,G} | 13 |
| ... | ... | ... | ... | ... |

**Final MST weight:** 37 (same as Kruskal)

### 5.4 Prim's Time Complexity

**With binary heap:**
- Each vertex added once: $O(V)$ extract-min → $O(V \log V)$
- Each edge examined once: $O(E)$ decrease-key → $O(E \log V)$
- **Total: $O(E \log V)$**

**With Fibonacci heap:**
- Extract-min: $O(\log V)$ × $V$ = $O(V \log V)$
- Decrease-key: $O(1)$ × $E$ = $O(E)$
- **Total: $O(E + V \log V)$**

---

## 6. Comparison: Kruskal vs Prim

| Aspect | Kruskal | Prim |
|--------|---------|------|
| Strategy | Add cheapest edge | Grow from vertex |
| Data Structure | Union-Find | Priority Queue |
| Time (Binary Heap) | $O(E \log V)$ | $O(E \log V)$ |
| Best for | Sparse graphs | Dense graphs |
| Edge-centric | Yes | No |
| Vertex-centric | No | Yes |

---

## Knowledge Checkpoints

### ✅ Checkpoint 1

**Q:** Why do we need Union-Find in Kruskal's?

**A:** To efficiently check if adding edge creates cycle.

### ✅ Checkpoint 2

**Q:** What's the time complexity of Union-Find with both optimizations?

**A:** $O(\alpha(n))$ amortized, essentially constant.

### ✅ Checkpoint 3

**Q:** Can Prim's and Kruskal's give different MSTs?

**A:** Yes, if edge weights aren't unique, but same total weight.

---

## Key Takeaways

1. 🌳 **MST connects all vertices** with minimum total edge weight
2. ⚡ **Kruskal's: $O(E \log V)$** - sort edges, use Union-Find
3. 🔗 **Union-Find with optimizations:** $O(\alpha(n))$ per operation
4. 🎯 **Prim's: $O(E \log V)$** with binary heap
5. 📊 **Both algorithms are greedy** and produce optimal MST

---

## References

- **[B1] Kleinberg & Tardos, Ch. 4.5-4.6** - MST algorithms
- **[B2] DPV, Ch. 5.1** - Greedy algorithms and MST
- **[B3] CLRS, Ch. 23** - MST algorithms

---

**Next Lecture:** Line Segment Intersections and Huffman Coding
