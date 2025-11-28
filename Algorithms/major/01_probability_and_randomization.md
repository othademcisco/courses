# Lecture 1: Probability and Randomization - Contention Resolution

**Date:** 29/08/2025  
**Reference:** [B1, Ch. 13.1]

---

## 📚 Overview

This lecture introduces fundamental concepts of probability and randomization in algorithms, focusing on contention resolution problems. Randomized algorithms use random choices to achieve efficiency and simplicity.

---

## 🎯 Learning Objectives

- Understand basic probability concepts in algorithmic context
- Learn contention resolution through randomization
- Analyze expected behavior of randomized algorithms
- Apply probability theory to solve distributed problems

---

## 1. Basic Probability Concepts

### 1.1 Sample Space and Events

**Sample Space (Ω):** Set of all possible outcomes  
**Event (E):** Subset of sample space  
**Probability of Event:** $P(E) = \frac{|E|}{|\Omega|}$ (for uniform distribution)

### 1.2 Key Probability Rules

1. **Sum Rule:** $P(A \cup B) = P(A) + P(B) - P(A \cap B)$
2. **Product Rule (Independent Events):** $P(A \cap B) = P(A) \cdot P(B)$
3. **Conditional Probability:** $P(A|B) = \frac{P(A \cap B)}{P(B)}$

### 1.3 Random Variables

A **random variable** $X$ maps outcomes to real numbers.

**Expected Value:** 
$$E[X] = \sum_{i} x_i \cdot P(X = x_i)$$

**Linearity of Expectation:**
$$E[X + Y] = E[X] + E[Y]$$
(holds even if $X$ and $Y$ are dependent!)

---

## 2. Contention Resolution Problem

### 2.1 Problem Statement

**Scenario:** $n$ processes need to access a shared resource (e.g., communication channel)
- Only one process can successfully access at a time
- If multiple processes try simultaneously → collision (all fail)
- Goal: Design a protocol where processes succeed with high probability

### 2.2 Deterministic Approach Limitations

❌ Round-robin: Requires coordination  
❌ Fixed schedule: Inflexible with dynamic arrivals  
❌ Priority-based: Can lead to starvation

---

## 3. Randomized Contention Resolution

### 3.1 Simple Randomized Protocol

**Algorithm:**
```
For each time slot:
    Each process attempts access with probability p
    If exactly one process attempts → SUCCESS
    Otherwise → COLLISION, try again
```

### 3.2 Algorithm Steps

```mermaid
flowchart TD
    A[Start: n processes want access] --> B[Each process generates random bit]
    B --> C{Attempt with probability p?}
    C -->|Yes| D[Process attempts access]
    C -->|No| E[Process waits]
    D --> F{Exactly one attempt?}
    E --> F
    F -->|Yes| G[SUCCESS: Process accesses resource]
    F -->|No| H[COLLISION: All fail]
    G --> I[Done]
    H --> J[Next time slot]
    J --> B
```

### 3.3 Mathematical Analysis

**Question:** What probability $p$ maximizes success?

Let $S$ = event that exactly one process succeeds

For $n$ processes, each attempting with probability $p$:

$$P(S) = n \cdot p \cdot (1-p)^{n-1}$$

**Explanation:**
- Choose 1 process from $n$: $\binom{n}{1} = n$ ways
- That process attempts: probability $p$
- Other $(n-1)$ processes don't attempt: $(1-p)^{n-1}$

### 3.4 Finding Optimal $p$

To maximize $P(S)$, take derivative and set to zero:

$$\frac{d}{dp}[n \cdot p \cdot (1-p)^{n-1}] = 0$$

$$n(1-p)^{n-1} - n \cdot p \cdot (n-1)(1-p)^{n-2} = 0$$

Solving: $p^* = \frac{1}{n}$

**Maximum success probability:**
$$P(S) = n \cdot \frac{1}{n} \cdot (1-\frac{1}{n})^{n-1} = (1-\frac{1}{n})^{n-1}$$

As $n \to \infty$: $(1-\frac{1}{n})^{n-1} \to \frac{1}{e} \approx 0.368$

### 3.5 Key Insight

✅ With optimal choice $p = \frac{1}{n}$, constant probability of success (~37%) per round  
✅ Expected time to success: $O(1)$ rounds (constant!)  
✅ No coordination needed - fully distributed

---

## 4. Expected Time Analysis

### 4.1 Geometric Distribution

Success in each round is independent with probability $p = \frac{1}{e}$

Number of trials until first success follows **geometric distribution**:

$$E[\text{rounds until success}] = \frac{1}{p} = e \approx 2.718$$

### 4.2 Comparison Table

| Approach | Coordination | Expected Success Time | Scalability |
|----------|--------------|----------------------|-------------|
| Deterministic Round-Robin | Required | $O(n)$ | Poor |
| Fixed Priority | Required | $O(n)$ worst-case | Poor |
| **Randomized** | **None** | **$O(1)$** | **Excellent** |

---

## 5. Extended Example: Binary Exponential Backoff

### 5.1 Ethernet CSMA/CD Protocol

When collision detected:
1. Wait random time from $[0, 2^k - 1]$ slots (where $k$ = number of collisions)
2. Retry transmission
3. Increase $k$ after each collision (up to max)

### 5.2 Algorithm Flow

```mermaid
flowchart TD
    A[Attempt Transmission] --> B{Collision?}
    B -->|No| C[Success!]
    B -->|Yes| D[k = k + 1]
    D --> E[Wait random time in 0 to 2^k - 1]
    E --> A
    C --> F[Reset k = 0]
```

### 5.3 Why It Works

- Few processes: Small $k$, quick resolution
- Many processes: Larger $k$, spreads out attempts
- Adapts dynamically without global knowledge

---

## 6. Memory Map: Key Concepts

```
┌─────────────────────────────────────────────┐
│         RANDOMIZED ALGORITHMS               │
├─────────────────────────────────────────────┤
│                                             │
│  ┌──────────────────────────────────────┐  │
│  │   PROBABILITY FOUNDATIONS            │  │
│  │   - Sample Space                     │  │
│  │   - Random Variables                 │  │
│  │   - Expected Value                   │  │
│  │   - Linearity of Expectation         │  │
│  └──────────────────────────────────────┘  │
│               ↓                             │
│  ┌──────────────────────────────────────┐  │
│  │   CONTENTION RESOLUTION              │  │
│  │   - n processes compete              │  │
│  │   - Each attempts with prob p        │  │
│  │   - Optimal: p = 1/n                 │  │
│  │   - Success prob ≈ 1/e               │  │
│  └──────────────────────────────────────┘  │
│               ↓                             │
│  ┌──────────────────────────────────────┐  │
│  │   APPLICATIONS                       │  │
│  │   - Ethernet backoff                 │  │
│  │   - Wireless protocols               │  │
│  │   - Load balancing                   │  │
│  └──────────────────────────────────────┘  │
└─────────────────────────────────────────────┘
```

---

## 7. Knowledge Checkpoints

### ✅ Checkpoint 1: Basic Probability
**Q:** If you flip a fair coin 3 times, what's the probability of getting exactly 2 heads?

<details>
<summary>Answer</summary>

$P = \binom{3}{2} \cdot (\frac{1}{2})^2 \cdot (\frac{1}{2})^1 = 3 \cdot \frac{1}{8} = \frac{3}{8}$

</details>

### ✅ Checkpoint 2: Expected Value
**Q:** A random variable $X$ takes values 1, 2, 3 with probabilities $\frac{1}{2}, \frac{1}{3}, \frac{1}{6}$ respectively. What is $E[X]$?

<details>
<summary>Answer</summary>

$E[X] = 1 \cdot \frac{1}{2} + 2 \cdot \frac{1}{3} + 3 \cdot \frac{1}{6} = \frac{1}{2} + \frac{2}{3} + \frac{1}{2} = \frac{5}{3}$

</details>

### ✅ Checkpoint 3: Contention Resolution
**Q:** With 10 processes each attempting with probability 0.1, what's the probability exactly one succeeds?

<details>
<summary>Answer</summary>

$P = 10 \cdot 0.1 \cdot (0.9)^9 \approx 10 \cdot 0.1 \cdot 0.387 \approx 0.387 \approx \frac{1}{e}$

</details>

### ✅ Checkpoint 4: Expected Time
**Q:** If each round succeeds with probability $\frac{1}{3}$, what's the expected number of rounds until success?

<details>
<summary>Answer</summary>

$E[\text{rounds}] = \frac{1}{p} = \frac{1}{1/3} = 3$ rounds

</details>

---

## 8. Practice Problems

### Problem 1: Two-Process Contention
Two processes each attempt with probability $p = 0.5$. What's the probability of:
- (a) Both attempting?
- (b) Exactly one attempting?
- (c) Neither attempting?

### Problem 2: Optimal Strategy
For $n = 5$ processes, calculate:
- (a) Optimal attempt probability
- (b) Maximum success probability
- (c) Expected rounds until success

### Problem 3: Alternative Protocol
Consider a protocol where processes are divided into two groups:
- Group A: $n/2$ processes attempt with probability $p_A$
- Group B: $n/2$ processes attempt with probability $p_B$

Derive the optimal $p_A$ and $p_B$.

---

## 9. Implementation Pseudocode

```python
def randomized_contention_resolution(n_processes, max_rounds=100):
    """
    Simulate randomized contention resolution
    
    Args:
        n_processes: Number of processes competing
        max_rounds: Maximum rounds to attempt
    
    Returns:
        Round number when success occurs, or -1 if failed
    """
    p = 1.0 / n_processes  # Optimal probability
    
    for round in range(1, max_rounds + 1):
        attempts = []
        
        # Each process decides randomly
        for process_id in range(n_processes):
            if random.random() < p:
                attempts.append(process_id)
        
        # Check if exactly one process attempted
        if len(attempts) == 1:
            return round  # Success!
    
    return -1  # Failed after max_rounds

# Expected value: E[rounds] ≈ e ≈ 2.718
```

---

## 10. Time Complexity Analysis

| Operation | Time Complexity | Space Complexity |
|-----------|----------------|------------------|
| Single round check | $O(n)$ | $O(1)$ |
| Expected rounds to success | $O(1)$ | $O(1)$ |
| Total expected time | $O(n)$ | $O(1)$ |

**Note:** The $O(n)$ in total time comes from checking all $n$ processes each round, but the number of rounds is $O(1)$ in expectation.

---

## 11. Real-World Applications

### 11.1 Ethernet (IEEE 802.3)
- Uses randomized backoff for collision resolution
- Binary exponential backoff algorithm
- Industry standard since 1980s

### 11.2 Wireless Networks
- WiFi (IEEE 802.11) uses CSMA/CA
- Similar randomized backoff mechanism
- Critical for distributed coordination

### 11.3 Cloud Computing
- Load balancing with "power of two choices"
- Randomized request routing
- Distributed consensus protocols

---

## 12. Key Takeaways

1. 🎲 **Randomization eliminates coordination overhead**
2. 📊 **Optimal attempt probability: $p = \frac{1}{n}$**
3. ⚡ **Constant expected time to success**
4. 🔧 **Practical applications in network protocols**
5. 📈 **Linearity of expectation is powerful tool**

---

## 13. References for Further Exploration

### Primary References
- **[B1] Kleinberg & Tardos, Chapter 13.1** - Contention Resolution
- **[B1] Kleinberg & Tardos, Chapter 13** - Complete randomization coverage

### Additional Resources
- Mitzenmacher & Upfal: "Probability and Computing"
- Motwani & Raghavan: "Randomized Algorithms"
- Original Ethernet paper: Metcalfe & Boggs (1976)

### Online Resources
- MIT OCW 6.046J: Randomized Algorithms
- Stanford CS161: Design and Analysis of Algorithms

---

## 14. Connection to Future Topics

This lecture provides foundation for:
- **Lecture 2:** Randomized QuickSort
- **Lecture 16:** Randomized Min-Cut algorithm
- **Lecture 18:** Hashing with randomization

Understanding probability and expected value is crucial for analyzing randomized algorithms throughout the course.

---

**Next Lecture:** Median Finding and QuickSort Analysis
