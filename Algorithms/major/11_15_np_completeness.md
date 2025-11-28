# Lectures 11 & 15: NP-Completeness

**Dates:** 21/10/2025, 07/11/2025  
**Reference:** [B1, Ch. 8]

---

## 📚 Overview

These lectures introduce the theory of NP-completeness, polynomial-time reductions, and prove NP-hardness of classical problems like TSP and 3-dimensional matching.

---

## 🎯 Learning Objectives

- Understand complexity classes P and NP
- Learn polynomial-time reductions
- Prove NP-completeness using reductions
- Understand implications for algorithm design

---

## 1. Complexity Classes

### 1.1 Class P (Polynomial Time)

**Definition:** Problems solvable in polynomial time

$$P = \{L : \exists \text{ algorithm } A \text{ that decides } L \text{ in } O(n^k) \text{ time}\}$$

**Examples:**
- Sorting
- Shortest paths
- MST
- Matching in bipartite graphs

### 1.2 Class NP (Nondeterministic Polynomial)

**Definition:** Problems whose solutions can be **verified** in polynomial time

**Formal:** $L \in NP$ if there exists:
- Polynomial-time algorithm $V$ (verifier)
- Certificate $c$ of polynomial size

Such that: $x \in L \iff \exists c$ where $V(x, c) = $ YES

**Examples:**
- SAT (Satisfiability)
- Hamiltonian Path
- Traveling Salesman Problem
- Subset Sum

### 1.3 P vs NP Question

**Key question:** Does $P = NP$?

**Meaning:**
- If $P = NP$: Every problem with efficiently verifiable solution has efficiently computable solution
- If $P \neq NP$: Some problems fundamentally harder to solve than to verify

**Status:** **Open problem!** (Clay Millennium Prize $1,000,000)

**Belief:** Most computer scientists believe $P \neq NP$

---

## 2. Polynomial-Time Reductions

### 2.1 Definition

**Problem A reduces to problem B** ($A \leq_P B$) if:
- There exists polynomial-time algorithm $f$ that transforms instances of $A$ to instances of $B$
- Such that: $x$ is YES-instance of $A$ $\iff$ $f(x)$ is YES-instance of $B$

### 2.2 Reduction Diagram

```mermaid
flowchart LR
    A[Problem A instance x] -->|f polynomial time| B[Problem B instance f x]
    B -->|Solve B| C[Answer for f x]
    C -->|Same answer| D[Answer for x]
```

### 2.3 Implications

If $A \leq_P B$:
1. If $B \in P$, then $A \in P$
2. If $A \notin P$, then $B \notin P$
3. If $B$ is NP-hard and $A \leq_P B$, then $A$ is NP-hard

**Contrapositive:** If $A$ is hard and $A \leq_P B$, then $B$ is also hard

---

## 3. NP-Completeness

### 3.1 Definition

Problem $L$ is **NP-complete** if:
1. $L \in NP$ (solutions verifiable in polynomial time)
2. $L$ is NP-hard (every problem in NP reduces to $L$)

### 3.2 Significance

**If any NP-complete problem has polynomial algorithm, then $P = NP$!**

**Thousands of NP-complete problems known:**
- SAT, 3-SAT
- Clique, Independent Set, Vertex Cover
- Hamiltonian Path/Cycle
- Traveling Salesman Problem (decision version)
- Subset Sum, Knapsack
- Graph Coloring

### 3.3 Cook-Levin Theorem

**Theorem:** SAT (Boolean Satisfiability) is NP-complete

**Proof idea:** Any NP problem can be encoded as SAT instance
- Simulate nondeterministic Turing machine
- Variables represent computation
- Clauses enforce valid computation

**Implication:** To prove new problem NP-complete, reduce from known NP-complete problem

---

## 4. Classic Reductions

### 4.1 3-SAT

**Problem:** Given Boolean formula in CNF with 3 literals per clause, is it satisfiable?

**Example:**
$$(x_1 \vee \neg x_2 \vee x_3) \wedge (\neg x_1 \vee x_2 \vee \neg x_4) \wedge (x_2 \vee x_3 \vee x_4)$$

**Status:** NP-complete (reduced from SAT)

### 4.2 Independent Set

**Problem:** Given graph $G$ and integer $k$, does $G$ have independent set of size $\geq k$?

**Independent set:** Subset of vertices with no edges between them

**Reduction from 3-SAT:**

**Construction:**
- For each clause, create triangle of 3 vertices (one per literal)
- Connect contradictory literals across clauses
- Set $k$ = number of clauses

**Correctness:**
- 3-SAT has solution $\iff$ Independent Set of size $k$ exists
- Each clause contributes exactly one true literal to independent set

---

## 4.2.1 Independent Set: Deep Dive

### Problem Definition

**Independent Set (Decision Version):**

**Input:**
- Graph $G = (V, E)$
- Integer $k$

**Question:** Does there exist an independent set $I \subseteq V$ with $|I| \geq k$?

**Independent Set:** A subset $I \subseteq V$ such that no two vertices in $I$ are adjacent.

**Formal:** $I$ is independent $\iff \forall u, v \in I, (u,v) \notin E$

**Optimization Version:** Find maximum independent set (largest possible $I$).

### Examples

**Example 1: Simple graph**
```
Graph:
    1 --- 2
    |     |
    3 --- 4

Edges: {(1,2), (1,3), (2,4), (3,4)}

Independent sets:
  - {1, 4}: No edge between them ✓ (size 2)
  - {2, 3}: No edge between them ✓ (size 2)
  - {1}: Trivially independent ✓ (size 1)
  - {2}: Trivially independent ✓ (size 1)
  - {1, 2}: Edge (1,2) exists ✗
  - {1, 3}: Edge (1,3) exists ✗

Maximum independent set: {1, 4} or {2, 3} (size 2)

Question: k = 2? Answer: YES
Question: k = 3? Answer: NO
```

**Example 2: Triangle**
```
Graph:
    1
   / \
  2---3

Edges: {(1,2), (1,3), (2,3)}

Independent sets:
  - {1}, {2}, {3}: All valid (size 1)
  - {1, 2}: Edge exists ✗
  - {1, 3}: Edge exists ✗
  - {2, 3}: Edge exists ✗

Maximum independent set: Any single vertex (size 1)
```

**Example 3: Path**
```
Graph: 1 --- 2 --- 3 --- 4 --- 5

Maximum independent set: {1, 3, 5} (size 3)
No edges between these vertices ✓
```

**Example 4: Complete graph $K_n$**
```
Every pair of vertices connected

Maximum independent set: Any single vertex (size 1)
```

### Applications

1. **Social Networks:** Find groups with no mutual conflicts
2. **Scheduling:** Select non-overlapping time slots
3. **Wireless Networks:** Choose non-interfering transmission channels
4. **Register Allocation:** Assign variables to registers (no conflicts)

### NP-Completeness of Independent Set

**Theorem:** Independent Set is NP-complete.

**Proof:**

**Step 1 (In NP):**
- **Certificate:** Subset $I \subseteq V$
- **Verification Algorithm:**
  ```python
  def verify_independent_set(G, I, k):
      # Check size
      if len(I) < k:
          return False
      
      # Check no edges between vertices in I
      for u in I:
          for v in I:
              if u != v and (u, v) in G.edges():
                  return False
      
      return True
  ```
- **Time complexity:** $O(|I|^2) = O(|V|^2)$ (polynomial) ✓

**Step 2 (NP-hard):** Reduce from 3-SAT

**Reduction: 3-SAT $\leq_P$ Independent Set**

**Given:** 3-SAT formula $\phi$ with $m$ clauses
$$\phi = C_1 \wedge C_2 \wedge \cdots \wedge C_m$$
where each clause $C_i = (l_{i1} \vee l_{i2} \vee l_{i3})$

**Construction:**

1. **Vertices:** For each literal in each clause, create a vertex
   - Clause $C_i$ has 3 literals → 3 vertices
   - Total: $3m$ vertices

2. **Edges:** Add two types of edges:
   - **Within-clause edges:** Connect all 3 vertices within same clause (triangle)
   - **Contradiction edges:** Connect vertices representing contradictory literals ($x$ and $\neg x$) across different clauses

3. **Target:** $k = m$ (number of clauses)

**Visual Example:**

3-SAT formula: $(x_1 \vee \neg x_2 \vee x_3) \wedge (\neg x_1 \vee x_2 \vee \neg x_3)$

```
Clause C₁: (x₁ ∨ ¬x₂ ∨ x₃)        Clause C₂: (¬x₁ ∨ x₂ ∨ ¬x₃)

    x₁                                 ¬x₁
   /  \                               /  \
 ¬x₂--x₃                            x₂--¬x₃

Triangle 1                         Triangle 2

Contradiction edges (dashed):
  x₁ ---- ¬x₁
  ¬x₂ ---- x₂
  x₃ ---- ¬x₃
```

**Correctness:**

**Claim:** $\phi$ is satisfiable $\iff$ $G$ has independent set of size $k = m$

**Proof ($\Rightarrow$):** Suppose $\phi$ has satisfying assignment $\alpha$
- Each clause $C_i$ has at least one true literal under $\alpha$
- Select one true literal from each clause
- These $m$ vertices form independent set:
  - **No within-clause edges:** We pick only one vertex per clause
  - **No contradiction edges:** Can't pick both $x$ and $\neg x$ (assignment consistent)
- Size = $m = k$ ✓

**Proof ($\Leftarrow$):** Suppose $G$ has independent set $I$ of size $m$
- $|I| = m$ and each clause has triangle
- Must pick exactly one vertex from each clause (can't pick 2+ from same triangle)
- Set corresponding literals to TRUE
- No contradictions (no $x$ and $\neg x$ both selected, else edge in $I$)
- Each clause has at least one true literal
- This is satisfying assignment ✓

**Time complexity:** $O(m)$ (polynomial) ✓

**Conclusion:** Independent Set is NP-complete!

---

## 4.2.2 Comparison: Independent Set vs Vertex Cover vs Set Cover

### Three-Way Comparison Table

| Aspect | Independent Set | Vertex Cover | Set Cover |
|--------|----------------|--------------|-----------|
| **Input** | Graph $G = (V,E)$, integer $k$ | Graph $G = (V,E)$, integer $k$ | Universe $U$, sets $\mathcal{S}$, integer $k$ |
| **Goal** | Find $k$ vertices with NO edges | Find $k$ vertices covering ALL edges | Find $k$ sets covering ALL elements |
| **Constraint** | No edges WITHIN selected set | All edges have endpoint in set | All elements in some selected set |
| **Optimization** | Maximize $\|I\|$ | Minimize $\|C\|$ | Minimize $\|\mathcal{C}\|$ |
| **Complementary?** | Yes (with VC) | Yes (with IS) | No |
| **Generality** | Graph-specific | Graph-specific | Most general |
| **NP-Complete** | Yes | Yes | Yes |
| **Approximation** | Hard (no constant factor) | 2-approximation | $\ln n$-approximation |

### Fundamental Relationship: IS and VC are Complements

**Theorem:** $I$ is independent set $\iff$ $V \setminus I$ is vertex cover

**Proof ($\Rightarrow$):** Suppose $I$ is independent set
- For any edge $(u,v)$: cannot have both $u, v \in I$ (else not independent)
- Therefore at least one of $u, v$ is in $V \setminus I$
- So $V \setminus I$ covers all edges
- $V \setminus I$ is vertex cover ✓

**Proof ($\Leftarrow$):** Suppose $C = V \setminus I$ is vertex cover
- Every edge has at least one endpoint in $C$
- Therefore no edge has both endpoints in $I$
- $I$ is independent set ✓

**Consequence:** 
$$\text{max independent set} + \text{min vertex cover} = |V|$$

**Example:**
```
Graph:
    1 --- 2
    |     |
    3 --- 4

Maximum independent set: {1, 4} (size 2)
Minimum vertex cover: {2, 3} (size 2)

Check: 2 + 2 = 4 = |V| ✓
Complement: V \ {1,4} = {2,3} ✓
```

### Direct Reduction: Independent Set $\leq_P$ Vertex Cover

**Construction:** Given Independent Set instance $(G, k)$
- Output: Vertex Cover instance $(G, k' = |V| - k)$

**Correctness:**
$$G \text{ has independent set of size } k \iff G \text{ has vertex cover of size } |V| - k$$

**Example:**
```
Graph: 1 --- 2 --- 3

Independent Set question: k = 2?
Vertex Cover question: k' = 3 - 2 = 1?

IS: {1, 3} is independent (size 2) → YES
VC: {2} is vertex cover (size 1) → YES

Complement check: V \ {1,3} = {2} ✓
```

### Comparison with Set Cover

**Key Insight:** Vertex Cover is special case of Set Cover, but Independent Set is NOT!

**Vertex Cover → Set Cover (Shown in 4.4.4):**
- Universe = Edges
- Sets = {edges incident to each vertex}

**Independent Set → Set Cover?**
- **No direct reduction!**
- Independent Set has "negative constraint" (no edges within)
- Set Cover has "positive constraint" (cover all elements)

**However, all three are NP-complete through different reduction chains:**

```mermaid
graph LR
    SAT[3-SAT] --> IS[Independent Set]
    IS --> VC[Vertex Cover]
    VC --> SC[Set Cover]
    IS -.complement.-> VC
```

### Detailed Side-by-Side Example

**Same graph, three different problems:**

```
Graph:
      a --- b
      |     |
      c --- d

Edges: {(a,b), (a,c), (b,d), (c,d)}
```

**1. Independent Set (maximize):**
```
Question: Maximum independent set?

Try {a, d}:
  - Edge (a,d)? NO ✓
  Independent set ✓ (size 2)

Try {b, c}:
  - Edge (b,c)? NO ✓
  Independent set ✓ (size 2)

Try {a, b, c}:
  - Edge (a,b)? YES ✗
  Not independent

Maximum: {a, d} or {b, c} (size 2)
```

**2. Vertex Cover (minimize):**
```
Question: Minimum vertex cover?

Try {b, c}:
  - (a,b): b ∈ cover ✓
  - (a,c): c ∈ cover ✓
  - (b,d): b ∈ cover ✓
  - (c,d): c ∈ cover ✓
  Vertex cover ✓ (size 2)

Try {a}:
  - (c,d): a ∉ cover, need c or d ✗

Minimum: {b, c} or {a, d} (size 2)

Check complement: V \ {a,d} = {b,c} ✓
```

**3. Set Cover (map from VC):**
```
Universe U = {e₁, e₂, e₃, e₄}
  where e₁=(a,b), e₂=(a,c), e₃=(b,d), e₄=(c,d)

Sets:
  Sₐ = {e₁, e₂}
  Sᵦ = {e₁, e₃}
  Sᴄ = {e₂, e₄}
  Sᵈ = {e₃, e₄}

Question: Minimum set cover?

Try {Sᵦ, Sᴄ}:
  - e₁ ∈ Sᵦ ✓
  - e₂ ∈ Sᴄ ✓
  - e₃ ∈ Sᵦ ✓
  - e₄ ∈ Sᴄ ✓
  Set cover ✓ (size 2)

Minimum: {Sᵦ, Sᴄ} or {Sₐ, Sᵈ} (size 2)

Correspondence: {b,c} ↔ {Sᵦ, Sᴄ} ✓
```

### Approximation Hardness Comparison

| Problem | Best Known Approximation | Hardness Result |
|---------|-------------------------|-----------------|
| **Independent Set** | $O(n / \log^2 n)$ | Cannot approximate within $n^{1-\epsilon}$ unless P=NP |
| **Vertex Cover** | 2 | Hard to beat 2 (UGC conjecture) |
| **Set Cover** | $\ln n$ | Hard to beat $(1-\epsilon)\ln n$ unless P=NP |

**Observation:** Independent Set is HARDEST to approximate!

### Practical Algorithms

**Independent Set:**
```python
def max_independent_set_greedy(G):
    """Greedy heuristic (no approximation guarantee)"""
    I = set()
    remaining = set(G.vertices())
    
    while remaining:
        # Pick vertex with minimum degree in remaining graph
        v = min(remaining, key=lambda u: 
                len([w for w in G.neighbors(u) if w in remaining]))
        I.add(v)
        # Remove v and all neighbors
        remaining.discard(v)
        remaining -= set(G.neighbors(v))
    
    return I
```

**Vertex Cover (2-approximation):**
```python
def vertex_cover_2approx(G):
    """Guaranteed 2-approximation"""
    cover = set()
    edges = list(G.edges())
    
    while edges:
        u, v = edges[0]
        cover.update({u, v})
        edges = [(a, b) for (a, b) in edges 
                 if a not in {u, v} and b not in {u, v}]
    
    return cover
```

### Summary of Relationships

**Complementary (in same graph):**
- Independent Set ↔ Vertex Cover
- $I$ independent $\iff$ $V \setminus I$ vertex cover

**Reduction chain:**
- 3-SAT $\leq_P$ Independent Set
- Independent Set $\leq_P$ Vertex Cover (complement)
- Vertex Cover $\leq_P$ Set Cover (special case)

**All NP-complete but different structure:**
- Independent Set: No edges within
- Vertex Cover: All edges touched
- Set Cover: All elements covered

### 4.3 Vertex Cover

**Problem:** Given graph $G$ and integer $k$, is there a vertex cover of size $\leq k$?

**Vertex cover:** Subset $S$ of vertices such that every edge has at least one endpoint in $S$

**Key observation:** $S$ is vertex cover $\iff$ $V - S$ is independent set

**Reduction:** Independent Set $\leq_P$ Vertex Cover
- Same graph, set $k' = |V| - k$
- $G$ has independent set of size $k$ $\iff$ $G$ has vertex cover of size $|V| - k$

---

## 4.4 Set Cover vs Vertex Cover: Detailed Comparison

### 4.4.1 Set Cover Problem

**Problem Statement:**

**Input:**
- Universe $U = \{u_1, u_2, \ldots, u_n\}$ of $n$ elements
- Collection $\mathcal{S} = \{S_1, S_2, \ldots, S_m\}$ where each $S_i \subseteq U$
- Integer $k$

**Question:** Does there exist a subcollection $\mathcal{C} \subseteq \mathcal{S}$ with $|\mathcal{C}| \leq k$ such that $\bigcup_{S \in \mathcal{C}} S = U$?

**Informal:** Cover all universe elements using at most $k$ sets from the collection.

**Example:**
```
Universe U = {1, 2, 3, 4, 5}
Sets:
  S₁ = {1, 2, 3}
  S₂ = {2, 4}
  S₃ = {3, 4, 5}
  S₄ = {1, 5}

Question: Can we cover U with k = 2 sets?
Answer: YES → {S₁, S₃} covers {1,2,3} ∪ {3,4,5} = {1,2,3,4,5} = U
```

### 4.4.2 Vertex Cover Problem (Revisited)

**Problem Statement:**

**Input:**
- Graph $G = (V, E)$
- Integer $k$

**Question:** Does there exist subset $C \subseteq V$ with $|C| \leq k$ such that every edge $e \in E$ has at least one endpoint in $C$?

**Informal:** Select at most $k$ vertices such that every edge is "covered" (incident to at least one selected vertex).

**Example:**
```
Graph:
    1 --- 2
    |     |
    3 --- 4

Edges: {(1,2), (1,3), (2,4), (3,4)}

Question: Can we cover all edges with k = 2 vertices?
Answer: YES → {1, 4} covers all edges:
  - (1,2): covered by 1 ✓
  - (1,3): covered by 1 ✓
  - (2,4): covered by 4 ✓
  - (3,4): covered by 4 ✓
```

### 4.4.3 Key Differences

| Aspect | Set Cover | Vertex Cover |
|--------|-----------|--------------|
| **Input Structure** | Universe + Sets | Graph |
| **What to Cover** | Universe elements | Edges |
| **Cover With** | Sets from collection | Vertices |
| **Generality** | More general | Special case of Set Cover |
| **Approximability** | Hard to approximate better than $\ln n$ | 2-approximation exists |
| **NP-Completeness** | NP-complete | NP-complete |

**Relationship:** Vertex Cover is a **special case** of Set Cover!

### 4.4.4 Reduction: Vertex Cover $\leq_P$ Set Cover

**Theorem:** Vertex Cover can be reduced to Set Cover.

**Construction:**

Given Vertex Cover instance $(G = (V, E), k)$:

1. **Universe:** $U = E$ (each edge is an element)
2. **Sets:** For each vertex $v \in V$, create set $S_v = \{e \in E : v \text{ is endpoint of } e\}$
   - $S_v$ contains all edges incident to vertex $v$
3. **Budget:** Same $k$

**Formal mapping:**
$$f(G, k) = (U = E, \mathcal{S} = \{S_v : v \in V\}, k)$$

**Example:**

**Vertex Cover instance:**
```
Graph G:
    a --- b
    |     |
    c --- d

Edges: E = {e₁=(a,b), e₂=(a,c), e₃=(b,d), e₄=(c,d)}
k = 2
```

**Set Cover instance after reduction:**
```
Universe U = {e₁, e₂, e₃, e₄}

Sets (one per vertex):
  Sₐ = {e₁, e₂}     (edges incident to a)
  Sᵦ = {e₁, e₃}     (edges incident to b)
  Sᴄ = {e₂, e₄}     (edges incident to c)
  Sᵈ = {e₃, e₄}     (edges incident to d)

k = 2
```

**Correctness Proof:**

**Claim:** $G$ has vertex cover of size $\leq k$ $\iff$ Set Cover instance has solution of size $\leq k$

**Proof ($\Rightarrow$):** Suppose $C \subseteq V$ is vertex cover of size $\leq k$
- Every edge $e = (u,v)$ has at least one endpoint in $C$
- Therefore, $e \in S_u$ or $e \in S_v$ (or both)
- The collection $\{S_v : v \in C\}$ covers all edges
- Size $|\{S_v : v \in C\}| = |C| \leq k$
- This is a valid Set Cover solution

**Proof ($\Leftarrow$):** Suppose $\mathcal{C} = \{S_{v_1}, S_{v_2}, \ldots, S_{v_t}\}$ is Set Cover solution with $t \leq k$
- $\mathcal{C}$ covers all edges in $U = E$
- Every edge $e$ is in at least one set $S_{v_i}$
- This means $v_i$ is an endpoint of $e$
- Therefore $C = \{v_1, v_2, \ldots, v_t\}$ is a vertex cover
- Size $|C| = t \leq k$

**Time complexity:** $O(|V| + |E|)$ (polynomial) ✓

**Conclusion:** Vertex Cover $\leq_P$ Set Cover

### 4.4.5 Why Set Cover is More General

**Observation:** Not every Set Cover instance corresponds to a Vertex Cover instance.

**Example of "non-graph" Set Cover:**
```
Universe U = {1, 2, 3, 4, 5, 6}
Sets:
  S₁ = {1, 2, 3, 4}
  S₂ = {3, 4, 5, 6}
  S₃ = {1, 5}
```

This cannot be directly represented as Vertex Cover because:
- Sets can have arbitrary overlaps
- Sets can have more than 2 elements (edges have exactly 2 endpoints)
- Structure doesn't correspond to graph incidence

### 4.4.6 Detailed Example: Both Problems Side-by-Side

**Problem:** Cover/protect a network

**Scenario:** Security cameras covering hallway intersections

**As Vertex Cover:**
```
Graph of hallways:
      1 --- 2
      |     |
      3 --- 4 --- 5

Vertices = Intersections
Edges = Hallways

Vertex Cover: Place cameras at intersections
Each camera covers all hallways meeting at that intersection

Solution: Vertices {2, 3} cover all edges
  - Edge (1,2): covered by 2 ✓
  - Edge (1,3): covered by 3 ✓
  - Edge (2,4): covered by 2 ✓
  - Edge (3,4): covered by 3 ✓
  - Edge (4,5): covered by 4? NO!
  
Actually need: {2, 3, 5} or {1, 4} - minimum is 2 vertices
Correct minimum: {1, 4} or {2, 3, 5}? 
Let's verify {1, 4}:
  - (1,2): 1 ✓
  - (1,3): 1 ✓
  - (2,4): 4 ✓
  - (3,4): 4 ✓
  - (4,5): 4 ✓
YES! Minimum = 2
```

**As Set Cover:**
```
Universe = Hallways = {h₁₂, h₁₃, h₂₄, h₃₄, h₄₅}

Sets (one per intersection):
  S₁ = {h₁₂, h₁₃}
  S₂ = {h₁₂, h₂₄}
  S₃ = {h₁₃, h₃₄}
  S₄ = {h₂₄, h₃₄, h₄₅}
  S₅ = {h₄₅}

Solution: {S₁, S₄} covers all hallways
  - h₁₂ ∈ S₁ ✓
  - h₁₃ ∈ S₁ ✓
  - h₂₄ ∈ S₄ ✓
  - h₃₄ ∈ S₄ ✓
  - h₄₅ ∈ S₄ ✓

Same answer! (vertices 1,4 ↔ sets S₁, S₄)
```

### 4.4.7 Reduction in Reverse: Set Cover to Vertex Cover?

**Question:** Can we reduce Set Cover to Vertex Cover?

**Answer:** Not directly! Vertex Cover is restricted to graph structure.

However, we can reduce Set Cover to other graph problems:
- Set Cover $\leq_P$ Hitting Set
- Set Cover $\leq_P$ Dominating Set (in hypergraphs)

### 4.4.8 NP-Completeness Proofs

**Vertex Cover is NP-Complete:**

**Step 1 (In NP):**
- Certificate: Subset $C \subseteq V$
- Verification: Check $|C| \leq k$ and every edge has endpoint in $C$
- Time: $O(|E|)$ ✓

**Step 2 (NP-hard):**
- Reduce from Independent Set (shown earlier)
- Or reduce from 3-SAT directly

**Set Cover is NP-Complete:**

**Step 1 (In NP):**
- Certificate: Subcollection $\mathcal{C} \subseteq \mathcal{S}$
- Verification: Check $|\mathcal{C}| \leq k$ and $\bigcup_{S \in \mathcal{C}} S = U$
- Time: $O(|\mathcal{S}| \cdot |U|)$ ✓

**Step 2 (NP-hard):**
- Reduce from Vertex Cover (shown above)
- Or reduce from 3-SAT (more complex)

### 4.4.9 Approximation Algorithms

**Vertex Cover:**
- **2-approximation** exists (simple greedy or matching-based)
- **Algorithm:** Repeatedly pick both endpoints of an edge, remove covered edges
- **Guarantee:** Solution size $\leq 2 \cdot OPT$

```python
def vertex_cover_2approx(G):
    """2-approximation for Vertex Cover"""
    cover = set()
    edges = list(G.edges())
    
    while edges:
        # Pick arbitrary edge
        u, v = edges[0]
        # Add both endpoints
        cover.add(u)
        cover.add(v)
        # Remove all edges incident to u or v
        edges = [(a, b) for (a, b) in edges 
                 if a not in {u, v} and b not in {u, v}]
    
    return cover
```

**Set Cover:**
- **$\ln n$-approximation** (best possible unless P=NP)
- **Greedy algorithm:** Repeatedly pick set covering most uncovered elements
- **Cannot approximate better** than $(1 - \epsilon) \ln n$ unless P=NP

```python
def set_cover_greedy(U, S):
    """Greedy ln(n)-approximation for Set Cover"""
    uncovered = set(U)
    cover = []
    
    while uncovered:
        # Find set covering most uncovered elements
        best_set = max(S, key=lambda s: len(s & uncovered))
        cover.append(best_set)
        uncovered -= best_set
    
    return cover
```

### 4.4.10 Summary Table

| Property | Vertex Cover | Set Cover |
|----------|--------------|-----------|
| **Input** | Graph $G = (V,E)$, integer $k$ | Universe $U$, sets $\mathcal{S}$, integer $k$ |
| **Cover** | Edges (with vertices) | Elements (with sets) |
| **Structure** | Graph-based | Arbitrary sets |
| **Generality** | Special case | General |
| **NP-Complete** | Yes | Yes |
| **Best Approximation** | 2 | $\ln n$ |
| **Hardness of Approximation** | Hard to do better | Cannot beat $\ln n$ |
| **Reduction** | VC $\leq_P$ SC ✓ | SC $\leq_P$ VC ✗ |

### 4.4.11 Practice Problem

**Problem:** Determine if the following instances have solutions.

**Vertex Cover Instance:**
```
Graph: Triangle + tail
    1
   / \
  2---3---4

k = 2
```

**Solution:**
- Vertices {1, 3} cover all edges:
  - (1,2): 1 ✓
  - (1,3): both ✓
  - (2,3): 3 ✓
  - (3,4): 3 ✓
- **Answer:** YES, {1, 3} is a vertex cover of size 2

**Corresponding Set Cover Instance:**
```
U = {e₁₂, e₁₃, e₂₃, e₃₄}

S₁ = {e₁₂, e₁₃}
S₂ = {e₁₂, e₂₃}
S₃ = {e₁₃, e₂₃, e₃₄}
S₄ = {e₃₄}

k = 2
```

**Solution:**
- Sets {S₁, S₃} cover all elements:
  - e₁₂ ∈ S₁ ✓
  - e₁₃ ∈ S₁ ✓
  - e₂₃ ∈ S₃ ✓
  - e₃₄ ∈ S₃ ✓
- **Answer:** YES, {S₁, S₃} covers U with 2 sets

**Correspondence:** Vertices {1, 3} ↔ Sets {S₁, S₃} ✓

---

## 5. TSP is NP-Complete

### 5.1 Traveling Salesman Problem (Decision Version)

**Input:**
- Complete graph $G = (V, E)$ with edge weights $w: E \to \mathbb{Z}^+$
- Integer $k$

**Question:** Does there exist Hamiltonian cycle with total weight $\leq k$?

### 5.2 Hamiltonian Cycle

**Problem:** Does graph have cycle visiting each vertex exactly once?

**Status:** NP-complete

### 5.3 Reduction: Hamiltonian Cycle $\leq_P$ TSP

**Construction:**
Given graph $G = (V, E)$:
1. Create complete graph $G' = (V, E')$ on same vertices
2. Edge weights:
   $$w(u,v) = \begin{cases} 1 & \text{if } (u,v) \in E \\ 2 & \text{if } (u,v) \notin E \end{cases}$$
3. Set $k = |V|$

**Correctness:**
- $G$ has Hamiltonian cycle $\iff$ $G'$ has TSP tour with cost $\leq |V|$
- Hamiltonian cycle in $G$ uses only weight-1 edges → total cost $|V|$
- Any cycle using weight-2 edge has cost $> |V|$

**Conclusion:** TSP is NP-complete!

---

## 6. 3-Dimensional Matching

### 6.1 Problem Statement

**Input:** Three disjoint sets $X, Y, Z$ of size $n$ each, and set $T \subseteq X \times Y \times Z$ of triples

**Question:** Does there exist perfect 3D matching $M \subseteq T$ such that each element appears in exactly one triple?

**Example:**
```
X = {x1, x2, x3}
Y = {y1, y2, y3}
Z = {z1, z2, z3}

T = {(x1,y1,z1), (x1,y2,z2), (x2,y2,z3), (x3,y3,z1)}

Perfect matching: {(x1,y1,z1), (x2,y2,z3), (x3,y3,z?)} - NO!
```

### 6.2 NP-Completeness of 3D-Matching

**Status:** NP-complete (reduced from 3-SAT)

**Reduction sketch:**
- Variables → triples
- Clauses → consistency constraints
- Perfect matching corresponds to satisfying assignment

**Importance:** Used to prove NP-completeness of scheduling, packing problems

---

## 7. Coping with NP-Completeness

### 7.1 Strategies When Problem is NP-Complete

**1. Approximation Algorithms**
- Find solution within factor of optimal
- Example: 2-approximation for Vertex Cover

**2. Special Cases**
- Identify tractable special cases
- Example: 2-SAT is in P, but 3-SAT is NP-complete

**3. Parameterized Complexity**
- Exponential in parameter, polynomial in input size
- Example: Vertex Cover in $O(2^k \cdot n)$ (k = cover size)

**4. Heuristics**
- No guarantees, but work well in practice
- Example: Simulated annealing for TSP

**5. Exact Algorithms for Small Instances**
- Branch and bound
- Dynamic programming with exponential states

---

## 8. Reduction Examples

### 8.1 Proving NP-Completeness: Recipe

**To prove problem $X$ is NP-complete:**

**Step 1:** Show $X \in NP$ (give polynomial-time verification algorithm)

**Step 2:** Choose known NP-complete problem $Y$

**Step 3:** Show $Y \leq_P X$ (polynomial-time reduction)
- Given instance $y$ of $Y$, construct instance $x$ of $X$
- Prove: $y$ is YES-instance $\iff$ $x$ is YES-instance
- Show construction takes polynomial time

**Step 4:** Conclude $X$ is NP-complete

### 8.2 Example: Subset Sum

**Problem:** Given set $S = \{a_1, \ldots, a_n\}$ and target $t$, is there subset summing to $t$?

**NP-completeness proof:**
1. **In NP:** Given subset, verify sum in $O(n)$
2. **Reduction from 3-SAT** (complex, not shown)
3. **Conclusion:** Subset Sum is NP-complete

---

## Knowledge Checkpoints

### ✅ Checkpoint 1

**Q:** What's the difference between NP and NP-complete?

**A:** NP is class of problems with poly-time verifiable solutions. NP-complete problems are hardest problems in NP.

### ✅ Checkpoint 2

**Q:** If we prove $P = NP$, what happens to cryptography?

**A:** Most modern encryption would be broken (relies on hardness assumptions).

### ✅ Checkpoint 3

**Q:** Why are reductions "backwards" (we reduce FROM known NP-complete problem)?

**A:** To show new problem is hard, we show hard problem reduces to it.

### ✅ Checkpoint 4

**Q:** Is there a polynomial algorithm for TSP?

**A:** Unknown, but believed not to exist (unless $P = NP$).

---

## 9. NP-Complete Problems Map

```mermaid
graph TD
    SAT[SAT Cook-Levin] --> 3SAT[3-SAT]
    3SAT --> IS[Independent Set]
    3SAT --> CLIQUE[Clique]
    3SAT --> VC[Vertex Cover]
    3SAT --> 3DM[3D Matching]
    IS --> VC
    IS --> HC[Hamiltonian Cycle]
    HC --> TSP[TSP]
    3SAT --> SS[Subset Sum]
    3DM --> SCHEDULE[Job Scheduling]
```

---

## Key Takeaways

1. 🧩 **P vs NP** is the most important open question in CS
2. ⚡ **NP-complete** problems are hardest in NP
3. 🔗 **Reductions** transfer hardness between problems
4. 🎯 **TSP, 3D-Matching** are NP-complete
5. 📊 **Thousands** of NP-complete problems identified
6. 💡 **No poly-time algorithm known** for any NP-complete problem
7. 🛠️ **Approximation, heuristics** used in practice

---

## References

- **[B1] Kleinberg & Tardos, Ch. 8** - NP and Computational Intractability
- **[B3] CLRS, Ch. 34** - NP-Completeness
- Garey & Johnson: "Computers and Intractability"

---

**Next Topics:** Network Flow, Bipartite Matching, Advanced Algorithms
