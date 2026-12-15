# Breadth-First Search (BFS)

**0/1 KNAPSACK PROBLEM**

---

Programming language: C++17  |  Build environment: g++ on Windows

**01 | SCOPE AND INTEGRATION**

## Responsibilities and Project Context

*This section documents the algorithm implemented in this report and how it connects to the shared benchmark framework.*

### 1.1 Project objective

The team project studies algorithmic approaches to the Knapsack Problem and compares their correctness and experimental performance. The problem is to select items under a capacity constraint while maximizing the total profit (value). The project includes both the 0/1 variant and the Fractional variant, which have different decision rules.

### 1.2 Assigned responsibilities

| Algorithm | Problem variant | Decision rule | Source file |
|---|---|---|---|
| Breadth-First Search (BFS) | 0/1 Knapsack | Take an item completely or leave it. | src/bfs.cpp |

### 1.3 Shared software interface

The source file includes the shared header runner_common.h. It keeps the exact function signature declared in include/knapsack.h and provides a small main() that delegates execution to the common runner.

```
// 0/1 runner
int main(int argc, char* argv[]) {
    return runAlgorithm01(bfs, "bfs", argc, argv);
}
```

The shared runner loads the CSV instances, measures execution time and memory, repeats runs according to its settings, and validates returned solutions. The algorithm implementation therefore focuses on solving the assigned problem while respecting the agreed interface.

### 1.4 Input and output conventions

- Each item contains an identifier, a weight, and a value. The item identifier is preserved in the 0/1 selected-item list.
- BFS returns a Result01 containing the total value, selected item IDs, and a status string.
- The status field reports whether execution completed normally or encountered a condition such as a time or memory limit.

The implementation was compiled as a separate executable, matching the repository Makefile design. This avoids changing the team's shared runner or the other members' source files.

**02 | ALGORITHM IMPLEMENTATION**

## Breadth-First Search for 0/1 Knapsack

*BFS explores candidate solutions level by level using a FIFO queue.*

### 2.1 Problem definition

Given n items, item i has weight wᵢ and value vᵢ. The knapsack capacity is W. In the 0/1 variant, each item can be selected at most once and only in its entirety. The objective is to maximize Σvᵢxᵢ subject to Σwᵢxᵢ ≤ W, where xᵢ ∈ {0,1}.

### 2.2 Search-state representation

Each BFS node represents a partial decision after processing a prefix of the item list. It stores: (1) level, the index of the next item; (2) weight, the accumulated weight; (3) value, the accumulated value; and (4) selected, the IDs of items included so far.

| Node field | Meaning |
|---|---|
| level | Number of items whose include/exclude decision has been processed. |
| weight | Total weight of selected items so far. |
| value | Total value of selected items so far. |
| selected | Identifiers of selected items, used to reconstruct the solution. |

### 2.3 Expansion strategy

The queue starts with an empty root node. For each dequeued node, the algorithm generates an exclude-child (skip the current item) and, when the capacity allows, an include-child (take the current item). The algorithm updates the best feasible solution whenever a node with a larger value is encountered. Since items are processed in order, a node at level k has made decisions for the first k items.

```
Function F-BFS (values, weights: array of [] integer, n, W: integer, timeLimit: real): Result01;
Var Q: queue of Node; node: Node; i: integer; best_value: integer; best_selection: array of [] integer;
Begin
  Q ← Empty_queue ();
  Enqueue (Q, Node (level=0, weight=0, value=0, selected=empty));
  best_value ← 0;
  best_selection ← empty;
  While not Is_empty (Q) Do
    If Time_expired (timeLimit) Then
      return (best_value, best_selection, TIMEOUT);
    EndIf;
    If Too_big (Q) Then
      return (best_value, best_selection, OUT_OF_MEMORY);
    EndIf;
    node ← Dequeue (Q);
    If node.value > best_value Then
      best_value ← node.value;
      best_selection ← node.selected;
    EndIf;
    If node.level < n Then
      i ← node.level;
      Enqueue (Q, Node (i+1, node.weight, node.value, node.selected)); // EXCLUDE
      If node.weight + weights[i] <= W Then
        Enqueue (Q, Node (i+1, node.weight+weights[i], node.value+values[i], node.selected+{i})); // INCLUDE
      EndIf;
    EndIf;
  Done;
  return (best_value, best_selection, OK);
End;
```

*Pseudocode notation: ← denotes assignment, and Function/Var/Begin/End delimit the procedure. Node(level, weight, value, selected) is the search state described in Section 2.2.*

### 2.4 Limits and correctness validation

The implementation checks the elapsed time against the supplied timeLimit. Before adding new queue states, it checks the estimated memory usage through the shared tooBig() helper and returns OUT_OF_MEMORY if the configured limit would be exceeded. The benchmark runner independently checks that selected IDs are valid and unique, that the total weight does not exceed W, and that the reported value matches the selected items.

BFS is an exact exhaustive search when it finishes normally: every feasible include/exclude combination is represented by a path in the search tree. The implementation does not use branch-and-bound pruning, so the search can become expensive as n grows.

**03 | EXPERIMENTAL RESULTS AND CONCLUSION**

## BFS: Compilation, Quick-Test Results and Summary

*The following measurements are copied from the successful local run of bin/bfs.exe.*

### 3.1 Build and execution

```
g++ -O2 -std=c++17 -Wall src/bfs.cpp -o bin/bfs.exe -static
.\bin\bfs.exe
```

The executable started successfully and used the runner's quick-test defaults: 10 seconds time limit, one repetition, one instance per family, and a 2048 MB memory limit.

### 3.2 Results for the ten n = 10 instances

| Family | W | Value | Time (ms) | Status | Valid |
|---|---|---|---|---|---|
| Uncorrelated | 2382 | 3310 | 0.0978 | OK | YES |
| Weakly correlated | 3220 | 3105 | 0.2117 | OK | YES |
| Strongly correlated | 2320 | 3112 | 0.2428 | OK | YES |
| Subset sum | 1911 | 1911 | 0.1655 | OK | YES |
| Inverse strongly correlated | 2537 | 2130 | 0.2054 | OK | YES |
| Almost equal weights | 2986 | 3712 | 0.2017 | OK | YES |
| Multiple optima | 240 | 2890 | 0.2413 | OK | YES |
| Greedy trap | 996 | 996 | 0.0074 | OK | YES |
| Small capacity | 288 | 1288 | 0.0048 | OK | YES |
| Large capacity | 6363 | 4756 | 0.6733 | OK | YES |

### 3.3 Interpretation

- All 10 tested instances finished with status OK.
- All 10 returned solutions were accepted by the runner's validation (valid = YES).
- The measured execution times ranged from 0.0048 ms to 0.6733 ms for these small instances.
- The runner reported memory values between 5300 KB and 5376 KB in the displayed output.

These results confirm that the BFS implementation is integrated correctly and returns valid solutions for the quick-test set. They do not establish performance for large n: BFS explores an exponential search space, and larger instances must be benchmarked separately under the team's agreed settings.

### 3.4 Complexity

| Measure | Complexity / explanation |
|---|---|
| Time | O(2ⁿ) node expansions in the worst case; each state creates up to two children. |
| Queue space | Can grow exponentially; up to O(2ⁿ) queued states in a broad level. |
| Stored selections | Each node carries a selected-ID vector of up to O(n) entries; this can increase practical memory toward O(n·2ⁿ). |

### 3.5 Final contribution

BFS was implemented and integrated in the team's C++17 repository as src/bfs.cpp. The program compiled successfully with g++, ran through the shared benchmark runner, and passed all 10 quick-test validity checks.

The changes were committed and pushed to the team's GitHub main branch (commit f318c91). The quick-test results provide an initial correctness and integration check. Before the final project report is submitted, the team should run the full benchmark configuration on the required dataset sizes, preserve the generated result files, and use those complete measurements for performance graphs and conclusions.

### 3.6 Reproducibility note

The reported values are the observed output from the local quick tests, not theoretical estimates. Timing measurements are environment-dependent and may vary between runs. The test configuration should always be stated when comparing results.

Repository: <https://github.com/hanane0276/knapsack-project>
