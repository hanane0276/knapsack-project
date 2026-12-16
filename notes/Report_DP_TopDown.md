# Top-Down Dynamic Programming (Memoization)

## 1. Main Idea

Top-Down Dynamic Programming solves the 0/1 Knapsack Problem with the
same recursive idea as Recursive DFS, but with one important change: it
remembers its answers.

The recursive search keeps meeting the same situation again and again,
for example "I am at item 5 and I have 120 units of capacity left". The
plain recursive search recomputes the answer every time. Here, the first
time we solve a situation we write the answer in a table (the memo
table), and every later time we just read it. This is called
memoization, and it avoids a huge amount of repeated work.

## 2. How It Works

We describe each situation by two numbers, and we define:

-   **State:** `dp(i, c)` is the best value we can get using the items
    from position `i` to the end, when the remaining capacity is `c`.
-   **Base case:** `dp(n, c) = 0`, because with no item left there is
    nothing more to gain.
-   **Recurrence:** if item `i` is too heavy for the capacity `c`, then
    `dp(i, c) = dp(i + 1, c)`. Otherwise we pick the better of the two
    choices:
    `dp(i, c) = max( dp(i + 1, c), value[i] + dp(i + 1, c - weight[i]) )`.
    The first term is skipping the item and the second is taking it.

The steps are:

1.  Compute the size of the memo table, which has (n + 1) × (W + 1)
    cells. If it is too big for the memory limit, stop and return the
    status `OUT_OF_MEMORY`.
2.  Create the table and fill every cell with -1, which means "not
    computed yet".
3.  Call `dp(0, W)`. In each call:
    -   If there is no item left, return 0.
    -   If the cell for this state already holds an answer, return it
        without any further work.
    -   Otherwise compute the answer from the recurrence, write it in the
        cell, and return it.
4.  The result of `dp(0, W)` is the best value. If the time limit expired
    during the search, return the status `TIMEOUT` instead.
5.  To find which items were chosen, walk through the items from the first
    to the last with the capacity `c` starting at `W`. If `dp(i, c)` is
    different from `dp(i + 1, c)`, then item `i` was taken: save its ID
    and reduce `c` by its weight.
6.  Return the best value and the IDs of the chosen items.

The time limit is checked from time to time while the table is being
filled.

## 3. Pseudocode

``` text
TOP-DOWN-DP(items, W):
    n ← number of items

    IF (n + 1) × (W + 1) cells do not fit in the memory limit:
        RETURN OUT_OF_MEMORY

    memo ← table of size (n + 1) × (W + 1) filled with -1

    answer ← SOLVE(0, W)
    IF the time limit expired:
        RETURN TIMEOUT

    selected ← empty list
    c ← W
    FOR i FROM 0 TO n - 1:
        IF SOLVE(i, c) ≠ SOLVE(i + 1, c):         // item i was taken
            APPEND(selected, id[i])
            c ← c - weight[i]

    RETURN answer, selected

SOLVE(i, c):
    IF i = n:
        RETURN 0

    IF memo[i][c] ≠ -1:
        RETURN memo[i][c]                          // already computed

    best ← SOLVE(i + 1, c)                         // skip item i

    IF weight[i] ≤ c:                              // take item i
        best ← MAX(best, value[i] + SOLVE(i + 1, c - weight[i]))

    memo[i][c] ← best
    RETURN best
```

## 4. Theoretical Complexity Analysis

### Time Complexity: O(n × W)

There are at most (n + 1) × (W + 1) different states `dp(i, c)`. Thanks
to the memo table, each state is computed only once, and computing it
takes constant time, because it only compares two values that are either
already in the table or computed once by a recursive call. Reading an
answer that is already stored is also constant time.

So the worst-case running time is:

\[ O(n \times W) \]

This is much better than the O(2^n) of the exhaustive search, but it
depends on the value of the capacity W. When W is very large, the table
becomes very large too.

### Space Complexity: O(n × W)

The memo table has (n + 1) × (W + 1) cells, and this is the main memory
cost. The recursion also uses the call stack, which goes at most n + 1
levels deep, and the list of chosen items holds at most n IDs. Both are
small compared with the table.

Altogether, the memory needed is:

\[ O(n \times W) \]
