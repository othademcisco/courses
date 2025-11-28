# Line Segment Intersection - Comprehensive Guide

## Table of Contents
1. [Introduction and Motivation](#introduction-and-motivation)
2. [Mathematical Foundations](#mathematical-foundations)
3. [Core Algorithms](#core-algorithms)
4. [Advanced Topics](#advanced-topics)
5. [Applications](#applications)
6. [Practice Problems](#practice-problems)

---

## Introduction and Motivation

### What is Line Segment Intersection?

**Line Segment Intersection** is a fundamental problem in computational geometry that asks:
- **Simple Version**: Given two line segments, do they intersect?
- **General Version**: Given n line segments, find all pairs that intersect.

### Why Study This Problem?

1. **Computer Graphics**: Rendering, collision detection, ray tracing
2. **Geographic Information Systems (GIS)**: Map overlay, route planning
3. **CAD/CAM**: Circuit board design, mechanical part validation
4. **Robotics**: Path planning, obstacle avoidance
5. **Theoretical Foundation**: Building block for more complex geometric algorithms

### Problem Complexity

- **Two segments**: O(1) time
- **n segments (naive)**: O(n²) time - check all pairs
- **n segments (optimal)**: O(n log n + k) time, where k = number of intersections

---

## Mathematical Foundations

### 1. Vector and Line Representation

#### Point Representation
A point in 2D space: **P = (x, y)**

#### Line Segment Representation
A line segment from point **P₁ = (x₁, y₁)** to **P₂ = (x₂, y₂)**

**Parametric Form**:
```
P(t) = P₁ + t(P₂ - P₁) = (1-t)P₁ + tP₂,  where t ∈ [0, 1]
```
- When t = 0: P(0) = P₁
- When t = 1: P(1) = P₂
- When 0 < t < 1: P(t) is between P₁ and P₂

**Vector Form**:
Direction vector: **v = P₂ - P₁ = (x₂ - x₁, y₂ - y₁)**

### 2. Cross Product and Orientation

The **cross product** in 2D (actually the z-component of 3D cross product):

```
cross(A, B) = Aₓ × Bᵧ - Aᵧ × Bₓ
```

#### Orientation Test

For three points P₁, P₂, P₃, the orientation is:

```
orientation(P₁, P₂, P₃) = sign((P₂ - P₁) × (P₃ - P₁))
                        = sign((x₂ - x₁)(y₃ - y₁) - (y₂ - y₁)(x₃ - x₁))
```

**Interpretation**:
- **Positive (+)**: P₃ is to the **left** of vector P₁P₂ (counter-clockwise turn)
- **Negative (-)**: P₃ is to the **right** of vector P₁P₂ (clockwise turn)
- **Zero (0)**: P₃ is **collinear** with P₁P₂

**Visual Example**:
```
        P₃              P₃ is LEFT of P₁P₂
       /                orientation > 0
      /
P₁---P₂


P₁---P₂
      \
       \
        P₃              P₃ is RIGHT of P₁P₂
                        orientation < 0


P₁---P₃---P₂            P₃ is COLLINEAR
                        orientation = 0
```

### 3. Bounding Box Test

Before expensive calculations, check if bounding boxes overlap:

For segments [P₁, P₂] and [P₃, P₄]:
```
max(min(x₁, x₂), min(x₃, x₄)) ≤ min(max(x₁, x₂), max(x₃, x₄))
AND
max(min(y₁, y₂), min(y₃, y₄)) ≤ min(max(y₁, y₂), max(y₃, y₄))
```

This is a **quick rejection test**: if bounding boxes don't overlap, segments can't intersect.

---

## Core Algorithms

### Algorithm 1: Two Segment Intersection (O(1))

#### Method 1: Orientation-Based Test

**Key Insight**: Two segments [P₁P₂] and [P₃P₄] intersect if and only if:
1. P₃ and P₄ are on **opposite sides** of line P₁P₂, AND
2. P₁ and P₂ are on **opposite sides** of line P₃P₄

OR one of the special cases (collinear) holds.

**Algorithm**:
```python
def segments_intersect(P1, P2, P3, P4):
    """
    Check if line segments P1P2 and P3P4 intersect.
    Returns True if they intersect, False otherwise.
    """
    def orientation(p, q, r):
        """
        Returns:
         1 if r is counter-clockwise from pq
        -1 if r is clockwise from pq
         0 if p, q, r are collinear
        """
        val = (q[1] - p[1]) * (r[0] - q[0]) - (q[0] - p[0]) * (r[1] - q[1])
        if val == 0:
            return 0
        return 1 if val > 0 else -1
    
    def on_segment(p, q, r):
        """
        Check if point q lies on segment pr (given they are collinear)
        """
        return (q[0] <= max(p[0], r[0]) and q[0] >= min(p[0], r[0]) and
                q[1] <= max(p[1], r[1]) and q[1] >= min(p[1], r[1]))
    
    # Find orientations
    o1 = orientation(P1, P2, P3)
    o2 = orientation(P1, P2, P4)
    o3 = orientation(P3, P4, P1)
    o4 = orientation(P3, P4, P2)
    
    # General case: segments intersect
    if o1 != o2 and o3 != o4:
        return True
    
    # Special cases: collinear points
    # P3 lies on segment P1P2
    if o1 == 0 and on_segment(P1, P3, P2):
        return True
    
    # P4 lies on segment P1P2
    if o2 == 0 and on_segment(P1, P4, P2):
        return True
    
    # P1 lies on segment P3P4
    if o3 == 0 and on_segment(P3, P1, P4):
        return True
    
    # P2 lies on segment P3P4
    if o4 == 0 and on_segment(P3, P2, P4):
        return True
    
    return False
```

**Time Complexity**: O(1) - constant number of operations
**Space Complexity**: O(1)

#### Method 2: Parametric Intersection

Two segments can be represented parametrically:
```
P₁ + t(P₂ - P₁),  t ∈ [0, 1]
P₃ + s(P₄ - P₃),  s ∈ [0, 1]
```

They intersect when:
```
P₁ + t(P₂ - P₁) = P₃ + s(P₄ - P₃)
```

Solving for t and s:
```
t = ((P₃ - P₁) × (P₄ - P₃)) / ((P₂ - P₁) × (P₄ - P₃))
s = ((P₃ - P₁) × (P₂ - P₁)) / ((P₂ - P₁) × (P₄ - P₃))
```

Segments intersect if **0 ≤ t ≤ 1** and **0 ≤ s ≤ 1**.

```python
def parametric_intersection(P1, P2, P3, P4):
    """
    Find intersection point using parametric method.
    Returns (True, point) if intersects, (False, None) otherwise.
    """
    def cross_product_2d(v1, v2):
        return v1[0] * v2[1] - v1[1] * v2[0]
    
    d1 = (P2[0] - P1[0], P2[1] - P1[1])  # Direction of first segment
    d2 = (P4[0] - P3[0], P4[1] - P3[1])  # Direction of second segment
    d3 = (P3[0] - P1[0], P3[1] - P1[1])  # From P1 to P3
    
    cross_d1_d2 = cross_product_2d(d1, d2)
    
    # Parallel or collinear
    if abs(cross_d1_d2) < 1e-10:
        # Check if collinear and overlapping
        cross_d3_d1 = cross_product_2d(d3, d1)
        if abs(cross_d3_d1) < 1e-10:
            # Collinear - check overlap (simplified)
            return (False, None)  # Could extend to handle this case
        return (False, None)  # Parallel, no intersection
    
    t = cross_product_2d(d3, d2) / cross_d1_d2
    s = cross_product_2d(d3, d1) / cross_d1_d2
    
    if 0 <= t <= 1 and 0 <= s <= 1:
        # Intersection point
        intersection = (P1[0] + t * d1[0], P1[1] + t * d1[1])
        return (True, intersection)
    
    return (False, None)
```

**Advantages**:
- Gives actual intersection point
- Naturally handles numerical cases

**Disadvantages**:
- Division operations (watch for division by zero)
- Floating-point precision issues

---

### Algorithm 2: Sweep Line Algorithm for n Segments

For n line segments, the naive approach checking all pairs is O(n²). The **sweep line algorithm** reduces this to O((n + k) log n), where k is the number of intersections.

#### Key Idea

Imagine a vertical line sweeping from left to right across the plane:
1. **Event points**: segment endpoints and intersections
2. **Active segments**: segments currently intersecting the sweep line
3. **Ordering**: segments ordered by y-coordinate at sweep line

#### Data Structures

1. **Event Queue** (Priority Queue): Stores events sorted by x-coordinate
   - **Start event**: segment begins
   - **End event**: segment ends
   - **Intersection event**: two segments intersect

2. **Status Structure** (Balanced BST): Stores active segments ordered by y-coordinate
   - Insert when segment starts
   - Delete when segment ends
   - Reorder when intersection occurs

#### Algorithm Steps

```
1. Initialize event queue with all segment endpoints
2. While event queue is not empty:
   a. Get next event point p
   b. Handle event based on type:
      - START: Insert segment into status structure
               Check for intersections with neighbors
      - END: Remove segment from status structure
             Check if neighbors now intersect
      - INTERSECTION: Swap two segments in status structure
                      Report intersection
                      Check for new intersections with neighbors
```

#### Detailed Example with Complete Tracing

Let's trace the algorithm on a concrete example with 4 segments:

**Input Segments**:
```
S1: (1, 1) → (7, 3)    [red line, gentle upward slope]
S2: (2, 4) → (6, 2)    [blue line, downward slope]
S3: (3, 1) → (5, 5)    [green line, steep upward slope]
S4: (4, 0) → (8, 4)    [orange line, moderate upward slope]
```

**Visual Representation**:
```
y
5 |        *S3
4 |  *S2       *S4
3 |      *S1
2 |          *S2
1 | *S1  *S3
0 |    *S4
  +------------------x
  0 1 2 3 4 5 6 7 8

Expected intersections:
- S1 and S2 intersect
- S1 and S3 intersect
- S3 and S4 intersect
```

**Step-by-Step Trace**:

---

**INITIALIZATION**:

Event Queue (sorted by x-coordinate):
```
[(1, 1, START, S1),     // x=1
 (2, 4, START, S2),     // x=2
 (3, 1, START, S3),     // x=3
 (4, 0, START, S4),     // x=4
 (5, 5, END, S3),       // x=5
 (6, 2, END, S2),       // x=6
 (7, 3, END, S1),       // x=7
 (8, 4, END, S4)]       // x=8
```

Status Structure: `[]` (empty)
Intersections Found: `[]`

---

**EVENT 1: Process (1, 1, START, S1)**

Sweep Line Position: x = 1

```
y
  |
  | *S1 ← Segment S1 starts
  |
  +---- x=1
```

**Action**:
1. Insert S1 into status structure
2. Status: `[S1]` (only one segment, no neighbors to check)

**State After Event 1**:
- Event Queue: 7 events remaining
- Status: `[S1]`
- Intersections: `[]`

---

**EVENT 2: Process (2, 4, START, S2)**

Sweep Line Position: x = 2

```
y
4 | *S2 ← Segment S2 starts
  | |
  | |S1
1 | •
  +---- x=2

At x=2:
- S1 is at y ≈ 1.33
- S2 is at y = 4
Order: S1 below S2
```

**Action**:
1. Insert S2 into status structure
2. Status becomes: `[S1, S2]` (ordered by y-coordinate at x=2)
3. Check S2 with its predecessor S1:
   - Compute intersection of S1 and S2
   - S1: (1,1) → (7,3), slope = (3-1)/(7-1) = 2/6 = 1/3
   - S2: (2,4) → (6,2), slope = (2-4)/(6-2) = -2/4 = -1/2
   - Using parametric method:
     * Intersection found at (4.4, 2.13) approximately
   - Add event: (4.4, 2.13, CROSS, [S1, S2])

**State After Event 2**:
- Event Queue: 6 original + 1 new intersection event
- Status: `[S1, S2]`
- Intersections: `[]` (not reported yet)

Updated Event Queue:
```
[(3, 1, START, S3),
 (4, 0, START, S4),
 (4.4, 2.13, CROSS, [S1, S2]),  ← NEW
 (5, 5, END, S3),
 (6, 2, END, S2),
 (7, 3, END, S1),
 (8, 4, END, S4)]
```

---

**EVENT 3: Process (3, 1, START, S3)**

Sweep Line Position: x = 3

```
y
4 |   S2
  |  / 
  | /S1
  |/
1 |*S3 ← Segment S3 starts
  +---- x=3

At x=3:
- S1 is at y ≈ 1.67
- S2 is at y ≈ 3.5
- S3 is at y = 1
Order: S3, S1, S2
```

**Action**:
1. Insert S3 into status structure
2. Status becomes: `[S3, S1, S2]`
3. Check S3 with neighbors:
   - **Predecessor**: None (S3 is at bottom)
   - **Successor**: S1
   - Compute intersection of S3 and S1:
     * S3: (3,1) → (5,5), slope = 4/2 = 2
     * S1: (1,1) → (7,3), slope = 1/3
     * They intersect at approximately (3.67, 2.33)
   - Add event: (3.67, 2.33, CROSS, [S3, S1])

**State After Event 3**:
- Status: `[S3, S1, S2]`
- New intersection event added

Updated Event Queue (after adding S3∩S1 intersection):
```
[(3.67, 2.33, CROSS, [S3, S1]),  ← NEW (processed next!)
 (4, 0, START, S4),
 (4.4, 2.13, CROSS, [S1, S2]),
 (5, 5, END, S3),
 (6, 2, END, S2),
 (7, 3, END, S1),
 (8, 4, END, S4)]
```

---

**EVENT 4: Process (3.67, 2.33, CROSS, [S3, S1])**

Sweep Line Position: x = 3.67

```
y
    |   S2
    |  /|
    |S3×S1  ← Intersection!
    | /|
    |/ |
    +---- x=3.67

Before swap:  [S3, S1, S2]
S3 and S1 cross here
After swap:   [S1, S3, S2]
```

**Action**:
1. **Report intersection**: S1 ∩ S3 at (3.67, 2.33) ✓
2. Swap S1 and S3 in status structure
   - Remove both
   - Re-insert (order changes automatically)
3. Status becomes: `[S1, S3, S2]` (S1 now below S3)
4. Check new neighbors:
   - S1's new neighbors: None (below), S3 (above)
   - S3's new neighbors: S1 (below), S2 (above)
   - Check S3 ∩ S2: Already scheduled (will be checked when they become adjacent)
   - No new intersections to add at this point

**State After Event 4**:
- Status: `[S1, S3, S2]`
- Intersections: `[(3.67, 2.33, S1, S3)]`

---

**EVENT 5: Process (4, 0, START, S4)**

Sweep Line Position: x = 4

```
y
4 |   S2
  |  /|
3 | S3 |S1
  | /  |
1 |/   |
0 |*S4 ← Segment S4 starts
  +---- x=4

At x=4:
- S4 is at y = 0
- S1 is at y ≈ 1.5
- S3 is at y = 3
- S2 is at y = 3
Order: S4, S1, S3, S2
```

**Action**:
1. Insert S4 into status structure
2. Status becomes: `[S4, S1, S3, S2]`
3. Check S4 with neighbors:
   - **Predecessor**: None
   - **Successor**: S1
   - Check intersection S4 ∩ S1:
     * They don't intersect in their valid range
     * No new event

**State After Event 5**:
- Status: `[S4, S1, S3, S2]`
- No new intersections added

---

**EVENT 6: Process (4.4, 2.13, CROSS, [S1, S2])**

Sweep Line Position: x = 4.4

```
y
    |  S2
    |  |×S1  ← Intersection!
    | S3 |
    |/   |
    S4   |
    +---- x=4.4

Before swap:  [S4, S3, S1, S2]
After swap:   [S4, S3, S2, S1]
```

**Action**:
1. **Report intersection**: S1 ∩ S2 at (4.4, 2.13) ✓
2. Swap S1 and S2 in status
3. Status becomes: `[S4, S3, S2, S1]`
4. Check new neighbors:
   - S2's new successor is S1 (already checked)
   - S1's new predecessor is S2 (already checked)
   - No new intersections

**Action**:
1. **Report intersection**: S1 ∩ S2 at (4.4, 2.13) ✓
2. Swap S1 and S2 in status
3. Status becomes: `[S4, S3, S2, S1]`
4. Check new neighbors:
   - S3's new neighbors: S4 (below), S2 (above)
   - Check S3 ∩ S4:
     * S3: (3,1) → (5,5)
     * S4: (4,0) → (8,4)
     * Intersection at approximately (4.67, 2.33)
   - Add event: (4.67, 2.33, CROSS, [S3, S4])

**State After Event 6**:
- Status: `[S4, S3, S2, S1]`
- Intersections: `[(3.67, 2.33, S1, S3), (4.4, 2.13, S1, S2)]`
- New intersection event added

---

**EVENT 7: Process (4.67, 2.33, CROSS, [S3, S4])**

Sweep Line Position: x = 4.67

```
y
    |  S2 S1
    | ×     ← S3 and S4 intersect!
    |S4 S3
    +---- x=4.67
```

**Action**:
1. **Report intersection**: S3 ∩ S4 at (4.67, 2.33) ✓
2. Swap S3 and S4
3. Status becomes: `[S3, S4, S2, S1]`
4. Check new neighbors (no new intersections)

**State After Event 7**:
- Status: `[S3, S4, S2, S1]`
- Intersections: `[(3.67, 2.33, S1, S3), (4.4, 2.13, S1, S2), (4.67, 2.33, S3, S4)]`

---

**EVENT 8: Process (5, 5, END, S3)**

Sweep Line Position: x = 5

```
y
5 |    *← S3 ends
  |   /|S1
  |  / |
  | S4 S2
  +---- x=5
```

**Action**:
1. Remove S3 from status
2. Status becomes: `[S4, S2, S1]`
3. Check if S3's former neighbors (S4 and S2) now intersect:
   - Compute S4 ∩ S2
   - They don't intersect (or intersection already passed)

**State After Event 8**:
- Status: `[S4, S2, S1]`
- No new events

---

**EVENT 9: Process (6, 2, END, S2)**

Sweep Line Position: x = 6

**Action**:
1. Remove S2 from status
2. Status becomes: `[S4, S1]`
3. Check if S4 and S1 intersect (they don't)

---

**EVENT 10: Process (7, 3, END, S1)**

**Action**:
1. Remove S1 from status
2. Status becomes: `[S4]`

---

**EVENT 11: Process (8, 4, END, S4)**

**Action**:
1. Remove S4 from status
2. Status becomes: `[]`

---

**FINAL RESULT**:

**Intersections Found** (in order of discovery):
```
1. S1 ∩ S3 at (3.67, 2.33)
2. S1 ∩ S2 at (4.4, 2.13)
3. S3 ∩ S4 at (4.67, 2.33)
```

**Summary Visualization**:
```
y
5 |        *
4 |  *    ③  *
3 |    ① *②
2 |          *
1 | *    *
0 |    *
  +------------------x
  0 1 2 3 4 5 6 7 8

① = S1 ∩ S3
② = S1 ∩ S2
③ = S3 ∩ S4
```

---

#### Key Insights from the Trace

**1. Event Processing Order**:
- Events are processed strictly left-to-right (by x-coordinate)
- Intersection events are discovered dynamically and added to the queue

**2. Status Structure Behavior**:
```
x=1:    [S1]
x=2:    [S1, S2]
x=3:    [S3, S1, S2]
x=3.67: [S1, S3, S2]      ← swap at intersection (S3 crosses S1)
x=4:    [S4, S1, S3, S2]  ← S4 starts
x=4.4:  [S4, S3, S2, S1]  ← swap at intersection (S1 crosses S2)
x=4.67: [S3, S4, S2, S1]  ← swap at intersection (S3 crosses S4)
```

**Note**: Events are always processed in increasing x-order. The intersection event at x=3.67 
is processed BEFORE the start event at x=4, because 3.67 < 4. This is crucial for correctness!

**3. Neighbor Checking**:
- Only adjacent segments in status structure need to be checked
- This is the key optimization: reduces O(n²) to O(n log n + k)

**4. Intersection Discovery**:
- Intersections are not known in advance
- They are predicted by checking neighbors
- Only future intersections are added (x > sweep_x)

---

#### Why This Algorithm is Correct

**Invariant**: At any sweep line position x, if two segments s₁ and s₂ intersect at some x' > x, then they must be adjacent at some point between x and x'.

**Proof Sketch**:
1. Two segments can only intersect if they are neighbors at the intersection point
2. Before intersection: one is above, one is below
3. At intersection: they swap positions
4. We detect this by checking neighbors when:
   - A segment starts (becomes neighbor to existing segments)
   - Segments swap (new neighbor relationships form)

**Why We Don't Miss Intersections**:
- Every intersection point is either:
  - Detected when a segment starts and becomes neighbor to another, OR
  - Detected when two segments become neighbors due to a previous intersection
- The status structure ensures all neighboring pairs are checked

---

#### Detailed Implementation

```python
from sortedcontainers import SortedList
import heapq

class Event:
    """Event for sweep line algorithm"""
    LEFT = 0   # Segment starts
    RIGHT = 1  # Segment ends
    CROSS = 2  # Segments intersect
    
    def __init__(self, x, y, event_type, segments=None):
        self.x = x
        self.y = y
        self.type = event_type
        self.segments = segments or []
    
    def __lt__(self, other):
        # Sort by x, then by y, then by type
        if self.x != other.x:
            return self.x < other.x
        if self.y != other.y:
            return self.y < other.y
        return self.type < other.type

class Segment:
    """Line segment with endpoints"""
    def __init__(self, p1, p2, segment_id):
        # Ensure p1 is leftmost point
        if p1[0] > p2[0] or (p1[0] == p2[0] and p1[1] > p2[1]):
            p1, p2 = p2, p1
        self.p1 = p1
        self.p2 = p2
        self.id = segment_id
    
    def y_at_x(self, x):
        """Get y-coordinate at given x"""
        if self.p2[0] == self.p1[0]:  # Vertical segment
            return self.p1[1]
        t = (x - self.p1[0]) / (self.p2[0] - self.p1[0])
        return self.p1[1] + t * (self.p2[1] - self.p1[1])
    
    def __lt__(self, other):
        """Compare segments by y-coordinate at current sweep line"""
        # This will be called with a global sweep_x
        return self.y_at_x(sweep_x) < other.y_at_x(sweep_x)

def find_intersection(seg1, seg2):
    """Find intersection point of two segments (if exists)"""
    def cross_product(v1, v2):
        return v1[0] * v2[1] - v1[1] * v2[0]
    
    d1 = (seg1.p2[0] - seg1.p1[0], seg1.p2[1] - seg1.p1[1])
    d2 = (seg2.p2[0] - seg2.p1[0], seg2.p2[1] - seg2.p1[1])
    d3 = (seg2.p1[0] - seg1.p1[0], seg2.p1[1] - seg1.p1[1])
    
    cross = cross_product(d1, d2)
    if abs(cross) < 1e-10:
        return None  # Parallel
    
    t = cross_product(d3, d2) / cross
    s = cross_product(d3, d1) / cross
    
    if 0 <= t <= 1 and 0 <= s <= 1:
        return (seg1.p1[0] + t * d1[0], seg1.p1[1] + t * d1[1])
    return None

def sweep_line_intersections(segments):
    """
    Find all intersections using sweep line algorithm.
    
    Args:
        segments: List of segments, each as ((x1,y1), (x2,y2))
    
    Returns:
        List of intersection points
    """
    global sweep_x
    
    # Convert to Segment objects
    segs = [Segment(s[0], s[1], i) for i, s in enumerate(segments)]
    
    # Initialize event queue
    events = []
    for seg in segs:
        heapq.heappush(events, Event(seg.p1[0], seg.p1[1], Event.LEFT, [seg]))
        heapq.heappush(events, Event(seg.p2[0], seg.p2[1], Event.RIGHT, [seg]))
    
    # Status structure (active segments)
    status = SortedList()
    intersections = []
    processed = set()  # Track processed intersection pairs
    
    while events:
        event = heapq.heappop(events)
        sweep_x = event.x  # Update global sweep position
        
        if event.type == Event.LEFT:
            # Segment starts
            seg = event.segments[0]
            status.add(seg)
            
            # Check intersection with neighbors
            idx = status.index(seg)
            
            # Check with predecessor
            if idx > 0:
                pred = status[idx - 1]
                intersection = find_intersection(seg, pred)
                if intersection and (seg.id, pred.id) not in processed:
                    if intersection[0] > sweep_x:  # Only future intersections
                        heapq.heappush(events, 
                            Event(intersection[0], intersection[1], 
                                  Event.CROSS, [seg, pred]))
                        processed.add((min(seg.id, pred.id), max(seg.id, pred.id)))
            
            # Check with successor
            if idx < len(status) - 1:
                succ = status[idx + 1]
                intersection = find_intersection(seg, succ)
                if intersection and (seg.id, succ.id) not in processed:
                    if intersection[0] > sweep_x:
                        heapq.heappush(events,
                            Event(intersection[0], intersection[1],
                                  Event.CROSS, [seg, succ]))
                        processed.add((min(seg.id, succ.id), max(seg.id, succ.id)))
        
        elif event.type == Event.RIGHT:
            # Segment ends
            seg = event.segments[0]
            idx = status.index(seg)
            
            # Check if neighbors intersect
            if 0 < idx < len(status) - 1:
                pred = status[idx - 1]
                succ = status[idx + 1]
                intersection = find_intersection(pred, succ)
                if intersection and (pred.id, succ.id) not in processed:
                    if intersection[0] > sweep_x:
                        heapq.heappush(events,
                            Event(intersection[0], intersection[1],
                                  Event.CROSS, [pred, succ]))
                        processed.add((min(pred.id, succ.id), max(pred.id, succ.id)))
            
            status.remove(seg)
        
        elif event.type == Event.CROSS:
            # Intersection event
            seg1, seg2 = event.segments
            intersections.append((event.x, event.y, seg1.id, seg2.id))
            
            # Swap segments in status (handled automatically by re-sort)
            if seg1 in status and seg2 in status:
                # Remove and re-insert to update ordering
                status.remove(seg1)
                status.remove(seg2)
                status.add(seg1)
                status.add(seg2)
    
    return intersections
```

#### Complexity Analysis

**Time Complexity**: O((n + k) log n)
- n endpoints to process
- k intersections to process
- Each operation on status structure: O(log n)

**Space Complexity**: O(n + k)
- Event queue: O(n + k)
- Status structure: O(n) at most

**Output-Sensitive**: If k is small (few intersections), algorithm is nearly O(n log n).

---

## Advanced Topics

### 1. Handling Degeneracies

Real-world data often has special cases:

#### Vertical Segments
```python
def compare_at_sweep(seg1, seg2, sweep_x):
    """Handle vertical segments specially"""
    # If vertical, use minimum y-coordinate
    if seg1.p1[0] == seg1.p2[0]:  # seg1 is vertical
        y1 = min(seg1.p1[1], seg1.p2[1])
    else:
        y1 = seg1.y_at_x(sweep_x)
    
    if seg2.p1[0] == seg2.p2[0]:  # seg2 is vertical
        y2 = min(seg2.p1[1], seg2.p2[1])
    else:
        y2 = seg2.y_at_x(sweep_x)
    
    return y1 < y2
```

#### Overlapping Segments
- Collinear segments that partially overlap
- Requires special handling in both detection and reporting

#### Multiple Segments Meeting at a Point
- More than 2 segments intersecting at same point
- Need to process all simultaneously

### 2. Bentley-Ottmann Algorithm

A refined version of sweep line that handles all degeneracies correctly:

**Key Improvements**:
1. **Event point handling**: Groups all events at same point
2. **Upper/Lower segments**: Distinguishes segments entering vs. leaving
3. **Contains segments**: Segments passing through point
4. **Proper ordering**: Handles all special cases

**Pseudocode**:
```
For each event point p:
  1. Find all segments with p as endpoint or intersection
  2. U(p) = segments with p as upper endpoint
  3. L(p) = segments with p as lower endpoint  
  4. C(p) = segments containing p in interior
  5. If |U(p) ∪ L(p) ∪ C(p)| > 1:
       Report intersection at p
  6. Delete L(p) ∪ C(p) from status
  7. Insert U(p) ∪ C(p) into status
  8. If U(p) ∪ C(p) = ∅:
       Check if neighbors of p intersect
     Else:
       Check leftmost of U(p) ∪ C(p) with left neighbor
       Check rightmost of U(p) ∪ C(p) with right neighbor
```

### 3. Numerical Robustness

Floating-point arithmetic can cause errors:

#### Problem Example
```
Two segments that should intersect:
  S1: (0, 0) to (1, 1)
  S2: (0, 1) to (1, 0)

Theoretical intersection: (0.5, 0.5)
Computed: (0.4999999997, 0.5000000003)
```

#### Solutions

**1. Exact Arithmetic**
```python
from fractions import Fraction

def exact_intersection(seg1, seg2):
    """Use rational arithmetic for exact computation"""
    # Convert to fractions
    p1 = (Fraction(seg1.p1[0]), Fraction(seg1.p1[1]))
    p2 = (Fraction(seg1.p2[0]), Fraction(seg1.p2[1]))
    # ... rest of computation with Fraction
```

**2. Epsilon Tolerance**
```python
EPSILON = 1e-10

def approximately_equal(a, b):
    return abs(a - b) < EPSILON
```

**3. Integer Coordinates**
- Scale floating-point to integers
- Work in integer space
- Scale back if needed

**4. Symbolic Perturbation**
- Conceptually perturb points to avoid degeneracies
- Don't actually perturb; use symbolic rules

### 4. Half-Plane Intersection

Related problem: Given n half-planes, find their intersection.

**Application**: Linear programming in 2D

**Algorithm**: Incremental construction with sweep line
- Time: O(n log n)
- Build convex polygon incrementally

---

## Applications

### 1. Map Overlay (GIS)

**Problem**: Given two maps with polygonal regions, find overlay.

**Solution**: 
- Decompose polygons into segments
- Find all segment intersections
- Build overlay graph
- Trace resulting regions

**Complexity**: O(n log n + k), where k = overlay complexity

### 2. Hidden Line Removal (Graphics)

**Problem**: Render 3D scene removing occluded lines.

**Approach**:
- Project 3D segments to 2D
- Determine visibility using segment intersection
- Remove hidden portions

### 3. Robot Motion Planning

**Problem**: Plan collision-free path for robot.

**Approach**:
- Represent obstacles as polygons
- Check if straight-line paths intersect obstacles
- Build visibility graph
- Find shortest path

### 4. Circuit Board Design

**Problem**: Route wires without crossings.

**Approach**:
- Model wires as segments
- Detect violations using intersection detection
- Reroute to eliminate crossings

### 5. Computational Morphology

**Problem**: Analyze shapes and structures.

**Applications**:
- Medical imaging: blood vessel analysis
- Materials science: crack detection
- Biology: neuron tracing

---

## Practice Problems

### Basic Problems

1. **Two Segment Intersection**
   - **Input**: Two segments
   - **Output**: True/False and intersection point
   - **Difficulty**: Easy
   - **Focus**: Implement orientation test correctly

2. **Closest Pair of Segments**
   - **Input**: n segments
   - **Output**: Minimum distance between any two
   - **Difficulty**: Medium
   - **Hint**: Sweep line with distance pruning

3. **Segment Intersection Count**
   - **Input**: n segments
   - **Output**: Total number of intersections
   - **Difficulty**: Medium
   - **Focus**: Implement sweep line algorithm

### Intermediate Problems

4. **Rectangle Intersection**
   - **Input**: n axis-aligned rectangles
   - **Output**: All intersecting pairs
   - **Difficulty**: Medium
   - **Hint**: Sweep line with interval tree

5. **Convex Hull with Segments**
   - **Input**: n segments
   - **Output**: Convex hull of all endpoints
   - **Difficulty**: Medium
   - **Extension**: Convex hull of union of segments

6. **Simple Polygon Construction**
   - **Input**: n segments
   - **Output**: Can they form a simple (non-self-intersecting) polygon?
   - **Difficulty**: Hard
   - **Approach**: Check for intersections except at endpoints

### Advanced Problems

7. **All Intersection Points**
   - **Input**: n segments
   - **Output**: All intersection points with multiplicities
   - **Difficulty**: Hard
   - **Challenge**: Handle degeneracies correctly

8. **Segment Arrangement**
   - **Input**: n segments
   - **Output**: Planar subdivision they create
   - **Difficulty**: Hard
   - **Topics**: DCEL, face traversal

9. **Maximum Non-Crossing Matching**
   - **Input**: Points on two parallel lines, potential connections
   - **Output**: Maximum subset with no crossings
   - **Difficulty**: Hard
   - **Approach**: Dynamic programming + intersection detection

### Competition-Style Problems

10. **Laser Mirrors** (IOI-style)
    - Laser bounces off mirrors (segments)
    - Find where it exits
    - **Techniques**: Ray tracing, segment intersection

11. **Fence Painting** (USACO-style)
    - n painters paint segments of fence
    - Some segments overlap
    - Count total painted length
    - **Approach**: Sweep line or interval merging

12. **Art Gallery** (ACM ICPC-style)
    - Polygon gallery with walls (segments)
    - Place minimum cameras to see all walls
    - **Topics**: Visibility, intersection, optimization

---

## Implementation Tips

### 1. Testing Strategy

```python
def test_segment_intersection():
    """Comprehensive test cases"""
    
    # Test 1: Clear intersection
    assert segments_intersect((0,0), (2,2), (0,2), (2,0)) == True
    
    # Test 2: No intersection
    assert segments_intersect((0,0), (1,1), (2,2), (3,3)) == False
    
    # Test 3: Parallel segments
    assert segments_intersect((0,0), (1,0), (0,1), (1,1)) == False
    
    # Test 4: Collinear, overlapping
    assert segments_intersect((0,0), (2,0), (1,0), (3,0)) == True
    
    # Test 5: Collinear, non-overlapping
    assert segments_intersect((0,0), (1,0), (2,0), (3,0)) == False
    
    # Test 6: T-intersection
    assert segments_intersect((0,0), (2,0), (1,1), (1,-1)) == True
    
    # Test 7: Endpoint touching
    assert segments_intersect((0,0), (1,1), (1,1), (2,0)) == True
    
    # Test 8: Vertical segments
    assert segments_intersect((1,0), (1,2), (0,1), (2,1)) == True
    
    # Test 9: Very close but not intersecting (precision)
    assert segments_intersect((0,0), (1,1), (1.00001,0), (2,1)) == False
    
    print("All tests passed!")
```

### 2. Debugging Visualization

```python
import matplotlib.pyplot as plt

def visualize_segments(segments, intersections=None):
    """Visualize segments and intersections"""
    plt.figure(figsize=(10, 10))
    
    # Draw segments
    for seg in segments:
        p1, p2 = seg
        plt.plot([p1[0], p2[0]], [p1[1], p2[1]], 'b-', linewidth=2)
        plt.plot([p1[0], p2[0]], [p1[1], p2[1]], 'bo', markersize=8)
    
    # Draw intersections
    if intersections:
        for point in intersections:
            plt.plot(point[0], point[1], 'ro', markersize=12)
    
    plt.grid(True, alpha=0.3)
    plt.axis('equal')
    plt.title('Line Segment Intersection Visualization')
    plt.show()
```

### 3. Performance Optimization

```python
# Use numpy for vector operations
import numpy as np

def fast_orientation(p1, p2, p3):
    """Vectorized orientation test"""
    p1, p2, p3 = np.array(p1), np.array(p2), np.array(p3)
    return np.sign(np.cross(p2 - p1, p3 - p1))

# Batch processing
def batch_intersections(segments):
    """Process multiple segments efficiently"""
    # Convert to numpy arrays
    segs = np.array(segments)
    # Use vectorized operations
    # ... implementation
```

---

## Common Pitfalls and How to Avoid Them

### 1. Floating-Point Errors
**Problem**: `0.1 + 0.2 != 0.3` in floating-point
**Solution**: Use epsilon comparisons or exact arithmetic

### 2. Division by Zero
**Problem**: Parallel segments cause division by zero
**Solution**: Check denominator before division

### 3. Integer Overflow
**Problem**: Cross products can overflow with large coordinates
**Solution**: Use 64-bit integers or check ranges

### 4. Collinearity Handling
**Problem**: Forgetting to check if collinear points are on segment
**Solution**: Explicit `on_segment()` test after collinearity detection

### 5. Event Queue Ordering
**Problem**: Incorrect tie-breaking in sweep line
**Solution**: Define total ordering (x, then y, then event type)

### 6. Status Structure Comparison
**Problem**: Comparing segments at wrong x-coordinate
**Solution**: Always use current sweep line position

---

## Further Reading

### Books
1. **Computational Geometry: Algorithms and Applications** by de Berg et al.
   - Chapter 2: Line Segment Intersection
   - Definitive reference

2. **Introduction to Algorithms** (CLRS)
   - Chapter 33: Computational Geometry
   - Good introduction

3. **Geometric Algorithms and Combinatorial Optimization** by Grötschel et al.
   - Advanced topics

### Papers
1. **Bentley, J. L., & Ottmann, T. A. (1979)**
   - "Algorithms for Reporting and Counting Geometric Intersections"
   - *IEEE Transactions on Computers*
   - Original sweep line algorithm

2. **Preparata, F. P., & Shamos, M. I. (1985)**
   - *Computational Geometry: An Introduction*
   - Classic textbook

### Online Resources
1. **Competitive Programming 3** by Steven Halim
   - Chapter on Geometry
   - Many practice problems

2. **CGAL** (Computational Geometry Algorithms Library)
   - Production-quality implementations
   - https://www.cgal.org/

3. **LeetCode/Codeforces Geometry Problems**
   - Practice implementations

---

## Summary

### Key Takeaways

1. **Two Segments**: O(1) using orientation test or parametric method
2. **Many Segments**: O((n + k) log n) using sweep line algorithm
3. **Robustness**: Critical for practical implementations
4. **Applications**: Graphics, GIS, robotics, many more

### Mastery Checklist

- [ ] Implement orientation test from scratch
- [ ] Implement two-segment intersection (both methods)
- [ ] Handle all degeneracies (collinear, vertical, overlapping)
- [ ] Implement basic sweep line algorithm
- [ ] Optimize sweep line with proper data structures
- [ ] Write comprehensive test suite
- [ ] Solve 10+ practice problems
- [ ] Implement visualization for debugging
- [ ] Handle numerical robustness issues
- [ ] Apply to a real-world problem

### Next Steps

After mastering line segment intersection:
1. **Polygon intersection** and clipping
2. **Voronoi diagrams** and Delaunay triangulation
3. **3D geometry**: plane intersection, ray tracing
4. **Geometric data structures**: BSP trees, R-trees
5. **Motion planning** and configuration spaces

---

**Remember**: Line segment intersection is fundamental to computational geometry. Master it thoroughly—it's a building block for countless algorithms!
