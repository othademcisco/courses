# Interval Scheduling and Interval Coloring - Comprehensive Guide

## Table of Contents
1. [Introduction and Motivation](#introduction-and-motivation)
2. [Interval Scheduling Problem](#interval-scheduling-problem)
3. [Interval Coloring Problem](#interval-coloring-problem)
4. [Related Problems and Variants](#related-problems-and-variants)
5. [Applications](#applications)
6. [Practice Problems](#practice-problems)

---

## Introduction and Motivation

### What are Interval Problems?

**Interval problems** deal with tasks, events, or objects that have a start time and an end time. These problems are fundamental in:
- **Scheduling**: Allocating resources to tasks
- **Resource Management**: Minimizing resource usage
- **Time Management**: Maximizing productivity
- **Graph Theory**: Interval graphs and their properties

### Key Definitions

**Interval**: A pair [s, f] where:
- s = start time (or left endpoint)
- f = finish time (or right endpoint)
- Usually s < f

**Overlapping Intervals**: Two intervals [s₁, f₁] and [s₂, f₂] overlap if they share at least one point:
```
[s₁, f₁] overlaps [s₂, f₂] ⟺ max(s₁, s₂) < min(f₁, f₂)
```

**Visual Examples**:
```
Overlapping:
  [----]
    [----]
  
Non-overlapping:
  [----]
          [----]

Contained:
  [----------]
    [----]

Same start:
  [----]
  [--------]
```

### Two Fundamental Problems

1. **Interval Scheduling**: Select maximum number of non-overlapping intervals
2. **Interval Coloring**: Color all intervals using minimum number of colors so no two overlapping intervals have the same color

---

## Interval Scheduling Problem

### Problem Statement

**Input**: A set of n intervals {[s₁, f₁], [s₂, f₂], ..., [sₙ, fₙ]}

**Output**: Maximum-size subset of mutually non-overlapping intervals

**Objective**: Maximize the number of selected intervals

**Constraint**: No two selected intervals can overlap

### Real-World Example

**Conference Room Scheduling**:
- You have ONE conference room
- Multiple meeting requests with start and end times
- Goal: Schedule maximum number of meetings

```
Meeting Requests:
M1: 9:00 - 10:00
M2: 9:30 - 11:00
M3: 10:00 - 11:30
M4: 11:00 - 12:00
M5: 11:30 - 13:00

Maximum meetings possible: 3 (M1, M4, M5)
```

### Greedy Algorithm: Earliest Finish Time

**Key Insight**: Always select the interval that finishes earliest among remaining compatible intervals.

**Why This Works**: Selecting an interval that finishes early leaves maximum room for future selections.

#### Algorithm

```
INTERVAL-SCHEDULING(I)
    Input: Set I of n intervals [sᵢ, fᵢ]
    Output: Maximum subset S of non-overlapping intervals

1. Sort intervals by finish time: f₁ ≤ f₂ ≤ ... ≤ fₙ
2. S = ∅
3. last_finish = -∞
4. For i = 1 to n:
       If sᵢ ≥ last_finish:
           S = S ∪ {interval i}
           last_finish = fᵢ
5. Return S
```

#### Python Implementation

```python
def interval_scheduling(intervals):
    """
    Find maximum set of non-overlapping intervals.
    
    Args:
        intervals: List of tuples (start, finish, id)
    
    Returns:
        List of selected interval IDs
    """
    # Sort by finish time
    sorted_intervals = sorted(intervals, key=lambda x: x[1])
    
    selected = []
    last_finish = float('-inf')
    
    for start, finish, interval_id in sorted_intervals:
        # Check if current interval is compatible with last selected
        if start >= last_finish:
            selected.append(interval_id)
            last_finish = finish
    
    return selected


# Alternative implementation with interval objects
class Interval:
    def __init__(self, start, finish, name=""):
        self.start = start
        self.finish = finish
        self.name = name
    
    def __repr__(self):
        return f"{self.name}[{self.start}, {self.finish}]"
    
    def overlaps(self, other):
        """Check if this interval overlaps with another"""
        return max(self.start, other.start) < min(self.finish, other.finish)


def interval_scheduling_objects(intervals):
    """
    Interval scheduling using Interval objects.
    
    Args:
        intervals: List of Interval objects
    
    Returns:
        List of selected Interval objects
    """
    # Sort by finish time
    sorted_intervals = sorted(intervals, key=lambda x: x.finish)
    
    selected = []
    
    for interval in sorted_intervals:
        # Check compatibility with all selected intervals
        compatible = True
        if selected:
            # Only need to check with last selected (already sorted)
            if interval.start < selected[-1].finish:
                compatible = False
        
        if compatible:
            selected.append(interval)
    
    return selected
```

### Detailed Example with Step-by-Step Trace

**Input Intervals**:
```
I1: [1, 4]   (start=1, finish=4)
I2: [3, 5]   (start=3, finish=5)
I3: [0, 6]   (start=0, finish=6)
I4: [5, 7]   (start=5, finish=7)
I5: [3, 9]   (start=3, finish=9)
I6: [5, 9]   (start=5, finish=9)
I7: [6, 10]  (start=6, finish=10)
I8: [8, 11]  (start=8, finish=11)
I9: [8, 12]  (start=8, finish=12)
I10: [2, 14] (start=2, finish=14)
I11: [12, 16] (start=12, finish=16)
```

**Visual Representation**:
```
Time:  0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
I3:    [=================]
I1:       [======]
I10:         [====================================]
I2:             [=====]
I5:             [=============]
I4:                   [=====]
I6:                   [========]
I7:                      [=========]
I8:                            [======]
I9:                            [==========]
I11:                                        [========]
```

---

**STEP 1: Sort by Finish Time**

```
After sorting:
I1:  [1, 4]   finish=4
I2:  [3, 5]   finish=5
I3:  [0, 6]   finish=6
I4:  [5, 7]   finish=7
I5:  [3, 9]   finish=9
I6:  [5, 9]   finish=9
I7:  [6, 10]  finish=10
I8:  [8, 11]  finish=11
I9:  [8, 12]  finish=12
I10: [2, 14]  finish=14
I11: [12, 16] finish=16
```

---

**STEP 2: Process Each Interval**

**Initialize**:
- Selected = []
- last_finish = -∞

---

**Iteration 1: Consider I1 [1, 4]**
```
Check: start(I1) = 1 >= last_finish = -∞? YES ✓
Action: SELECT I1
Update: last_finish = 4

Selected: [I1]
Timeline: [--I1--]
           0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
```

---

**Iteration 2: Consider I2 [3, 5]**
```
Check: start(I2) = 3 >= last_finish = 4? NO ✗
Reason: I2 starts at 3, but I1 finishes at 4 (overlap!)
Action: SKIP I2

Selected: [I1]
```

---

**Iteration 3: Consider I3 [0, 6]**
```
Check: start(I3) = 0 >= last_finish = 4? NO ✗
Reason: I3 starts at 0, but we need start >= 4
Action: SKIP I3

Selected: [I1]
```

---

**Iteration 4: Consider I4 [5, 7]**
```
Check: start(I4) = 5 >= last_finish = 4? YES ✓
Action: SELECT I4
Update: last_finish = 7

Selected: [I1, I4]
Timeline: [--I1--]   [--I4--]
           0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
```

---

**Iteration 5: Consider I5 [3, 9]**
```
Check: start(I5) = 3 >= last_finish = 7? NO ✗
Action: SKIP I5

Selected: [I1, I4]
```

---

**Iteration 6: Consider I6 [5, 9]**
```
Check: start(I6) = 5 >= last_finish = 7? NO ✗
Action: SKIP I6

Selected: [I1, I4]
```

---

**Iteration 7: Consider I7 [6, 10]**
```
Check: start(I7) = 6 >= last_finish = 7? NO ✗
Action: SKIP I7

Selected: [I1, I4]
```

---

**Iteration 8: Consider I8 [8, 11]**
```
Check: start(I8) = 8 >= last_finish = 7? YES ✓
Action: SELECT I8
Update: last_finish = 11

Selected: [I1, I4, I8]
Timeline: [--I1--]   [--I4--]   [--I8--]
           0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
```

---

**Iteration 9: Consider I9 [8, 12]**
```
Check: start(I9) = 8 >= last_finish = 11? NO ✗
Action: SKIP I9

Selected: [I1, I4, I8]
```

---

**Iteration 10: Consider I10 [2, 14]**
```
Check: start(I10) = 2 >= last_finish = 11? NO ✗
Action: SKIP I10

Selected: [I1, I4, I8]
```

---

**Iteration 11: Consider I11 [12, 16]**
```
Check: start(I11) = 12 >= last_finish = 11? YES ✓
Action: SELECT I11
Update: last_finish = 16

Selected: [I1, I4, I8, I11]
Timeline: [--I1--]   [--I4--]   [--I8--]       [--I11--]
           0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
```

---

**FINAL RESULT**:

**Selected Intervals**: I1, I4, I8, I11 (Total: 4 intervals)

**Visual Verification**:
```
Time:  0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
       ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓  ✓
I1:       [======]✓
I4:                   [=====]✓
I8:                            [======]✓
I11:                                        [========]✓

All selected intervals are non-overlapping! ✓
```

### Correctness Proof

**Theorem**: The greedy algorithm that selects intervals by earliest finish time produces an optimal solution.

**Proof by Exchange Argument**:

Let:
- A = {a₁, a₂, ..., aₖ} be the greedy solution (sorted by finish time)
- O = {o₁, o₂, ..., oₘ} be an optimal solution (sorted by finish time)

We prove A = O (or |A| = |O|).

**Lemma**: For all i, finish(aᵢ) ≤ finish(oᵢ)

**Proof of Lemma** (by induction):
- **Base case** (i=1): 
  - a₁ is chosen by greedy → has earliest finish time
  - Therefore finish(a₁) ≤ finish(o₁) ✓

- **Inductive step**: Assume finish(aᵢ) ≤ finish(oᵢ)
  - Greedy selects aᵢ₊₁ = earliest compatible interval after aᵢ
  - Since finish(aᵢ) ≤ finish(oᵢ), aᵢ₊₁ is also compatible with oᵢ
  - Since aᵢ₊₁ has earliest finish among compatible intervals
  - Therefore finish(aᵢ₊₁) ≤ finish(oᵢ₊₁) ✓

**Completing the proof**:
- If |A| < |O|, then after processing all intervals in A, the greedy algorithm could still select more intervals
- This contradicts the termination of the algorithm
- Therefore |A| = |O|, proving optimality ∎

### Mermaid Diagram: Algorithm Flow

```mermaid
flowchart TD
    A[Start: Set of n intervals] --> B[Sort intervals by finish time]
    B --> C[Initialize: selected = empty]
    C --> D{More intervals?}
    D -->|Yes| E[Get next interval i]
    E --> F{Compatible?}
    F -->|Yes| G[Add i to selected]
    G --> H[Update last_finish]
    H --> D
    F -->|No| I[Skip interval i]
    I --> D
    D -->|No| J[Return selected intervals]
    
    style A fill:#e1f5ff
    style B fill:#fff4e1
    style G fill:#d4edda
    style I fill:#f8d7da
    style J fill:#d1ecf1
```

### Time Complexity Analysis

**Sorting Phase**: O(n log n)
- Sort n intervals by finish time

**Selection Phase**: O(n)
- Single pass through sorted intervals
- Constant time per interval

**Total Time Complexity**: **O(n log n)**

**Space Complexity**: O(n)
- Store selected intervals

**Optimality**: Cannot do better than O(n log n) due to sorting lower bound.

### Alternative Greedy Strategies (and Why They Fail)

#### Strategy 1: Earliest Start Time ✗

**Idea**: Select interval with earliest start time.

**Counterexample**:
```
I1: [0, 10]
I2: [1, 2]
I3: [3, 4]
I4: [5, 6]

Greedy by earliest start: Selects I1 only (1 interval)
Optimal: I2, I3, I4 (3 intervals)
```

#### Strategy 2: Shortest Duration ✗

**Idea**: Select shortest interval.

**Counterexample**:
```
I1: [0, 1]
I2: [0, 10]
I3: [1, 11]

Greedy by shortest: I1, I3 (2 intervals)
Optimal: I2 (1 interval, but this is worse!)

Better counterexample:
I1: [0, 2]
I2: [1, 2]  (shortest)
I3: [2, 4]

Greedy by shortest: I2 only (1 interval)
Optimal: I1, I3 (2 intervals)
```

#### Strategy 3: Fewest Conflicts ✗

**Idea**: Select interval that overlaps with fewest other intervals.

**Counterexample**:
```
I1: [1, 2]   conflicts with: I2
I2: [0, 10]  conflicts with: I1, I3
I3: [9, 10]  conflicts with: I2

Greedy by fewest conflicts: I1 or I3 first, then can't add others
Result: 1 interval

Optimal: I1 and I3 (2 intervals)
```

**Conclusion**: Only **earliest finish time** guarantees optimal solution!

---

## Interval Coloring Problem

### Problem Statement

**Input**: A set of n intervals {[s₁, f₁], [s₂, f₂], ..., [sₙ, fₙ]}

**Output**: Assignment of colors to intervals such that:
- No two overlapping intervals have the same color
- Minimum number of colors is used

**Objective**: Minimize the number of colors (resources)

**Also Known As**:
- Interval Partitioning
- Resource Allocation
- Classroom Scheduling

### Real-World Example

**Classroom Scheduling**:
- Multiple classes with time slots
- Need to assign classrooms
- Goal: Minimize number of classrooms needed

```
Classes:
C1: 9:00 - 10:00
C2: 9:30 - 10:30
C3: 10:00 - 11:00
C4: 10:30 - 11:30

Minimum classrooms needed: 2
Room A: C1, C3
Room B: C2, C4
```

### Key Observation: Depth

**Depth**: Maximum number of intervals that overlap at any point in time.

**Theorem**: The minimum number of colors needed equals the depth of the interval set.

**Proof**:
- **Lower bound**: Need at least depth colors (all overlapping intervals need different colors)
- **Upper bound**: Algorithm provides depth colors (proved below)
- Therefore, minimum colors = depth ∎

### Greedy Algorithm: Earliest Start Time

**Key Insight**: Process intervals by start time and assign the lowest available color.

#### Algorithm

```
INTERVAL-COLORING(I)
    Input: Set I of n intervals [sᵢ, fᵢ]
    Output: Color assignment for each interval

1. Sort intervals by start time: s₁ ≤ s₂ ≤ ... ≤ sₙ
2. For each interval i:
       color[i] = smallest color not used by any interval overlapping with i
3. Return color assignments
```

#### Python Implementation

```python
def interval_coloring(intervals):
    """
    Color intervals with minimum number of colors.
    
    Args:
        intervals: List of tuples (start, finish, id)
    
    Returns:
        Dictionary mapping interval_id to color
    """
    # Sort by start time
    sorted_intervals = sorted(intervals, key=lambda x: x[0])
    
    colors = {}  # interval_id -> color
    finish_times = {}  # color -> finish time of last interval with that color
    
    for start, finish, interval_id in sorted_intervals:
        # Find available color
        available_color = None
        
        for color in range(len(finish_times) + 1):
            # Check if this color is available (not used by overlapping interval)
            if color not in finish_times or finish_times[color] <= start:
                available_color = color
                break
        
        # Assign color
        colors[interval_id] = available_color
        finish_times[available_color] = finish
    
    return colors, len(finish_times)


def interval_coloring_optimized(intervals):
    """
    Optimized version using priority queue.
    
    Args:
        intervals: List of tuples (start, finish, id)
    
    Returns:
        Dictionary mapping interval_id to color, and number of colors
    """
    import heapq
    
    # Sort by start time
    sorted_intervals = sorted(intervals, key=lambda x: x[0])
    
    colors = {}
    # Min-heap of (finish_time, color) for available colors
    available_colors = []
    next_color = 0
    
    for start, finish, interval_id in sorted_intervals:
        # Free up colors from intervals that have finished
        while available_colors and available_colors[0][0] <= start:
            _, color = heapq.heappop(available_colors)
        
        # Assign color
        if available_colors:
            # Reuse an available color
            _, color = heapq.heappop(available_colors)
            colors[interval_id] = color
            heapq.heappush(available_colors, (finish, color))
        else:
            # Need a new color
            colors[interval_id] = next_color
            heapq.heappush(available_colors, (finish, next_color))
            next_color += 1
    
    return colors, next_color
```

### Detailed Example with Step-by-Step Trace

**Input Intervals** (same as scheduling example):
```
I1: [1, 4]
I2: [3, 5]
I3: [0, 6]
I4: [5, 7]
I5: [3, 9]
I6: [5, 9]
I7: [6, 10]
I8: [8, 11]
I9: [8, 12]
I10: [2, 14]
I11: [12, 16]
```

---

**STEP 1: Sort by Start Time**

```
After sorting:
I3:  [0, 6]   start=0
I1:  [1, 4]   start=1
I10: [2, 14]  start=2
I2:  [3, 5]   start=3
I5:  [3, 9]   start=3
I4:  [5, 7]   start=5
I6:  [5, 9]   start=5
I7:  [6, 10]  start=6
I8:  [8, 11]  start=8
I9:  [8, 12]  start=8
I11: [12, 16] start=12
```

---

**STEP 2: Process Each Interval**

**Initialize**:
- colors = {}
- finish_times = {} (maps color → last finish time for that color)

---

**Iteration 1: Process I3 [0, 6]**
```
Available colors: {0}
Check color 0: Not used yet → AVAILABLE ✓

Action: Assign color 0 to I3
Update: finish_times[0] = 6

Result:
  colors[I3] = 0
  finish_times = {0: 6}

Timeline:
Color 0: [=====I3=====]
          0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
```

---

**Iteration 2: Process I1 [1, 4]**
```
start(I1) = 1
Check color 0: finish_times[0] = 6 > 1 → NOT AVAILABLE ✗
Check color 1: Not used yet → AVAILABLE ✓

Action: Assign color 1 to I1
Update: finish_times[1] = 4

Result:
  colors[I1] = 1
  finish_times = {0: 6, 1: 4}

Timeline:
Color 0: [=====I3=====]
Color 1:    [==I1==]
          0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
```

---

**Iteration 3: Process I10 [2, 14]**
```
start(I10) = 2
Check color 0: finish_times[0] = 6 > 2 → NOT AVAILABLE ✗
Check color 1: finish_times[1] = 4 > 2 → NOT AVAILABLE ✗
Check color 2: Not used yet → AVAILABLE ✓

Action: Assign color 2 to I10
Update: finish_times[2] = 14

Result:
  colors[I10] = 2
  finish_times = {0: 6, 1: 4, 2: 14}

Timeline:
Color 0: [=====I3=====]
Color 1:    [==I1==]
Color 2:       [===============I10===============]
          0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
```

---

**Iteration 4: Process I2 [3, 5]**
```
start(I2) = 3
Check color 0: finish_times[0] = 6 > 3 → NOT AVAILABLE ✗
Check color 1: finish_times[1] = 4 > 3 → NOT AVAILABLE ✗
Check color 2: finish_times[2] = 14 > 3 → NOT AVAILABLE ✗
Check color 3: Not used yet → AVAILABLE ✓

Action: Assign color 3 to I2
Update: finish_times[3] = 5

Result:
  colors[I2] = 3
  finish_times = {0: 6, 1: 4, 2: 14, 3: 5}

Timeline:
Color 0: [=====I3=====]
Color 1:    [==I1==]
Color 2:       [===============I10===============]
Color 3:          [=I2=]
          0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
```

---

**Iteration 5: Process I5 [3, 9]**
```
start(I5) = 3
Check color 0: finish_times[0] = 6 > 3 → NOT AVAILABLE ✗
Check color 1: finish_times[1] = 4 > 3 → NOT AVAILABLE ✗
Check color 2: finish_times[2] = 14 > 3 → NOT AVAILABLE ✗
Check color 3: finish_times[3] = 5 > 3 → NOT AVAILABLE ✗
Check color 4: Not used yet → AVAILABLE ✓

Action: Assign color 4 to I5
Update: finish_times[4] = 9

Result:
  colors[I5] = 4
  finish_times = {0: 6, 1: 4, 2: 14, 3: 5, 4: 9}

Current depth = 5 colors in use
```

---

**Iteration 6: Process I4 [5, 7]**
```
start(I4) = 5
Check color 0: finish_times[0] = 6 > 5 → NOT AVAILABLE ✗
Check color 1: finish_times[1] = 4 ≤ 5 → AVAILABLE ✓

Action: Assign color 1 to I4 (REUSE color 1!)
Update: finish_times[1] = 7

Result:
  colors[I4] = 1
  finish_times = {0: 6, 1: 7, 2: 14, 3: 5, 4: 9}

Timeline:
Color 1:    [==I1==]   [=I4=]
          0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
```

---

**Iteration 7: Process I6 [5, 9]**
```
start(I6) = 5
Check color 0: finish_times[0] = 6 > 5 → NOT AVAILABLE ✗
Check color 1: finish_times[1] = 7 > 5 → NOT AVAILABLE ✗
Check color 2: finish_times[2] = 14 > 5 → NOT AVAILABLE ✗
Check color 3: finish_times[3] = 5 ≤ 5 → AVAILABLE ✓

Action: Assign color 3 to I6 (REUSE color 3!)
Update: finish_times[3] = 9

Result:
  colors[I6] = 3
  finish_times = {0: 6, 1: 7, 2: 14, 3: 9, 4: 9}
```

---

**Iteration 8: Process I7 [6, 10]**
```
start(I7) = 6
Check color 0: finish_times[0] = 6 ≤ 6 → AVAILABLE ✓

Action: Assign color 0 to I7 (REUSE color 0!)
Update: finish_times[0] = 10

Result:
  colors[I7] = 0
  finish_times = {0: 10, 1: 7, 2: 14, 3: 9, 4: 9}
```

---

**Iteration 9: Process I8 [8, 11]**
```
start(I8) = 8
Check color 0: finish_times[0] = 10 > 8 → NOT AVAILABLE ✗
Check color 1: finish_times[1] = 7 ≤ 8 → AVAILABLE ✓

Action: Assign color 1 to I8 (REUSE color 1!)
Update: finish_times[1] = 11

Result:
  colors[I8] = 1
  finish_times = {0: 10, 1: 11, 2: 14, 3: 9, 4: 9}
```

---

**Iteration 10: Process I9 [8, 12]**
```
start(I9) = 8
Check color 0: finish_times[0] = 10 > 8 → NOT AVAILABLE ✗
Check color 1: finish_times[1] = 11 > 8 → NOT AVAILABLE ✗
Check color 2: finish_times[2] = 14 > 8 → NOT AVAILABLE ✗
Check color 3: finish_times[3] = 9 > 8 → NOT AVAILABLE ✗
Check color 4: finish_times[4] = 9 > 8 → NOT AVAILABLE ✗
Check color 5: Not used yet → AVAILABLE ✓

Action: Assign color 5 to I9
Update: finish_times[5] = 12

Result:
  colors[I9] = 5
  finish_times = {0: 10, 1: 11, 2: 14, 3: 9, 4: 9, 5: 12}

Note: Peak depth reached! 6 overlapping intervals at time t=8
```

---

**Iteration 11: Process I11 [12, 16]**
```
start(I11) = 12
Check color 0: finish_times[0] = 10 ≤ 12 → AVAILABLE ✓

Action: Assign color 0 to I11 (REUSE color 0!)
Update: finish_times[0] = 16

Result:
  colors[I11] = 0
  finish_times = {0: 16, 1: 11, 2: 14, 3: 9, 4: 9, 5: 12}
```

---

**FINAL RESULT**:

**Color Assignments**:
```
Color 0: I3,  I7,  I11
Color 1: I1,  I4,  I8
Color 2: I10
Color 3: I2,  I6
Color 4: I5
Color 5: I9

Total colors used: 6
```

**Visual Verification**:
```
Time:  0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16

Color 0: [===I3====]      [==I7===]                [===I11====]
Color 1:    [=I1=]            [I4]         [==I8===]
Color 2:       [================I10===================]
Color 3:          [I2]            [==I6===]
Color 4:          [=========I5=========]
Color 5:                            [===I9====]

Depth at t=8: 6 intervals overlap (I2, I5, I6, I7, I8, I9)
Maximum depth = 6 = Number of colors used ✓
```

### Correctness Proof

**Theorem**: The greedy algorithm produces an optimal coloring (uses minimum number of colors).

**Proof**:

Let depth(t) = number of intervals containing point t.

**Claim 1**: The algorithm uses at most depth = max_t(depth(t)) colors.

**Proof of Claim 1**:
- When processing interval i starting at time s_i, we need a color
- All colors in use are from intervals that haven't finished by s_i
- Number of such intervals ≤ depth(s_i)
- Therefore, we can always find a color among {0, 1, ..., depth-1} ✓

**Claim 2**: We need at least depth colors.

**Proof of Claim 2**:
- Let t* be a time where depth(t*) = depth
- At time t*, depth intervals all overlap
- All these intervals must have different colors
- Therefore, we need at least depth colors ✓

**Conclusion**: 
- Algorithm uses ≤ depth colors (Claim 1)
- Optimal uses ≥ depth colors (Claim 2)
- Therefore, algorithm is optimal ∎

### Mermaid Diagram: Algorithm Flow

```mermaid
flowchart TD
    A[Start: Set of n intervals] --> B[Sort intervals by start time]
    B --> C[Initialize: colors and finish_times maps]
    C --> D{More intervals?}
    D -->|Yes| E[Get next interval i]
    E --> F[Find smallest available color c]
    F --> G{Found color?}
    G -->|Yes| H[Assign color c to interval i]
    G -->|No| I[Create new color and assign it]
    H --> J[Update finish_times]
    I --> J
    J --> D
    D -->|No| K[Return color assignments]
    
    style A fill:#e1f5ff
    style B fill:#fff4e1
    style H fill:#d4edda
    style I fill:#fff3cd
    style K fill:#d1ecf1
```

### Computing Depth

**Method 1: Event-Based**

```python
def compute_depth(intervals):
    """
    Compute maximum depth (maximum overlap).
    
    Args:
        intervals: List of tuples (start, finish)
    
    Returns:
        Maximum depth
    """
    events = []
    
    # Create start and end events
    for start, finish, _ in intervals:
        events.append((start, +1))  # Start: +1
        events.append((finish, -1))  # End: -1
    
    # Sort events (start before end if at same time)
    events.sort()
    
    current_depth = 0
    max_depth = 0
    
    for time, delta in events:
        current_depth += delta
        max_depth = max(max_depth, current_depth)
    
    return max_depth
```

**Method 2: Sweep Line**

```python
def compute_depth_sweep(intervals):
    """
    Compute depth using sweep line.
    
    Returns:
        Maximum depth and the time it occurs
    """
    events = []
    
    for start, finish, interval_id in intervals:
        events.append((start, 'start', interval_id))
        events.append((finish, 'end', interval_id))
    
    events.sort()
    
    active = set()
    max_depth = 0
    max_depth_time = None
    
    for time, event_type, interval_id in events:
        if event_type == 'start':
            active.add(interval_id)
            if len(active) > max_depth:
                max_depth = len(active)
                max_depth_time = time
        else:
            active.remove(interval_id)
    
    return max_depth, max_depth_time
```

### Time Complexity Analysis

**Sorting Phase**: O(n log n)
- Sort n intervals by start time

**Coloring Phase**: O(n · k) where k = number of colors
- For each interval: O(k) to find available color
- In worst case: k = O(n)
- Total: O(n²)

**Optimized with Priority Queue**: O(n log n)
- Use min-heap for available colors
- Each interval: O(log n) operations
- Total: O(n log n)

**Space Complexity**: O(n)
- Store color assignments and finish times

### Mermaid Diagram: Depth Visualization

```mermaid
gantt
    title Interval Coloring Example - Depth Analysis
    dateFormat X
    axisFormat %s

    section Color 0
    I3    :0, 6
    I7    :6, 10
    I11   :12, 16

    section Color 1
    I1    :1, 4
    I4    :5, 7
    I8    :8, 11

    section Color 2
    I10   :2, 14

    section Color 3
    I2    :3, 5
    I6    :5, 9

    section Color 4
    I5    :3, 9

    section Color 5
    I9    :8, 12
```

---

## Related Problems and Variants

### 1. Weighted Interval Scheduling

**Problem**: Each interval has a weight/value. Maximize total weight of non-overlapping intervals.

**Approach**: Dynamic Programming

```python
def weighted_interval_scheduling(intervals):
    """
    Find maximum weight set of non-overlapping intervals.
    
    Args:
        intervals: List of tuples (start, finish, weight)
    
    Returns:
        Maximum total weight
    """
    # Sort by finish time
    intervals = sorted(intervals, key=lambda x: x[1])
    n = len(intervals)
    
    # dp[i] = max weight using intervals 0..i
    dp = [0] * (n + 1)
    
    for i in range(1, n + 1):
        start, finish, weight = intervals[i-1]
        
        # Find latest non-overlapping interval
        j = i - 1
        while j > 0 and intervals[j-1][1] > start:
            j -= 1
        
        # Take or skip current interval
        dp[i] = max(dp[i-1], dp[j] + weight)
    
    return dp[n]
```

**Time Complexity**: O(n²) or O(n log n) with binary search

### 2. Interval Graph Recognition

**Problem**: Given a graph, determine if it's an interval graph.

**Interval Graph**: A graph where vertices are intervals and edges connect overlapping intervals.

**Properties**:
- Chordal graph
- Perfect graph
- Can be recognized in O(n + m) time

### 3. Maximum Disjoint Intervals

**Problem**: Same as interval scheduling - already covered.

### 4. Minimum Interval Cover

**Problem**: Given intervals and a target interval, select minimum number of intervals to cover the target.

**Approach**: Greedy - always select interval that extends coverage the most.

### 5. Interval Scheduling with Deadlines

**Problem**: Each interval has a deadline. Schedule maximum number before deadlines.

**Approach**: Modified greedy considering deadlines.

### 6. Online Interval Coloring

**Problem**: Intervals arrive online. Must assign color immediately without future knowledge.

**Challenge**: Cannot achieve optimal coloring in general.

**Competitive Ratio**: Best online algorithm uses O(log n) times optimal.

### 7. Circular Interval Scheduling

**Problem**: Intervals on a circle (cyclic time).

**Approach**: Try each interval as starting point, run standard algorithm.

---

## Applications

### 1. CPU Scheduling

**Problem**: Schedule processes on CPU cores.

**Interval Scheduling**: Maximize number of processes completed.
**Interval Coloring**: Minimize number of CPU cores needed.

```python
def schedule_processes(processes):
    """
    Schedule processes on minimum number of CPUs.
    
    Args:
        processes: List of (arrival_time, duration, process_id)
    
    Returns:
        CPU assignment for each process
    """
    intervals = [(arrival, arrival + duration, pid) 
                 for arrival, duration, pid in processes]
    return interval_coloring(intervals)
```

### 2. Meeting Room Allocation

**Problem**: Assign meeting rooms to minimize total rooms.

**Solution**: Direct application of interval coloring.

```python
class MeetingScheduler:
    def __init__(self):
        self.rooms = []
    
    def min_meeting_rooms(self, meetings):
        """
        Find minimum number of meeting rooms needed.
        
        Args:
            meetings: List of (start_time, end_time, meeting_name)
        
        Returns:
            Minimum number of rooms
        """
        colors, num_colors = interval_coloring(meetings)
        return num_colors
    
    def assign_rooms(self, meetings):
        """
        Assign each meeting to a specific room.
        
        Returns:
            Dictionary mapping meeting to room number
        """
        colors, _ = interval_coloring(meetings)
        return colors
```

### 3. Train Platform Assignment

**Problem**: Assign platforms to trains arriving/departing at station.

**Objective**: Minimize number of platforms.

**Model**: Each train is an interval [arrival, departure].

### 4. Task Scheduling with Resources

**Problem**: Tasks require resources for duration. Minimize resources.

**Examples**:
- Memory allocation
- Bandwidth allocation
- Tool allocation in manufacturing

### 5. Course Scheduling

**Problem**: Schedule exams/classes in time slots, minimize conflicts.

**Interval Scheduling**: Select maximum non-conflicting exams.
**Interval Coloring**: Minimize number of time slots needed.

### 6. Frequency Assignment

**Problem**: Assign frequencies to radio transmitters.

**Model**: Each transmitter operates during time interval, overlapping transmitters need different frequencies.

### 7. DNA Fragment Assembly

**Problem**: Assemble DNA fragments with overlaps.

**Model**: Fragments as intervals, overlaps indicate relationships.

---

## Practice Problems

### Basic Level

**1. Maximum Non-Overlapping Intervals**
- **Input**: n intervals
- **Output**: Maximum number that don't overlap
- **Solution**: Interval scheduling algorithm
- **Difficulty**: Easy

**2. Minimum Meeting Rooms**
- **Input**: n meeting time intervals
- **Output**: Minimum rooms needed
- **Solution**: Interval coloring / compute depth
- **Difficulty**: Easy
- **LeetCode**: #253

**3. Merge Intervals**
- **Input**: n possibly overlapping intervals
- **Output**: Merged intervals
- **Difficulty**: Medium
- **LeetCode**: #56

```python
def merge_intervals(intervals):
    """Merge overlapping intervals."""
    if not intervals:
        return []
    
    intervals.sort()
    merged = [intervals[0]]
    
    for start, end in intervals[1:]:
        if start <= merged[-1][1]:
            merged[-1] = (merged[-1][0], max(merged[-1][1], end))
        else:
            merged.append((start, end))
    
    return merged
```

### Intermediate Level

**4. Insert Interval**
- **Input**: Sorted intervals + new interval
- **Output**: Merged result
- **Difficulty**: Medium
- **LeetCode**: #57

**5. Non-Overlapping Intervals**
- **Input**: n intervals
- **Output**: Minimum removals to make non-overlapping
- **Difficulty**: Medium
- **LeetCode**: #435

**6. Minimum Arrows to Burst Balloons**
- **Input**: Balloon intervals
- **Output**: Minimum arrows to burst all
- **Difficulty**: Medium
- **LeetCode**: #452
- **Hint**: Similar to interval scheduling

**7. Car Pooling**
- **Input**: Trips with (passengers, start, end)
- **Output**: Can accommodate with limited capacity?
- **Difficulty**: Medium
- **LeetCode**: #1094
- **Hint**: Use depth computation

### Advanced Level

**8. Maximum CPU Load**
- **Input**: Jobs with (start, end, load)
- **Output**: Maximum total load at any time
- **Difficulty**: Hard
- **Approach**: Event-based sweep

**9. Employee Free Time**
- **Input**: Schedule for each employee
- **Output**: Common free time intervals
- **Difficulty**: Hard
- **LeetCode**: #759

**10. Video Stitching**
- **Input**: Video clips as intervals
- **Output**: Minimum clips to cover target interval
- **Difficulty**: Medium
- **LeetCode**: #1024

**11. Maximum Profit in Job Scheduling**
- **Input**: Jobs with (start, end, profit)
- **Output**: Maximum profit
- **Difficulty**: Hard
- **LeetCode**: #1235
- **Approach**: Weighted interval scheduling DP

**12. Exam Room**
- **Input**: Seat students maximizing distance
- **Output**: Data structure for seat assignment
- **Difficulty**: Medium
- **LeetCode**: #855

### Competition-Style Problems

**13. Interval XOR Queries**
- **Input**: Array + interval queries
- **Output**: XOR of values in each interval
- **Technique**: Prefix XOR

**14. Range Module**
- **Input**: Add/remove intervals, query ranges
- **Output**: Efficient data structure
- **Difficulty**: Hard
- **LeetCode**: #715

**15. My Calendar (I, II, III)**
- **Input**: Book events, check conflicts
- **Output**: Can book? Or maximum bookings?
- **Difficulty**: Medium to Hard
- **LeetCode**: #729, #731, #732

---

## Summary and Key Takeaways

### Interval Scheduling

| Aspect | Details |
|--------|---------|
| **Objective** | Maximize non-overlapping intervals |
| **Strategy** | Greedy: Earliest finish time |
| **Correctness** | Exchange argument proof |
| **Time** | O(n log n) |
| **Space** | O(n) |
| **Key Insight** | Finishing early leaves room for more |

### Interval Coloring

| Aspect | Details |
|--------|---------|
| **Objective** | Minimize colors for overlapping intervals |
| **Strategy** | Greedy: Earliest start time, reuse colors |
| **Correctness** | Depth equals minimum colors |
| **Time** | O(n log n) with priority queue |
| **Space** | O(n) |
| **Key Insight** | Number of colors = maximum overlap depth |

### Comparison

```mermaid
flowchart LR
    A[Interval Problems] --> B[Interval Scheduling]
    A --> C[Interval Coloring]
    
    B --> D[Sort by finish time]
    B --> E[Select greedily]
    B --> F[Maximize count]
    
    C --> G[Sort by start time]
    C --> H[Assign colors]
    C --> I[Minimize colors]
    
    style A fill:#e1f5ff
    style B fill:#d4edda
    style C fill:#fff3cd
```

### Mastery Checklist

**Interval Scheduling**:
- [ ] Understand greedy strategy (earliest finish time)
- [ ] Implement basic algorithm
- [ ] Prove correctness with exchange argument
- [ ] Recognize why other strategies fail
- [ ] Solve weighted variant with DP
- [ ] Apply to real-world scheduling problems

**Interval Coloring**:
- [ ] Understand depth concept
- [ ] Implement basic algorithm
- [ ] Prove optimality (depth = min colors)
- [ ] Compute depth efficiently
- [ ] Implement optimized version with priority queue
- [ ] Apply to resource allocation problems

**Advanced Skills**:
- [ ] Solve 10+ interval problems
- [ ] Recognize interval graph properties
- [ ] Handle online/dynamic scenarios
- [ ] Combine with other techniques (DP, segment trees)

### Common Patterns

**Recognition**:
- Keywords: "schedule", "allocate", "maximize", "minimize resources"
- Data: Start/end times or ranges
- Constraints: Non-overlapping or resource limits

**Approach Selection**:
```
If maximizing selections:
    → Interval Scheduling (earliest finish time)

If minimizing resources:
    → Interval Coloring (compute depth)

If weighted/valued intervals:
    → Dynamic Programming

If online/real-time:
    → Greedy with data structures (heaps, BST)
```

### Further Study

**Next Topics**:
1. **Segment Trees**: Fast range query updates
2. **Sweep Line Algorithms**: General event processing
3. **Computational Geometry**: Interval graphs, overlap detection
4. **Online Algorithms**: Competitive analysis
5. **Approximation Algorithms**: When exact solution is hard

**Resources**:
- **Algorithm Design** by Kleinberg & Tardos (Chapter 4)
- **Introduction to Algorithms** (CLRS) - Greedy algorithms
- LeetCode Interval Problems tag
- Codeforces: Greedy and DP problems

---

**Remember**: Interval problems are fundamental to greedy algorithms and scheduling theory. Master both scheduling and coloring—they appear frequently in interviews and competitive programming!
