# Union-Find Data Structure: Union and Find Operations Explained

## Core Concepts

The Union-Find data structure manages a collection of **disjoint sets** (sets with no common elements). It supports two primary operations:

### 1. **FIND Operation**
- **Purpose**: Find which set contains a specific element
- **Implementation**: Follow parent pointers to reach the root
- **Returns**: The root (representative) of the set
- **Optimization**: Path compression - make all nodes point directly to root

### 2. **UNION Operation**
- **Purpose**: Merge two sets containing different elements
- **Implementation**: Connect the roots of the two sets
- **Optimization**: Union by rank - attach smaller tree under larger tree

## Step-by-Step Example

Let's trace through the operations with elements {0, 1, 2, 3, 4, 5}:

### Initial State
```
Each element is its own parent (separate sets):
Element: [0] [1] [2] [3] [4] [5]
Parent:   0   1   2   3   4   5
Sets: {0}, {1}, {2}, {3}, {4}, {5}
```

### Operation 1: Union(0, 1)
```
Before: {0}, {1}, {2}, {3}, {4}, {5}
Find(0) → 0 (root of set containing 0)
Find(1) → 1 (root of set containing 1)
Action: Make 1's parent point to 0
After:  {0,1}, {2}, {3}, {4}, {5}

Element: [0] [1] [2] [3] [4] [5]
Parent:   0   0   2   3   4   5
         ^     ^
         |     |
      root  points to 0
```

### Operation 2: Union(2, 3)
```
Before: {0,1}, {2}, {3}, {4}, {5}
Find(2) → 2
Find(3) → 3
Action: Make 3's parent point to 2
After:  {0,1}, {2,3}, {4}, {5}

Element: [0] [1] [2] [3] [4] [5]
Parent:   0   0   2   2   4   5
```

### Operation 3: Union(0, 2) - Merging larger sets
```
Before: {0,1}, {2,3}, {4}, {5}
Find(0) → 0 (represents set {0,1})
Find(2) → 2 (represents set {2,3})
Action: Make 2's parent point to 0
After:  {0,1,2,3}, {4}, {5}

Element: [0] [1] [2] [3] [4] [5]
Parent:   0   0   0   2   4   5
```

### Find(3) with Path Compression
```
Before path compression:
3 → 2 → 0 (follows chain to reach root)

After path compression:
3 → 0 (directly points to root)

Element: [0] [1] [2] [3] [4] [5]
Parent:   0   0   0   0   4   5
```

## Key Points

### Find Operation Details:
1. **Without Path Compression**: Follow parent pointers until you reach a node that points to itself
2. **With Path Compression**: Make every node on the path point directly to the root
3. **Time Complexity**: O(α(n)) amortized with path compression

### Union Operation Details:
1. **Find roots** of both elements
2. **Check if same root** - if yes, already in same set
3. **Union by rank** - attach smaller tree under larger tree's root
4. **Time Complexity**: O(α(n)) amortized

### Benefits:
- **Dynamic Connectivity**: Efficiently check if elements are connected
- **Near Constant Time**: α(n) ≈ 4 for all practical purposes
- **Space Efficient**: O(n) space for n elements

## Applications:
- **Kruskal's MST Algorithm**: Detect cycles in graph
- **Percolation**: Check if system percolates
- **Dynamic Connectivity**: Answer connectivity queries
- **Image Processing**: Connected component labeling
- **Network Connectivity**: Check if nodes are connected

## Visual Tree Representation

After Union(0,1), Union(2,3), Union(0,2):
```
    0 (root)
   /|\
  1 2 3
    |
    originally pointed to 2, 
    but path compression makes 3 point to 0
```

The Union-Find structure efficiently maintains these relationships while keeping the trees shallow through the rank optimization and path compression.