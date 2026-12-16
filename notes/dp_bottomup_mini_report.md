# Bottom-Up DP (Tabulation) — 0/1 Knapsack

**File:** `src/dp_bottomup.cpp`  
**Function:** `Result01 dpBottomUp(const std::vector<Item>& items, int W, double timeLimit)`

## Main idea
The Bottom-Up Dynamic Programming (Tabulation) approach solves the 0/1 Knapsack Problem iteratively by filling a table of subproblem answers from the smallest cases to the largest. Each state `dp[i][w]` stores the maximum value achievable using the first `i` items with a knapsack capacity of `w`. Once the table is filled, the optimal value is `dp[n][W]`, and the selected items are recovered by backtracking through the table.

## How each algorithm works
1. **State definition:** `dp[i][w]` = maximum total value using items `1..i` with capacity `w`.
2. **Base cases:** `dp[0][w] = 0` for all `w`, and `dp[i][0] = 0` for all `i` (no items or no capacity gives value 0).
3. **Recurrence relation:**
dp[i][w] = max(
dp[i-1][w], // do not take item i
dp[i-1][w - weight[i]] + value[i] // take item i, if weight[i] <= w
)
4. **Table filling order:** We iterate `i` from `1` to `n` and `w` from `1` to `W` so that `dp[i-1][w]` and `dp[i-1][w - weight[i]]` are already computed.
5. **Reconstruction:** Starting from `(i = n, w = W)`, if `dp[i][w] != dp[i-1][w]`, then item `i` was taken; we add its ID and subtract its weight from `w`. Otherwise, it was not taken.
6. **Protection:** Before allocating the table, we check the memory limit using `long long` arithmetic and `tooBig(bytes)`. Inside the loops, we periodically check the time limit with `Deadline`.

## Pseudocode
function dpBottomUp(items, W, timeLimit):
n = length(items)
if n == 0 or W <= 0:
return {value: 0, selected: [], status: "OK"}

// Memory check before allocation
bytes = (n + 1) * (W + 1) * sizeof(long long)
if tooBig(bytes):
return {status: "OUT_OF_MEMORY"}

dp = 2D array (n+1) x (W+1) filled with 0
deadline = Deadline(timeLimit)

for i = 1 to n:
if i % 100 == 0 and deadline.expired():
return {status: "TIMEOUT"}
for w = 1 to W:
dp[i][w] = dp[i-1][w]
if items[i-1].weight <= w:
candidate = dp[i-1][w - items[i-1].weight] + items[i-1].value
if candidate > dp[i][w]:
dp[i][w] = candidate

selected = []
w = W
for i = n down to 1:
if dp[i][w] != dp[i-1][w]:
selected.push(items[i-1].id)
w = w - items[i-1].weight
reverse(selected)

return {value: dp[n][W], selected: selected, status: "OK"}

## Theoretical time complexity
- **O(n × W)**: the table has `(n + 1) × (W + 1)` cells, and each cell is computed in O(1). Backtracking takes O(n).

## Theoretical space complexity
- **O(n × W)** for the full 2D table of `long long` (needed to reconstruct the selected items), plus O(n) for the `selected` vector.
- *(Note: If only the optimal value were needed without reconstruction, space could be reduced to O(W).)*

## Correctness tests
Tested on the provided `n=10` benchmark (5 families, 1 repetition):

| Instance | Family | Value | Status | Valid |
|---|---|---|---|---|
| KB000001 | uncorrelated | 3310 | OK | YES |
| KB000101 | weakly_correlated | 3105 | OK | YES |
| KB000201 | strongly_correlated | 3112 | OK | YES |
| KB000301 | subset_sum | 1911 | OK | YES |
| KB000401 | inverse_strongly_correlated | 2130 | OK | YES |

The reported values match those of the iterative DFS (same optimal values on the n=10 instances).