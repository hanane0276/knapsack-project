# Knapsack Problem - Implementation and Experimental Performance Analysis

Project for **Advanced Algorithms and Complexity** (SOFT.ENG-ING3), Computer Science Faculty, USTHB Bab-Ezzouar, 2026/2027.

## Team

| Member | Name | Algorithms | Extra task |
|---|---|---|---|
| Member 1 | _name_ | Recursive DFS, Top-Down DP | Shared format, verification against the reference solutions |
| Member 2 | _name_ | Iterative DFS, Lowest Weight First | Benchmark runner, memory measurement |
| Member 3 | _name_ | BFS, Highest Value First | - |
| Member 4 | _name_ | Bottom-Up DP, Highest Ratio First | Result tables and graphs |

## About the project

We implement and compare algorithms for two variants of the Knapsack Problem, then analyze how theoretical complexity relates to measured performance.

- **0/1 Knapsack:** each item is taken whole or not at all.
  - Exhaustive search: Recursive DFS, Iterative DFS, BFS
  - Dynamic programming: Top-Down (memoization), Bottom-Up (tabulation)
- **Fractional Knapsack:** items can be divided. Three greedy strategies:
  - Highest value first
  - Lowest weight first
  - Highest value-to-weight ratio first

Every algorithm returns the best value and the solution (selected item IDs for 0/1; item IDs and fractions for Fractional).

## Repository structure

```
include/knapsack.h   Shared item structure, result structures and function declarations
src/                 One file per algorithm (no main) + runner.cpp (the only main)
data/datasets/       Benchmark instances provided by the professor
data/reference/      Reference solutions
results/             One result file per algorithm (8 in total)
graphs/              Python script and generated graphs
notes/               Each member's notes: idea, pseudocode, complexity
report/              LaTeX source of the technical report
Makefile             Build instructions
```

## Run

The runner executes **one algorithm** on all instances of one benchmark size and prints one result line per instance.

```
./runner <algorithm> <instances_file> <items_file>
```

Example:

```
./runner bfs data/datasets/instances_n0010.csv data/datasets/items_n0010.csv > results/bfs_results.txt
```

Algorithm names: `recursive_dfs`, `iterative_dfs`, `bfs`, `dp_topdown`, `dp_bottomup`, `greedy_value`, `greedy_weight`, `greedy_ratio`.

_(The exact arguments are defined in `src/runner.cpp`; update this section if they change.)_

## Data format

Each benchmark size has two CSV files:

- `instances_nXXXX.csv`: `instance_id, family, n, replicate, capacity`
- `items_nXXXX.csv`: `instance_id, item_index, weight, profit`

Item indices start at **1**. The items of one instance appear consecutively in the items file.

## Result format

One line per instance, same format for every algorithm:

```
instance | n | W | time_ms | value | selected_items | status
```

`status` is `OK`, `TIMEOUT` or `OUT_OF_MEMORY`. A timed-out instance has no execution time; times are never estimated. Execution times are averaged over several runs, on the same machine and under the same conditions.

## Conventions

- All code is C++17.
- Item IDs start at 1 everywhere.
- Weights, values and capacity are `int`; total values are `long long`.
- Greedy ties are broken by the smaller item ID.
- Every algorithm follows the declarations in `include/knapsack.h`.

## Workflow

- Each member works on a separate branch and merges into `main` with a pull request once the code compiles and passes its tests.
- Large dataset files are not committed (see `.gitignore`).