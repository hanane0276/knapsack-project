# Mini-Report: Iterative Depth-First Search (Iterative DFS)

## 1. Main Idea

Iterative Depth-First Search solves the 0/1 Knapsack Problem by
exploring possible item selections using an explicit stack instead of
recursive function calls.

For each item, the algorithm considers two possible decisions:

-   **Take** the item, provided that adding its weight does not exceed
    the knapsack capacity.
-   **Skip** the item.

The algorithm explores these decisions in depth-first order. Whenever it
reaches a complete selection, it compares that selection's value with
the best value found so far and keeps the better solution.

## 2. How It Works

1.  Initialize an empty stack and insert the initial state. This state
    has no items decided yet, and its current weight and value are both
    zero.
2.  Initialize a current selection path, a best selection path, and the
    best value found so far.
3.  While the stack is not empty:
    -   Remove the state at the top of the stack.
    -   Restore the last item decision in the current path.
    -   If all items have been considered, compare the state's value
        with the best value. If it is better, save its value and
        selection path.
    -   Otherwise, create the **skip** state and add it to the stack.
    -   If the current item fits, also create the **take** state and add
        it to the stack.
4.  Because the stack follows the Last-In, First-Out (LIFO) rule, the
    take state is explored before the skip state when both are added.
5.  After the search finishes, return the best value and the IDs of the
    selected items.

The implementation also checks the time limit periodically. If the
deadline has expired, it returns a `TIMEOUT` status.

## 3. Pseudocode

``` text
ITERATIVE-DFS(items, W):
    n ← number of items
    bestValue ← 0
    path ← array of n zeros
    bestPath ← array of n zeros

    stack ← empty stack
    PUSH(stack, initial state (next = 0, weight = 0,
                               value = 0, took = 0))

    WHILE stack is not empty:
        state ← POP(stack)

        IF state.next > 0:
            path[state.next - 1] ← state.took

        IF state.next = n:
            IF state.value > bestValue:
                bestValue ← state.value
                bestPath ← copy of path
            CONTINUE

        i ← state.next

        PUSH(stack, state for skipping item i)

        IF state.weight + items[i].weight ≤ W:
            PUSH(stack, state for taking item i)

    selectedItems ← IDs of items whose bestPath entry is 1
    RETURN bestValue, selectedItems
```

## 4. Theoretical Complexity Analysis

### Time Complexity: O(2\^n)

For each item, the algorithm can make two decisions: take it or skip it.
In the worst case, when the capacity does not prevent any item from
being taken, the search explores all possible combinations.

With (n) items, there are (2\^n) possible selections. Therefore, the
worst-case time complexity is:

\[ O(2\^n) \]

### Space Complexity: O(n)

The algorithm stores the current path and the best path, each containing
at most (n) entries.

It also uses an explicit stack. Since the search is depth-first, at most
one pending alternative state is retained for each level of the search,
so the stack contains at most a number of states proportional to (n).

Therefore, the auxiliary space complexity is:

\[ O(n) \]
