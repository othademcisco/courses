/**
 * SAT Solver - DPLL Algorithm with Optimizations
 * 
 * Implements the Davis-Putnam-Logemann-Loveland (DPLL) algorithm for solving
 * Boolean satisfiability problems. This is a complete backtracking algorithm
 * with unit propagation and pure literal elimination.
 * 
 * Complexity: O(2^n) worst-case, but optimizations make it practical for many instances
 * 
 * Author: Research Graduate Course Material
 * Date: November 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_VARS 50
#define MAX_CLAUSES 200
#define MAX_LITERALS_PER_CLAUSE 10

// Literal representation: positive = variable, negative = -variable
typedef int Literal;

// Clause structure
typedef struct {
    Literal literals[MAX_LITERALS_PER_CLAUSE];
    int size;
    bool satisfied;  // For optimization: track if clause is already satisfied
} Clause;

// Formula structure
typedef struct {
    Clause clauses[MAX_CLAUSES];
    int num_clauses;
    int num_vars;
} Formula;

// Assignment values
typedef enum {
    UNASSIGNED = 0,
    TRUE = 1,
    FALSE = -1
} Assignment;

// Global state
Assignment assignment[MAX_VARS];
int decision_level = 0;
long long num_decisions = 0;
long long num_conflicts = 0;

// Function prototypes
bool dpll(Formula *f);
bool unit_propagate(Formula *f);
int find_unit_clause(Formula *f);
int find_pure_literal(Formula *f);
bool all_clauses_satisfied(Formula *f);
bool has_empty_clause(Formula *f);
int choose_variable(Formula *f);
void set_variable(int var, Assignment value);
void unset_variable(int var);
bool evaluate_clause(Clause *c);
void print_solution(int num_vars);
void print_statistics(void);

/**
 * Main DPLL algorithm
 * Returns true if formula is satisfiable, false otherwise
 */
bool dpll(Formula *f) {
    num_decisions++;
    
    // Check base cases
    if (all_clauses_satisfied(f)) {
        return true;  // All clauses satisfied - SATISFIABLE
    }
    
    if (has_empty_clause(f)) {
        num_conflicts++;
        return false;  // Empty clause exists - UNSATISFIABLE
    }
    
    // Unit propagation: assign variables from unit clauses
    if (unit_propagate(f)) {
        if (dpll(f)) {
            return true;
        }
        // Undo unit propagation assignments will happen via backtracking
    }
    
    // Pure literal elimination: assign pure literals
    int pure_lit = find_pure_literal(f);
    if (pure_lit != 0) {
        int var = abs(pure_lit) - 1;
        Assignment value = (pure_lit > 0) ? TRUE : FALSE;
        set_variable(var, value);
        
        if (dpll(f)) {
            return true;
        }
        
        unset_variable(var);
        return false;
    }
    
    // Choose a variable to assign (decision point)
    int var = choose_variable(f);
    if (var == -1) {
        return all_clauses_satisfied(f);
    }
    
    // Try assigning TRUE
    decision_level++;
    set_variable(var, TRUE);
    if (dpll(f)) {
        return true;
    }
    decision_level--;
    
    // Try assigning FALSE
    decision_level++;
    set_variable(var, FALSE);
    if (dpll(f)) {
        return true;
    }
    decision_level--;
    
    // Backtrack
    unset_variable(var);
    return false;
}

/**
 * Unit Propagation: Find and assign unit clauses
 * Returns true if propagation occurred, false otherwise
 */
bool unit_propagate(Formula *f) {
    bool propagated = false;
    bool changed = true;
    
    while (changed) {
        changed = false;
        int unit_lit = find_unit_clause(f);
        
        if (unit_lit != 0) {
            int var = abs(unit_lit) - 1;
            Assignment value = (unit_lit > 0) ? TRUE : FALSE;
            
            if (assignment[var] == UNASSIGNED) {
                set_variable(var, value);
                propagated = true;
                changed = true;
            }
        }
    }
    
    return propagated;
}

/**
 * Find a unit clause (clause with exactly one unassigned literal)
 * Returns the literal, or 0 if no unit clause exists
 */
int find_unit_clause(Formula *f) {
    for (int i = 0; i < f->num_clauses; i++) {
        Clause *c = &f->clauses[i];
        
        if (c->satisfied) continue;
        
        int unassigned_lit = 0;
        int unassigned_count = 0;
        bool has_satisfied_lit = false;
        
        for (int j = 0; j < c->size; j++) {
            Literal lit = c->literals[j];
            int var = abs(lit) - 1;
            
            // Check if this literal satisfies the clause
            if ((lit > 0 && assignment[var] == TRUE) ||
                (lit < 0 && assignment[var] == FALSE)) {
                has_satisfied_lit = true;
                break;
            }
            
            // Check if this literal is unassigned
            if (assignment[var] == UNASSIGNED) {
                unassigned_lit = lit;
                unassigned_count++;
            }
        }
        
        // Unit clause: not satisfied and exactly one unassigned literal
        if (!has_satisfied_lit && unassigned_count == 1) {
            return unassigned_lit;
        }
    }
    
    return 0;
}

/**
 * Find a pure literal (appears only positive or only negative)
 * Returns the literal, or 0 if no pure literal exists
 */
int find_pure_literal(Formula *f) {
    bool appears_positive[MAX_VARS] = {false};
    bool appears_negative[MAX_VARS] = {false};
    
    // Scan all clauses to find literal polarities
    for (int i = 0; i < f->num_clauses; i++) {
        if (f->clauses[i].satisfied) continue;
        
        for (int j = 0; j < f->clauses[i].size; j++) {
            Literal lit = f->clauses[i].literals[j];
            int var = abs(lit) - 1;
            
            if (assignment[var] != UNASSIGNED) continue;
            
            if (lit > 0) {
                appears_positive[var] = true;
            } else {
                appears_negative[var] = true;
            }
        }
    }
    
    // Find a pure literal
    for (int var = 0; var < f->num_vars; var++) {
        if (assignment[var] == UNASSIGNED) {
            if (appears_positive[var] && !appears_negative[var]) {
                return var + 1;  // Pure positive
            }
            if (appears_negative[var] && !appears_positive[var]) {
                return -(var + 1);  // Pure negative
            }
        }
    }
    
    return 0;
}

/**
 * Check if all clauses are satisfied
 */
bool all_clauses_satisfied(Formula *f) {
    for (int i = 0; i < f->num_clauses; i++) {
        if (!evaluate_clause(&f->clauses[i])) {
            return false;
        }
    }
    return true;
}

/**
 * Check if any clause is empty (all literals false, none unassigned)
 */
bool has_empty_clause(Formula *f) {
    for (int i = 0; i < f->num_clauses; i++) {
        Clause *c = &f->clauses[i];
        
        if (c->satisfied) continue;
        
        bool all_false = true;
        bool has_unassigned = false;
        
        for (int j = 0; j < c->size; j++) {
            Literal lit = c->literals[j];
            int var = abs(lit) - 1;
            
            if (assignment[var] == UNASSIGNED) {
                has_unassigned = true;
                all_false = false;
                break;
            }
            
            // Check if literal is satisfied
            if ((lit > 0 && assignment[var] == TRUE) ||
                (lit < 0 && assignment[var] == FALSE)) {
                all_false = false;
                break;
            }
        }
        
        if (all_false && !has_unassigned) {
            return true;  // Empty clause found
        }
    }
    
    return false;
}

/**
 * Choose next unassigned variable (heuristic: first unassigned)
 * More sophisticated heuristics: VSIDS, DLIS, etc.
 */
int choose_variable(Formula *f) {
    for (int var = 0; var < f->num_vars; var++) {
        if (assignment[var] == UNASSIGNED) {
            return var;
        }
    }
    return -1;  // All variables assigned
}

/**
 * Set variable to given value and update clause satisfaction
 */
void set_variable(int var, Assignment value) {
    assignment[var] = value;
}

/**
 * Unset variable (for backtracking)
 */
void unset_variable(int var) {
    assignment[var] = UNASSIGNED;
}

/**
 * Evaluate if clause is satisfied under current assignment
 */
bool evaluate_clause(Clause *c) {
    for (int i = 0; i < c->size; i++) {
        Literal lit = c->literals[i];
        int var = abs(lit) - 1;
        
        // Clause is satisfied if any literal is true
        if ((lit > 0 && assignment[var] == TRUE) ||
            (lit < 0 && assignment[var] == FALSE)) {
            return true;
        }
        
        // Clause might still be satisfied (has unassigned literals)
        if (assignment[var] == UNASSIGNED) {
            // Keep checking
        }
    }
    
    // Check if all literals are false
    for (int i = 0; i < c->size; i++) {
        Literal lit = c->literals[i];
        int var = abs(lit) - 1;
        
        if (assignment[var] == UNASSIGNED) {
            return true;  // Could still be satisfied
        }
    }
    
    return false;  // All literals are false
}

/**
 * Print the satisfying assignment
 */
void print_solution(int num_vars) {
    printf("\n=== SATISFIABLE ===\n");
    printf("Solution found:\n");
    for (int i = 0; i < num_vars; i++) {
        printf("  x%d = %s\n", i + 1, 
               assignment[i] == TRUE ? "TRUE" : "FALSE");
    }
}

/**
 * Print solver statistics
 */
void print_statistics(void) {
    printf("\n=== Statistics ===\n");
    printf("Decisions made: %lld\n", num_decisions);
    printf("Conflicts encountered: %lld\n", num_conflicts);
}

/**
 * Main function with example SAT problems
 */
int main(void) {
    Formula f;
    
    printf("===========================================\n");
    printf("      DPLL SAT Solver Demo\n");
    printf("===========================================\n\n");
    
    // Example 1: Simple satisfiable formula
    // (x1 OR x2) AND (NOT x1 OR x3) AND (NOT x2 OR NOT x3)
    printf("Example 1: (x1 ∨ x2) ∧ (¬x1 ∨ x3) ∧ (¬x2 ∨ ¬x3)\n");
    printf("-----------------------------------------\n");
    
    f.num_vars = 3;
    f.num_clauses = 3;
    
    f.clauses[0] = (Clause){{1, 2}, 2, false};
    f.clauses[1] = (Clause){{-1, 3}, 2, false};
    f.clauses[2] = (Clause){{-2, -3}, 2, false};
    
    // Initialize
    for (int i = 0; i < MAX_VARS; i++) {
        assignment[i] = UNASSIGNED;
    }
    num_decisions = 0;
    num_conflicts = 0;
    
    if (dpll(&f)) {
        print_solution(f.num_vars);
    } else {
        printf("\n=== UNSATISFIABLE ===\n");
    }
    print_statistics();
    
    printf("\n\n");
    
    // Example 2: Unsatisfiable formula
    // (x1) AND (NOT x1)
    printf("Example 2: (x1) ∧ (¬x1)\n");
    printf("-----------------------------------------\n");
    
    f.num_vars = 1;
    f.num_clauses = 2;
    
    f.clauses[0] = (Clause){{1}, 1, false};
    f.clauses[1] = (Clause){{-1}, 1, false};
    
    // Reset
    for (int i = 0; i < MAX_VARS; i++) {
        assignment[i] = UNASSIGNED;
    }
    num_decisions = 0;
    num_conflicts = 0;
    
    if (dpll(&f)) {
        print_solution(f.num_vars);
    } else {
        printf("\n=== UNSATISFIABLE ===\n");
    }
    print_statistics();
    
    printf("\n\n");
    
    // Example 3: 3-SAT instance
    // (x1 OR x2 OR x3) AND (NOT x1 OR NOT x2 OR x3) AND (x1 OR NOT x2 OR NOT x3)
    printf("Example 3: (x1 ∨ x2 ∨ x3) ∧ (¬x1 ∨ ¬x2 ∨ x3) ∧ (x1 ∨ ¬x2 ∨ ¬x3)\n");
    printf("-----------------------------------------\n");
    
    f.num_vars = 3;
    f.num_clauses = 3;
    
    f.clauses[0] = (Clause){{1, 2, 3}, 3, false};
    f.clauses[1] = (Clause){{-1, -2, 3}, 3, false};
    f.clauses[2] = (Clause){{1, -2, -3}, 3, false};
    
    // Reset
    for (int i = 0; i < MAX_VARS; i++) {
        assignment[i] = UNASSIGNED;
    }
    num_decisions = 0;
    num_conflicts = 0;
    
    if (dpll(&f)) {
        print_solution(f.num_vars);
    } else {
        printf("\n=== UNSATISFIABLE ===\n");
    }
    print_statistics();
    
    return 0;
}
