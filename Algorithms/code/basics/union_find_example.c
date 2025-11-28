#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Union-Find data structure
typedef struct {
    int* parent;
    int* rank;
    int size;
} UnionFind;

// Initialize Union-Find with n elements
UnionFind* create_union_find(int n) {
    UnionFind* uf = (UnionFind*)malloc(sizeof(UnionFind));
    uf->parent = (int*)malloc(n * sizeof(int));
    uf->rank = (int*)malloc(n * sizeof(int));
    uf->size = n;
    
    // Initially, each element is its own parent (separate sets)
    for (int i = 0; i < n; i++) {
        uf->parent[i] = i;  // Each element points to itself
        uf->rank[i] = 0;    // Initial rank is 0
    }
    
    return uf;
}

// FIND OPERATION: Find the root of the set containing element x
int find(UnionFind* uf, int x) {
    printf("    Finding root of %d: ", x);
    
    // Path compression: make every node point directly to root
    if (uf->parent[x] != x) {
        printf("%d -> ", x);
        uf->parent[x] = find(uf, uf->parent[x]);  // Recursive call with path compression
    }
    
    printf("root = %d\n", uf->parent[x]);
    return uf->parent[x];
}

// UNION OPERATION: Merge sets containing x and y
void union_sets(UnionFind* uf, int x, int y) {
    printf("\n=== UNION(%d, %d) ===\n", x, y);
    
    // Find roots of both elements
    int root_x = find(uf, x);
    int root_y = find(uf, y);
    
    // If already in same set, nothing to do
    if (root_x == root_y) {
        printf("Elements %d and %d are already in the same set (root: %d)\n", x, y, root_x);
        return;
    }
    
    printf("Merging sets with roots %d and %d\n", root_x, root_y);
    
    // Union by rank: attach smaller tree under root of larger tree
    if (uf->rank[root_x] < uf->rank[root_y]) {
        uf->parent[root_x] = root_y;
        printf("Attached tree rooted at %d under tree rooted at %d\n", root_x, root_y);
    } else if (uf->rank[root_x] > uf->rank[root_y]) {
        uf->parent[root_y] = root_x;
        printf("Attached tree rooted at %d under tree rooted at %d\n", root_y, root_x);
    } else {
        // Same rank: attach one under the other and increase rank
        uf->parent[root_y] = root_x;
        uf->rank[root_x]++;
        printf("Same rank: attached %d under %d, increased rank of %d to %d\n", 
               root_y, root_x, root_x, uf->rank[root_x]);
    }
}

// Check if two elements are in the same set
bool are_connected(UnionFind* uf, int x, int y) {
    printf("\n=== CHECKING CONNECTION(%d, %d) ===\n", x, y);
    int root_x = find(uf, x);
    int root_y = find(uf, y);
    bool connected = (root_x == root_y);
    printf("Are %d and %d connected? %s\n", x, y, connected ? "YES" : "NO");
    return connected;
}

// Print current state of Union-Find
void print_state(UnionFind* uf) {
    printf("\nCurrent State:\n");
    printf("Element: ");
    for (int i = 0; i < uf->size; i++) {
        printf("%2d ", i);
    }
    printf("\nParent:  ");
    for (int i = 0; i < uf->size; i++) {
        printf("%2d ", uf->parent[i]);
    }
    printf("\nRank:    ");
    for (int i = 0; i < uf->size; i++) {
        printf("%2d ", uf->rank[i]);
    }
    printf("\n");
    
    // Show which sets exist
    printf("Sets: ");
    for (int i = 0; i < uf->size; i++) {
        if (uf->parent[i] == i) {  // This is a root
            printf("{");
            bool first = true;
            for (int j = 0; j < uf->size; j++) {
                if (find(uf, j) == i) {
                    if (!first) printf(",");
                    printf("%d", j);
                    first = false;
                }
            }
            printf("} ");
        }
    }
    printf("\n");
}

int main() {
    printf("=== UNION-FIND DEMONSTRATION ===\n");
    printf("Creating Union-Find with 6 elements (0-5)\n");
    
    // Create Union-Find with elements 0, 1, 2, 3, 4, 5
    UnionFind* uf = create_union_find(6);
    
    printf("\nInitial state: Each element is in its own set\n");
    print_state(uf);
    
    // Demonstrate Union operations
    union_sets(uf, 0, 1);  // Connect 0 and 1
    print_state(uf);
    
    union_sets(uf, 2, 3);  // Connect 2 and 3
    print_state(uf);
    
    union_sets(uf, 0, 2);  // Connect sets {0,1} and {2,3}
    print_state(uf);
    
    // Demonstrate Find operations
    printf("\n=== FIND OPERATIONS ===\n");
    find(uf, 3);
    find(uf, 1);
    
    // Demonstrate connectivity checks
    are_connected(uf, 0, 3);  // Should be connected
    are_connected(uf, 0, 4);  // Should not be connected
    
    // More unions
    union_sets(uf, 4, 5);  // Connect 4 and 5
    print_state(uf);
    
    union_sets(uf, 1, 4);  // Connect all elements into one set
    print_state(uf);
    
    // Final connectivity check
    are_connected(uf, 0, 5);  // Now should be connected
    
    // Cleanup
    free(uf->parent);
    free(uf->rank);
    free(uf);
    
    return 0;
}