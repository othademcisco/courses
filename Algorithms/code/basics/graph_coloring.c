/**
 * Graph Coloring - 3-Coloring Problem
 * 
 * Demonstrates the NP-Complete 3-COLORING problem using backtracking.
 * Also includes a greedy heuristic for comparison.
 * 
 * Complexity: 
 *   - Backtracking: O(3^n) worst-case
 *   - Greedy: O(n + m) where n = vertices, m = edges
 * 
 * Author: Research Graduate Course Material
 * Date: November 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define MAX_VERTICES 30

// Color definitions
typedef enum {
    UNCOLORED = 0,
    RED = 1,
    GREEN = 2,
    BLUE = 3
} Color;

const char* color_names[] = {"UNCOLORED", "RED", "GREEN", "BLUE"};

// Graph structure (adjacency matrix)
typedef struct {
    int adj[MAX_VERTICES][MAX_VERTICES];
    int num_vertices;
    Color coloring[MAX_VERTICES];
} Graph;

// Statistics
long long backtrack_calls = 0;
long long constraint_checks = 0;

// Function prototypes
bool is_safe_color(Graph *g, int vertex, Color color);
bool graph_coloring_backtrack(Graph *g, int vertex, int num_colors);
bool graph_coloring_greedy(Graph *g, int num_colors);
void print_coloring(Graph *g);
void reset_coloring(Graph *g);
void print_statistics(void);
Graph* create_simple_graph(void);
Graph* create_triangle_graph(void);
Graph* create_complete_graph(int n);
Graph* create_cycle_graph(int n);
Graph* create_petersen_graph(void);
void add_edge(Graph *g, int u, int v);
void visualize_graph(Graph *g);

/**
 * Check if coloring vertex with given color violates constraints
 */
bool is_safe_color(Graph *g, int vertex, Color color) {
    constraint_checks++;
    
    for (int i = 0; i < g->num_vertices; i++) {
        // If adjacent vertex has the same color, not safe
        if (g->adj[vertex][i] && g->coloring[i] == color) {
            return false;
        }
    }
    return true;
}

/**
 * Backtracking algorithm for graph coloring
 * Returns true if graph can be colored with num_colors
 */
bool graph_coloring_backtrack(Graph *g, int vertex, int num_colors) {
    backtrack_calls++;
    
    // Base case: all vertices colored
    if (vertex == g->num_vertices) {
        return true;
    }
    
    // Try each color for current vertex
    for (Color c = RED; c <= num_colors; c++) {
        if (is_safe_color(g, vertex, c)) {
            g->coloring[vertex] = c;
            
            // Recur for next vertex
            if (graph_coloring_backtrack(g, vertex + 1, num_colors)) {
                return true;
            }
            
            // Backtrack
            g->coloring[vertex] = UNCOLORED;
        }
    }
    
    return false;
}

/**
 * Greedy coloring algorithm (not guaranteed optimal)
 * Uses first-fit strategy
 */
bool graph_coloring_greedy(Graph *g, int num_colors) {
    for (int v = 0; v < g->num_vertices; v++) {
        // Try colors in order
        for (Color c = RED; c <= num_colors; c++) {
            if (is_safe_color(g, v, c)) {
                g->coloring[v] = c;
                break;
            }
        }
        
        // If no color works, return false
        if (g->coloring[v] == UNCOLORED) {
            return false;
        }
    }
    
    return true;
}

/**
 * Print the current coloring
 */
void print_coloring(Graph *g) {
    printf("Vertex coloring:\n");
    for (int i = 0; i < g->num_vertices; i++) {
        printf("  v%d: %s\n", i, color_names[g->coloring[i]]);
    }
    
    // Verify coloring
    printf("\nVerification:\n");
    bool valid = true;
    for (int i = 0; i < g->num_vertices; i++) {
        for (int j = i + 1; j < g->num_vertices; j++) {
            if (g->adj[i][j] && g->coloring[i] == g->coloring[j]) {
                printf("  ERROR: Vertices %d and %d both have color %s\n",
                       i, j, color_names[g->coloring[i]]);
                valid = false;
            }
        }
    }
    
    if (valid) {
        printf("  ✓ Coloring is valid!\n");
    }
}

/**
 * Reset all vertex colors to uncolored
 */
void reset_coloring(Graph *g) {
    for (int i = 0; i < g->num_vertices; i++) {
        g->coloring[i] = UNCOLORED;
    }
}

/**
 * Print statistics
 */
void print_statistics(void) {
    printf("\nStatistics:\n");
    printf("  Backtrack calls: %lld\n", backtrack_calls);
    printf("  Constraint checks: %lld\n", constraint_checks);
}

/**
 * Add undirected edge between vertices u and v
 */
void add_edge(Graph *g, int u, int v) {
    g->adj[u][v] = 1;
    g->adj[v][u] = 1;
}

/**
 * Create a simple test graph
 * Graph: 0---1---2
 *        |       |
 *        3-------4
 */
Graph* create_simple_graph(void) {
    Graph *g = (Graph*)calloc(1, sizeof(Graph));
    g->num_vertices = 5;
    
    add_edge(g, 0, 1);
    add_edge(g, 1, 2);
    add_edge(g, 2, 4);
    add_edge(g, 4, 3);
    add_edge(g, 3, 0);
    
    return g;
}

/**
 * Create triangle graph (3-clique)
 * Requires 3 colors
 */
Graph* create_triangle_graph(void) {
    Graph *g = (Graph*)calloc(1, sizeof(Graph));
    g->num_vertices = 3;
    
    add_edge(g, 0, 1);
    add_edge(g, 1, 2);
    add_edge(g, 2, 0);
    
    return g;
}

/**
 * Create complete graph K_n
 * Requires n colors
 */
Graph* create_complete_graph(int n) {
    Graph *g = (Graph*)calloc(1, sizeof(Graph));
    g->num_vertices = n;
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            add_edge(g, i, j);
        }
    }
    
    return g;
}

/**
 * Create cycle graph C_n
 * Requires 2 colors if n is even, 3 if n is odd
 */
Graph* create_cycle_graph(int n) {
    Graph *g = (Graph*)calloc(1, sizeof(Graph));
    g->num_vertices = n;
    
    for (int i = 0; i < n - 1; i++) {
        add_edge(g, i, i + 1);
    }
    add_edge(g, n - 1, 0);
    
    return g;
}

/**
 * Create Petersen graph (famous graph in theory)
 * Requires 3 colors
 */
Graph* create_petersen_graph(void) {
    Graph *g = (Graph*)calloc(1, sizeof(Graph));
    g->num_vertices = 10;
    
    // Outer pentagon
    for (int i = 0; i < 5; i++) {
        add_edge(g, i, (i + 1) % 5);
    }
    
    // Inner pentagram
    for (int i = 5; i < 10; i++) {
        add_edge(g, i, 5 + (i - 5 + 2) % 5);
    }
    
    // Connect outer to inner
    for (int i = 0; i < 5; i++) {
        add_edge(g, i, i + 5);
    }
    
    return g;
}

/**
 * Simple ASCII visualization of graph
 */
void visualize_graph(Graph *g) {
    printf("Graph structure (adjacency list):\n");
    for (int i = 0; i < g->num_vertices; i++) {
        printf("  v%d: ", i);
        bool first = true;
        for (int j = 0; j < g->num_vertices; j++) {
            if (g->adj[i][j]) {
                if (!first) printf(", ");
                printf("v%d", j);
                first = false;
            }
        }
        printf("\n");
    }
}

/**
 * Main function demonstrating various graph coloring scenarios
 */
int main(void) {
    printf("===========================================\n");
    printf("    Graph Coloring - NP-Complete Problem\n");
    printf("===========================================\n\n");
    
    clock_t start, end;
    double cpu_time;
    
    // Test 1: Simple graph with 3-coloring
    printf("Test 1: Simple Graph (5 vertices)\n");
    printf("-----------------------------------------\n");
    Graph *g1 = create_simple_graph();
    visualize_graph(g1);
    printf("\nTrying 3-coloring with backtracking...\n");
    
    backtrack_calls = 0;
    constraint_checks = 0;
    start = clock();
    
    if (graph_coloring_backtrack(g1, 0, 3)) {
        end = clock();
        cpu_time = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("SUCCESS! Graph is 3-colorable.\n\n");
        print_coloring(g1);
        printf("\nTime: %.6f seconds\n", cpu_time);
    } else {
        printf("FAILED: Graph is not 3-colorable.\n");
    }
    print_statistics();
    
    printf("\n\n");
    
    // Test 2: Triangle graph
    printf("Test 2: Triangle Graph (K₃)\n");
    printf("-----------------------------------------\n");
    Graph *g2 = create_triangle_graph();
    visualize_graph(g2);
    
    // Try with 2 colors (should fail)
    printf("\nTrying 2-coloring...\n");
    reset_coloring(g2);
    backtrack_calls = 0;
    constraint_checks = 0;
    
    if (graph_coloring_backtrack(g2, 0, 2)) {
        printf("SUCCESS! Graph is 2-colorable.\n\n");
        print_coloring(g2);
    } else {
        printf("FAILED: Graph is not 2-colorable (as expected).\n");
    }
    print_statistics();
    
    // Try with 3 colors (should succeed)
    printf("\nTrying 3-coloring...\n");
    reset_coloring(g2);
    backtrack_calls = 0;
    constraint_checks = 0;
    
    if (graph_coloring_backtrack(g2, 0, 3)) {
        printf("SUCCESS! Graph is 3-colorable.\n\n");
        print_coloring(g2);
    } else {
        printf("FAILED: Graph is not 3-colorable.\n");
    }
    print_statistics();
    
    printf("\n\n");
    
    // Test 3: Cycle graph
    printf("Test 3: Cycle Graph C₅ (odd cycle)\n");
    printf("-----------------------------------------\n");
    Graph *g3 = create_cycle_graph(5);
    visualize_graph(g3);
    
    printf("\nTrying 3-coloring with backtracking...\n");
    backtrack_calls = 0;
    constraint_checks = 0;
    start = clock();
    
    if (graph_coloring_backtrack(g3, 0, 3)) {
        end = clock();
        cpu_time = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("SUCCESS! Graph is 3-colorable.\n\n");
        print_coloring(g3);
        printf("\nTime: %.6f seconds\n", cpu_time);
    } else {
        printf("FAILED: Graph is not 3-colorable.\n");
    }
    print_statistics();
    
    printf("\n\n");
    
    // Test 4: Greedy vs Backtracking comparison
    printf("Test 4: Greedy vs Backtracking Comparison\n");
    printf("-----------------------------------------\n");
    Graph *g4 = create_petersen_graph();
    printf("Testing on Petersen graph (10 vertices)\n");
    visualize_graph(g4);
    
    // Greedy
    printf("\nGreedy 3-coloring:\n");
    reset_coloring(g4);
    backtrack_calls = 0;
    constraint_checks = 0;
    start = clock();
    
    if (graph_coloring_greedy(g4, 3)) {
        end = clock();
        cpu_time = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("SUCCESS!\n\n");
        print_coloring(g4);
        printf("\nTime: %.6f seconds\n", cpu_time);
        print_statistics();
    } else {
        printf("FAILED (greedy might not find solution even if one exists)\n");
    }
    
    // Backtracking
    printf("\n\nBacktracking 3-coloring:\n");
    reset_coloring(g4);
    backtrack_calls = 0;
    constraint_checks = 0;
    start = clock();
    
    if (graph_coloring_backtrack(g4, 0, 3)) {
        end = clock();
        cpu_time = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("SUCCESS!\n\n");
        print_coloring(g4);
        printf("\nTime: %.6f seconds\n", cpu_time);
        print_statistics();
    } else {
        printf("FAILED\n");
    }
    
    // Cleanup
    free(g1);
    free(g2);
    free(g3);
    free(g4);
    
    printf("\n===========================================\n");
    printf("Note: 3-COLORING is NP-Complete!\n");
    printf("2-COLORING is in P (check bipartiteness)\n");
    printf("===========================================\n");
    
    return 0;
}
