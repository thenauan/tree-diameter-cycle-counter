> 🇧🇷 **Português:** [Leia este README em Português](README.pt-BR.md)

# Tree Diameter & Maximum Cycle Counter (TP1 - Na Tora)

Practical Assignment 1 developed for the **Algorithms I** course at the Department of Computer Science, **Federal University of Minas Gerais (DCC/UFMG)**.

---

## 📌 Project Overview

The campus is modeled as a **tree** with $N$ vertices (buildings) and $N - 1$ bidirectional edges (official paths), ensuring a unique simple path between any pair of vertices.

Adding exactly one new edge between two existing buildings creates a unique simple cycle whose length (number of buildings/edges in the cycle) equals the tree distance between those two vertices plus $1$. The program computes:

1. **Length of the longest possible cycle** ($\text{diameter} + 1$).
2. **Number of distinct ways** to choose the pair of buildings to connect in order to form a cycle of maximum length.

---

## 🏗️ Strategy & Implementation Decisions

The solution exploits structural properties of **tree diameter and tree centers** using only **Breadth-First Search (BFS)**:

1. **Two-BFS Diameter Computation (`bfs`):**
   - Runs a first BFS from an arbitrary vertex (`0`) to locate one endpoint of the diameter (`pontaA`).
   - Runs a second BFS from `pontaA` to find the opposite endpoint (`pontaB`), obtaining the diameter length $D$ and the predecessor array (`pai`) to reconstruct the diametral path.
   - The longest cycle length is directly $D + 1$.

2. **Counting Diametral Pairs via Tree Center(s) (`conta_folhas_na_ponta`):**
   - **Odd diameter ($D = 2r + 1$):** the tree has **two adjacent centers** (`centro1` and `centro2`). Every path of length $D$ crosses the edge between them, connecting a vertex at distance $r$ from `centro1` (on its side) to a vertex at distance $r$ from `centro2` (on the opposite side). The number of pairs is the product $c_1 \cdot c_2$.
   - **Even diameter ($D = 2r$):** the tree has a **single center** (`centro`). Every path of length $D$ connects two vertices at distance $r$ from the center belonging to distinct subtrees attached to `centro`. If $c_i$ is the number of nodes at that depth in the $i$-th subtree, the total number of pairs is:

$$\frac{\left(\sum_i c_i\right)^2 - \sum_i c_i^2}{2}$$

3. **I/O and Data Types:**
   - Uses `scanf`/`printf` to handle up to $N \le 10^6$ vertices well within the 2-second time limit.
   - Uses 64-bit integers (`long long`) for the pair count, avoiding overflow on trees with many diametral endpoints (such as star graphs).

---

## ⏱️ Complexity Analysis

* **Time:** $O(N)$, performing two full BFS traversals and one partitioned traversal from the center(s), visiting each vertex and edge a constant number of times.
* **Space:** $O(N)$, for the adjacency list and auxiliary distance, predecessor, and BFS queue structures.

---

## 🚀 Build & Run

```bash
# Compile with g++ (C++17)
g++ -O2 -std=c++17 tp1.cpp -o tp1

# Or via Makefile
make

# Run with standard input redirection
./tp1 < input.txt
```

### Example

**Input:**
```text
5
1 2
2 3
1 4
1 5
```

**Output:**
```text
4
2
```
