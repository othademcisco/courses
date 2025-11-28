# Chapter 1: Probability and Randomization

## 🎯 Learning Objectives
- Understand contention resolution in distributed systems
- Master expectation of random variables and linearity
- Analyze randomized algorithms using probability theory
- Apply probabilistic techniques to algorithm design

---

## 1.1 Contention Resolution

### 📚 Concept
**Contention Resolution** occurs when multiple processes compete for shared resources. Randomization helps avoid systematic conflicts and ensures fair resource allocation.

### 🌐 Real-World Example: Ethernet CSMA/CD Protocol

```mermaid
graph TD
    A[Computer A wants to transmit] --> B{Channel busy?}
    B -->|Yes| C[Wait random time]
    B -->|No| D[Transmit data]
    C --> E{Collision detected?}
    D --> E
    E -->|Yes| F[Exponential backoff: wait 2^k * slot_time]
    E -->|No| G[Successful transmission]
    F --> B
```

**Algorithm:**
1. Listen to the channel
2. If busy, wait
3. If free, transmit
4. If collision occurs, wait for a **random** time before retrying

### 🔢 Mathematical Analysis

**Problem:** n computers want to transmit simultaneously

**Without Randomization:** All retry at the same time → continuous collisions

**With Randomization:** Each chooses random slot from {1, 2, ..., n²}

**Probability of successful transmission:**
```
P(success) = P(only one computer chooses a particular slot)
           = n × P(one computer chooses slot i) × P(other n-1 don't choose slot i)
           = n × (1/n²) × (1 - 1/n²)^(n-1)
           ≈ n × (1/n²) × (1/e) as n → ∞
           = 1/(e×n)
```

### 💻 C Implementation: Contention Resolution Simulation

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COMPUTERS 10
#define SLOTS 100

int contention_resolution(int n_computers, int n_slots) {
    int slots[SLOTS] = {0};  // 0 = empty, 1 = one computer, 2+ = collision
    int successful_transmissions = 0;
    
    // Each computer randomly selects a slot
    for (int i = 0; i < n_computers; i++) {
        int chosen_slot = rand() % n_slots;
        slots[chosen_slot]++;
    }
    
    // Count successful transmissions (slots with exactly one computer)
    for (int i = 0; i < n_slots; i++) {
        if (slots[i] == 1) {
            successful_transmissions++;
        }
    }
    
    return successful_transmissions;
}

int main() {
    srand(time(NULL));
    
    printf("Contention Resolution Simulation\n");
    printf("Computers\tSlots\tSuccessful\tSuccess Rate\n");
    
    for (int n = 2; n <= 10; n++) {
        int total_success = 0;
        int trials = 1000;
        
        for (int trial = 0; trial < trials; trial++) {
            total_success += contention_resolution(n, n * n);
        }
        
        double success_rate = (double)total_success / (trials * n);
        printf("%d\t\t%d\t%d\t\t%.3f\n", n, n*n, total_success/trials, success_rate);
    }
    
    return 0;
}
```

---

## 1.2 Expectation of Random Variables

### 📊 Definition
For a discrete random variable X:
```
E[X] = Σ x · P(X = x)
     x
```

### 🔑 **Most Important Property: Linearity of Expectation**

```
E[X + Y] = E[X] + E[Y]
```
**This holds even if X and Y are dependent!**

### 📝 Example 1: Rolling Two Dice

```c
// C program to calculate expected value of dice sum
#include <stdio.h>

double expected_single_die() {
    double sum = 0;
    for (int i = 1; i <= 6; i++) {
        sum += i * (1.0/6.0);  // Each outcome has probability 1/6
    }
    return sum;
}

int main() {
    double single_die_expected = expected_single_die();
    double two_dice_expected = 2 * single_die_expected;  // Linearity!
    
    printf("Expected value of single die: %.2f\n", single_die_expected);
    printf("Expected value of two dice sum: %.2f\n", two_dice_expected);
    
    // Verify by enumeration
    double sum = 0;
    for (int i = 1; i <= 6; i++) {
        for (int j = 1; j <= 6; j++) {
            sum += (i + j) * (1.0/36.0);
        }
    }
    printf("Verified by enumeration: %.2f\n", sum);
    
    return 0;
}
```

### 📈 **Derivation of Expected Value Properties**

**Linearity Proof:**
```
E[X + Y] = Σ Σ (x + y) · P(X = x, Y = y)
         = Σ Σ x · P(X = x, Y = y) + Σ Σ y · P(X = x, Y = y)
         = Σ x · Σ P(X = x, Y = y) + Σ y · Σ P(X = x, Y = y)
         = Σ x · P(X = x) + Σ y · P(Y = y)
         = E[X] + E[Y]
```

---

## 1.3 Indicator Random Variables

### 🎲 Definition
An **indicator random variable** I{A} for event A is:
```
I{A} = 1 if event A occurs
     = 0 if event A does not occur
```

### 🔢 Key Property
```
E[I{A}] = 1 · P(A) + 0 · P(A̅) = P(A)
```

### 📝 Example 2: Birthday Paradox Analysis

**Problem:** What's the expected number of pairs sharing birthdays in a group of n people?

```c
#include <stdio.h>
#include <math.h>

double birthday_pairs_expected(int n) {
    // Number of pairs = C(n,2) = n(n-1)/2
    int pairs = n * (n - 1) / 2;
    
    // Probability that a pair shares birthday = 1/365
    double prob_share = 1.0 / 365.0;
    
    // Expected number = pairs × probability (linearity of expectation)
    return pairs * prob_share;
}

int main() {
    printf("Expected number of birthday pairs:\n");
    printf("People\tExpected Pairs\n");
    
    for (int n = 10; n <= 50; n += 10) {
        printf("%d\t%.3f\n", n, birthday_pairs_expected(n));
    }
    
    return 0;
}
```

---

## 1.4 Probabilistic Analysis of Algorithms

### 🎯 Example 3: Randomized Hiring Problem

**Problem:** Hire the best candidate from n applicants interviewed in random order.

**Algorithm:**
```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int quality;  // Higher is better
} Candidate;

int randomized_hiring(Candidate candidates[], int n) {
    int best_quality = -1;
    int hired_count = 0;
    
    for (int i = 0; i < n; i++) {
        if (candidates[i].quality > best_quality) {
            best_quality = candidates[i].quality;
            hired_count++;
            printf("Hired candidate %d with quality %d\n", 
                   candidates[i].id, candidates[i].quality);
        }
    }
    
    return hired_count;
}

// Shuffle array randomly
void shuffle(Candidate arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Candidate temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}
```

### 📊 **Expected Hiring Cost Analysis**

Let X_i = indicator that candidate i gets hired

```
E[total hired] = E[Σ X_i] = Σ E[X_i] = Σ P(candidate i gets hired)
```

**Key insight:** Candidate i gets hired iff they're the best among first i candidates.

```
P(candidate i gets hired) = 1/i
```

**Therefore:**
```
E[total hired] = Σ(i=1 to n) 1/i = H_n = ln(n) + γ ≈ ln(n)
```

Where H_n is the n-th harmonic number.

---

## 1.5 Las Vegas vs Monte Carlo Algorithms

### 🎰 **Las Vegas Algorithms**
- Always produce correct result
- Running time is random
- Example: Randomized QuickSort

### 🎲 **Monte Carlo Algorithms**
- Running time is deterministic
- Result may be incorrect with small probability
- Example: Primality testing

### 💻 Example: Monte Carlo Pi Estimation

```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

double monte_carlo_pi(int trials) {
    int inside_circle = 0;
    
    for (int i = 0; i < trials; i++) {
        double x = (double)rand() / RAND_MAX;  // Random [0,1]
        double y = (double)rand() / RAND_MAX;  // Random [0,1]
        
        if (x*x + y*y <= 1.0) {  // Inside unit circle
            inside_circle++;
        }
    }
    
    // π/4 = (area of quarter circle) / (area of unit square)
    return 4.0 * inside_circle / trials;
}

int main() {
    srand(time(NULL));
    
    printf("Monte Carlo π Estimation\n");
    printf("Trials\t\tEstimated π\tError\n");
    
    for (int trials = 1000; trials <= 1000000; trials *= 10) {
        double pi_estimate = monte_carlo_pi(trials);
        double error = fabs(pi_estimate - M_PI);
        printf("%d\t\t%.6f\t%.6f\n", trials, pi_estimate, error);
    }
    
    return 0;
}
```

---

## 1.6 Advanced Topics

### 🔬 **Concentration Inequalities**

**Markov's Inequality:** For non-negative random variable X:
```
P(X ≥ a) ≤ E[X]/a
```

**Chebyshev's Inequality:** For any random variable X:
```
P(|X - E[X]| ≥ kσ) ≤ 1/k²
```
where σ = √Var(X)

**Chernoff Bounds:** For sum of independent random variables, provides exponentially decreasing tail bounds.

---

## 📋 Summary and Key Takeaways

### 🎯 **Essential Concepts**
1. **Contention Resolution:** Randomization prevents systematic conflicts
2. **Linearity of Expectation:** E[X + Y] = E[X] + E[Y] (always!)
3. **Indicator Variables:** Simplify complex probability calculations
4. **Probabilistic Analysis:** Expected case analysis of randomized algorithms

### 📊 **Time Complexities**
- **Contention Resolution:** O(1) expected time per transmission attempt
- **Randomized Algorithms:** Often improve expected performance
- **Monte Carlo Methods:** Trade accuracy for speed

### 🔧 **Problem-Solving Techniques**
1. **Identify random variables** in the problem
2. **Use indicator variables** for counting problems  
3. **Apply linearity of expectation** to simplify calculations
4. **Consider worst-case vs expected-case** analysis

---

## 🧪 Practice Problems

### Problem 1: Coupon Collector
How many random coupons must you collect to get all n different types?

**Solution:** Let X_i = number of coupons needed to get the i-th new type.
```
E[X_i] = n/(n-i+1)
E[total] = Σ E[X_i] = n·H_n ≈ n ln(n)
```

### Problem 2: Balls and Bins
Throw n balls into n bins randomly. What's the expected number of empty bins?

**Solution:** Let X_i = indicator that bin i is empty.
```
P(bin i empty) = (1 - 1/n)^n ≈ 1/e
E[empty bins] = n/e
```

---

## 📚 References for Further Study

1. **Cormen, Leiserson, Rivest, Stein** - "Introduction to Algorithms" (Chapter 5)
2. **Motwani, Raghavan** - "Randomized Algorithms" 
3. **Mitzenmacher, Upfal** - "Probability and Computing"
4. **Kleinberg, Tardos** - "Algorithm Design" (Chapter 13)

---

**Next Chapter:** [Sorting and Selection Algorithms →](02_sorting_and_selection.md)

---
*This chapter covers fundamental probability concepts essential for analyzing randomized algorithms. Master these concepts before proceeding to randomized sorting algorithms.*