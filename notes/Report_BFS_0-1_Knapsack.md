# Mini-Report: Breadth-First Search (BFS)

**Problem:** 0/1 Knapsack  |  **Method:** exhaustive search  |  **Source file:** `src/bfs.cpp`  |  **Function:** `bfs`

## 1. Main Idea

Breadth-First Search (BFS) solves the 0/1 Knapsack Problem by exploring the possible item selections level by level, using a **FIFO queue**.

For each item, the algorithm considers two decisions:

- **Include** the item completely, if its weight fits in the remaining capacity.
- **Exclude** the item.

Each node represents a partial solution. BFS explores all nodes at one decision level before moving to the next. It keeps the best feasible value found during the search. If the queue becomes empty, the returned solution is optimal because every feasible include/exclude combination has been considered.

## 2. Data Structures

| Name | Role |
|---|---|
| `Node` | Stores `level`, current `weight`, current `value`, and the selected item IDs. |
| `queue` | FIFO queue containing partial solutions waiting to be explored. |
| `bestValue` | Highest feasible value found so far; initially 0. |
| `bestSelection` | Item IDs belonging to the best solution found so far. |
| `timeLimit` | Maximum allowed execution time. |
| `tooBig()` | Shared helper used to check whether adding states would exceed the memory limit. |

## 3. How It Works

1. Create the root node with level 0, weight 0, value 0, and an empty selection. Insert it into the queue.
2. While the queue is not empty, check the time and memory limits, then remove the oldest node.
3. If the node's value is greater than `bestValue`, save its value and selected items.
4. If unprocessed items remain, generate an **exclude** child for the current item.
5. Generate an **include** child only if adding the current item's weight does not exceed capacity `W`.
6. Insert the children at the rear of the queue. FIFO order makes the search proceed level by level.
7. When the queue is empty, return the best solution with status `OK`. If a limit is reached, return the best solution found with the corresponding status.

## 4. Pseudocode

```text
Function F-BFS (values, weights: array of [] integer, n, W: integer, timeLimit: real): Result01;
Var Q: queue of Node; node: Node; i: integer; best_value: integer;
    best_selection: array of [] integer;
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
        Enqueue (Q, Node (i+1, node.weight+weights[i],
                           node.value+values[i], node.selected+{i})); // INCLUDE
      EndIf;
    EndIf;
  Done;

  return (best_value, best_selection, OK);
End;
```

## 5. Theoretical Complexity Analysis

Let `n` be the number of items.

### Time complexity

The decision tree contains at most \(2^{n+1}-1\) nodes, so there are \(O(2^n)\) state expansions. In this implementation, a node may copy a selected-item list containing up to `n` IDs. Therefore, the implementation-level worst-case time bound is **\(O(n \cdot 2^n)\)**.

### Space complexity

The queue can contain \(O(2^n)\) nodes in the worst case. Each node may store up to `n` selected IDs. Therefore, the implementation-level auxiliary-space bound is **\(O(n \cdot 2^n)\)**. If only the number of queue states is counted, the bound is \(O(2^n)\).

## 6. Quick-Test Results

The BFS executable was compiled with `g++` and run through the shared benchmark runner on 10 instances with `n = 10`.

- All 10 instances completed with status `OK`.
- All 10 returned solutions passed the runner's validity checks.
- Measured execution times ranged from **0.0048 ms to 0.6733 ms**.
- The runner reported memory usage between **5300 KB and 5376 KB**.

These are quick-test measurements, not full benchmark results. Larger instances may require substantially more time and memory because BFS has exponential growth.

## 7. Output and Conclusion

The function returns a `Result01` containing the best total value, the selected item IDs, and a status (`OK`, `TIMEOUT`, or `OUT_OF_MEMORY`).

BFS is an exact method for 0/1 Knapsack when it finishes normally. Its main disadvantage is its exponential time and memory consumption, which can make it unsuitable for large instances.
