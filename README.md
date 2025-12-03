# Necklace Optimization Problem (5D Memoization)

This project solves the "Necklace and Precious Stones" longest-path optimization problem using **Dynamic Programming** and **Mutual Recursion**.

## The Logic

The problem models a necklace as a path in a Directed Acyclic Graph (DAG) where nodes are stones and edges are valid transition rules.

### Transition Rules
- **Sapphire (Z):** $\to$ Z or R
- **Ruby (R):** $\to$ S or T
- **Topaz (T):** $\to$ Z or R
- **Emerald (S):** $\to$ S or T

### Implementation Details ("Antirez Style")
To handle the state space efficiently in C, this implementation uses **Linearized Multidimensional Memory** rather than complex hash maps or pointer-chasing.

1.  **5D State Space:** The memoization key is `(Type, Count_Z, Count_R, Count_T, Count_S)`. The `Type` dimension is critical to distinguish context (e.g., entering a state via a Ruby vs. a Topaz).
2.  **Flat Memory Allocation:** A single `malloc` block is allocated based on the exact input size.
3.  **Macro Math:** A preprocessor macro `MEMO(...)` handles the 5-dimensional stride arithmetic to map coordinates to a flat index in $O(1)$ time.

## Compiling

Use the provided Makefile:

```bash
make
