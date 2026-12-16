# Mini-Report: Iterative Depth-First Search (Iterative DFS)

**Problem:** 0/1 Knapsack  |  **Method:** exhaustive search  |  **Source file:** `src/iterative_dfs.cpp`  |  **Function:** `iterativeDFS`

## 1. Main Idea

Iterative DFS solves the 0/1 Knapsack Problem by exploring all possible selections of items with an **explicit stack** instead of recursive function calls.

For each item, in the order of the input list, the algorithm has two possible decisions:

- **Take** the item, only if its weight still fits in the remaining capacity.
- **Skip** the item.

Every sequence of decisions is a path in a binary decision tree of depth $n$. A complete path (all items decided) is a candidate solution. The algorithm visits the paths in depth-first order, compares the value of each complete selection with the best value found so far, and keeps the better one. It is the same search tree as recursive DFS; only the way of remembering "where we are" changes: our own stack replaces the call stack.

## 2. Data Structures

| Name | Type | Role |
|---|---|---|
| `State` | struct: `next`, `weight`, `value`, `took` | One waiting state of the search: the next item to decide, the weight and value in the bag so far, and the last decision (1 = taken, 0 = skipped). It plays the role of one recursive call. |
| `stack` | `vector<State>` used as LIFO (`push_back` / `pop_back`) | Explicit stack of waiting states; replaces the recursion. |
| `path` | `vector<int>` of $n$ entries | `path[k] = 1` if item $k$ is taken on the path being explored now. |
| `bestPath` | `vector<int>` of $n$ entries | Copy of `path` for the best solution found so far. |
| `bestValue` | `long long` | Best value found so far (starts at 0: taking nothing is a valid solution). |
| `Deadline` | helper from `knapsack.h` | Time limit, checked every 100,000 states; on expiry the status is `TIMEOUT`. |

## 3. How It Works

1. Create an empty stack and push the initial state: no item decided, empty bag (`next = 0`, `weight = 0`, `value = 0`).
2. Initialize `path` and `bestPath` with zeros and `bestValue` with 0.
3. While the stack is not empty:
    - Check the time limit from time to time; if it has expired, stop with the status `TIMEOUT`.
    - Pop the state on top of the stack.
    - Record its last decision in `path[next - 1]`.
    - If `next = n`, all items are decided: this is a complete solution. If its value is better than `bestValue`, save the value and copy `path` into `bestPath`.
    - Otherwise push the **skip** state; then, if the item fits, push the **take** state.
4. The stack follows the Last-In First-Out rule, so the state pushed last (take) is explored first: the search goes deep before it goes wide.
5. When the stack is empty, return `bestValue` and the IDs of the items whose `bestPath` entry is 1.

**Why one shared `path` array is enough.** When a waiting sibling state is popped, the decisions for all the items before it are still correct in `path`, because only deeper entries were overwritten while exploring the other branch. So the state does not need to carry its own list of chosen items, and the memory stays linear.

## 4. Pseudocode

```text
Function F-IDFS (values, weights: array of [] integer, n, W: integer, timeLimit: real): Result01;
Var S: stack of State; s: State; i: integer; best_value: integer;
    path, best_path: array of [] integer;
Begin
  For i ← 0 to n-1 Do
    path[i] ← 0;
    best_path[i] ← 0;
  Done;
  best_value ← 0;
  S ← Empty_stack ();
  Push (S, State (next=0, weight=0, value=0, took=0));
  While not Is_empty (S) Do
    If Time_expired (timeLimit) Then
      return (best_value, empty, TIMEOUT);
    EndIf;
    s ← Pop (S);
    If s.next > 0 Then
      path[s.next - 1] ← s.took;
    EndIf;
    If s.next = n Then
      If s.value > best_value Then
        best_value ← s.value;
        best_path ← path;                  // copy of the n entries
      EndIf;
    Else
      i ← s.next;
      Push (S, State (i+1, s.weight, s.value, 0));                                      // SKIP item i
      If s.weight + weights[i] <= W Then
        Push (S, State (i+1, s.weight+weights[i], s.value+values[i], 1));               // TAKE item i
      EndIf;
    EndIf;
  Done;
  return (best_value, {ID of item i : best_path[i] = 1}, OK);
End;
T(n) = O(2^n)
```

*Notation:* ← is assignment; `State (next, weight, value, took)` is the waiting state described in Section 2; `Time_expired` compares the clock with the deadline (checked every 100,000 iterations in the code).

## 5. Worked Example

Two items: item 1 has weight 2 and value 3; item 2 has weight 3 and value 20. Capacity $W = 4$. Each state is written as (`next`, `weight`, `value`, `took`).

| Step | State popped | What happens | Stack after (top on the right) |
|---|---|---|---|
| 1 | (0, 0, 0, –) | Push skip (1,0,0,0); item 1 fits, push take (1,2,3,1) | (1,0,0,0), (1,2,3,1) |
| 2 | (1, 2, 3, 1) | `path[0]=1`. Item 2 does not fit (2+3 > 4): push only skip (2,2,3,0) | (1,0,0,0), (2,2,3,0) |
| 3 | (2, 2, 3, 0) | `path[1]=0`. Complete solution, value 3 > 0: best = 3, path [1,0] | (1,0,0,0) |
| 4 | (1, 0, 0, 0) | `path[0]=0`. Push skip (2,0,0,0); item 2 fits, push take (2,3,20,1) | (2,0,0,0), (2,3,20,1) |
| 5 | (2, 3, 20, 1) | `path[1]=1`. Complete solution, value 20 > 3: best = 20, path [0,1] | (2,0,0,0) |
| 6 | (2, 0, 0, 0) | `path[1]=0`. Complete solution, value 0: not better | empty |

Result: value 20 with item 2 selected.

## 6. Theoretical Complexity Analysis

### Time complexity: $O(2^n)$

Each item gives two decisions (skip, take), so the decision tree has up to $2^{n+1} - 1$ states. In the worst case the capacity never blocks the "take" branch (large capacity), and the algorithm visits all of them. Each state is processed in constant time; copying `path` into `bestPath` costs $O(n)$ but happens only when a better solution is found. Hence the worst-case time is $O(2^n)$. The capacity only prunes "take" branches that do not fit; no other pruning is used, so the algorithm is exact but becomes impractical as $n$ grows.

### Space complexity: $O(n)$

- `path` and `bestPath` hold $n$ entries each.
- The stack: the search is depth-first, so each level leaves at most one waiting sibling. The stack therefore never holds more than $n + 1$ states, each of constant size.

The auxiliary space is $O(n)$, in contrast with BFS, whose queue can hold up to $2^n$ states.

### Comparison with recursive DFS

The two versions explore the same tree, so they have the same time and space complexity. Their measured times can differ because of constant factors: the recursive version pays one function call per node and uses the program's call stack (limited in size), while the iterative version pushes and pops on a vector in the heap.

## 7. Correctness Tests

| Test | Expected | Observed |
|---|---|---|
| 2 items (3,20 / weights 2,3), $W=4$ | value 20, item 2 | value 20, item 2 |
| 4 items, weights 2,3,4,5, values 3,20,5,14, $W=10$ | value 37, items 1, 2, 4 | value 37, items 1, 2, 4 |
| 3 items, weights 10,20,30, values 60,100,120, $W=50$ | value 220 (items 2, 3) | value 220 (items 2, 3) |
| 20,000 random small instances (0–16 items) compared with an exact dynamic-programming solver | same optimal value, valid items | 0 differences |
| 3,000 benchmark-like instances (10–22 items, weights up to 1000, the ten kinds of data of the benchmark) compared with an exact solver | same optimal value, valid items | 0 differences |
| 60 items with a 0.3 s time limit | status `TIMEOUT` | `TIMEOUT` after 0.30 s |

On the benchmark, the shared runner also checks every returned solution: the selected items must be distinct, fit in the capacity and add up to the reported value (column `valid`).

## 8. Output

The function returns a `Result01`: the best total value, the list of the IDs of the selected items, and a status (`OK` or `TIMEOUT`). Item IDs start at 1, as in the benchmark files.

## 9. To Add After the Official Runs

The measured results (execution time per instance, memory `heap_kb`, largest size solved within the time limit) come from `results/iterative_dfs_results.txt`. From the theory, the time should roughly double with each additional item, and the memory should grow only linearly with $n$.