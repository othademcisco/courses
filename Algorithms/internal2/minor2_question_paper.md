## You are expert in creating the answer paper based on the questions from Algorithms Minor2 exam

### Question 1
Given the Directed Graph G with 7 vertices and 14 edges
The edges in the G are represented in the form of (source, destination, weight) 
(s, A, 9), (s, B, 7), (s, E, 8), (A, B, 3), (A, C, 4), (A, D, 5), (A, E, 5), (B, E, 3), (B, t, 8), (C, B, 6), (D, t, 9), (E, C, 4), (E, D, 7)
Find the Max-(s,t)-flow in the Directed Graph G

### Question 2
Write and explain a sub-quadratic time algorithm to find the length of a Longest Increasing Subsequence (LIS) in a given sequence of n positive integers

### Question 3
Write and analyze a randomized algorithm to find the Min-CUT of a given undirected unwwighted simple graph with n vertices

### Question 4
Considering repeated attempts of theft and robberyin museums, the authority decides to deploy laser sensors for movement detection in the hallways. Assuming the hallways are mostly straight, the floor plan is modeled by a graph where each vertex represents an intersection of hallways and each edge represents a straight hallway segment.

A sensor can be installed at any vertex, and each sensor can emit any number of laser beams, each beam travelling along a straight line. A sensor placed at an intersection detects movement along every hallway adjacent to it.

To reduce installation cost, the museum seeks to minimize the number of sensors required such that every hallway is detected by at least one sensor.

Justify if the problem becomes NP-Hard in general graphs. 

### Question 5
Consider the following divide and conquer idea to find a maximum bipratite matching of a given bipartite graph G = (MUW, E). Here, M and W are the two parttions of the graph with |M|=|W|=n.

We start by dividing both M and W into two halves, each containing n/2 vertices. So, now we have four partitions of the vertex set, namely M1, W1, M2, W2. Each of them has lower bound n/2 of lower bound n/2+1 (if n is odd) vertices. We solve the problem recursively for all the four tuples (M1, W1), (M1, W2), (M2, W1) and (M2, W2). We conquer with the best two tuples with the maximum number of matches and return the solutions. 
Check and explain if the idea can be extended to a formal algorithm or not.

Prepare the solution markdown file in detail by using the required background algorithms, deriving time complexities, algorithms tracing, providing the reductions, writing the mathematical equations, illustrating with the examples and references to study further.
