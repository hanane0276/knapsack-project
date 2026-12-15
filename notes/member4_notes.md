# Member 4 — Technical Notes

**Algorithms:**
1. Bottom-Up DP (Tabulation) — 0/1 Knapsack (`src/dp_bottomup.cpp`)
2. Highest Value-to-Weight Ratio First — Fractional Knapsack (`src/greedy_ratio.cpp`)

**Extra task:** Result tables and graphs

---

## 1. Bottom-Up Dynamic Programming (Tabulation) — 0/1 Knapsack

### General idea
We build a table `dp[i][w]` bottom-up, where `dp[i][w]` is the maximum value achievable using the first `i` items with a knapsack capacity of `w`. We fill the table for `i = 1..n` and `w = 1..W`. At the end, `dp[n][W]` is the optimal value. To recover the selected items, we backtrack from `(n, W)` to `(0, 0)`.

### State definition
- `dp[i][w]` = maximum total value using items `1..i` with capacity `w`.

### Recurrence relation
dp[i][w] = max(
dp[i-1][w], // do not take item i
dp[i-1][w - weight[i]] + value[i] // take item i, if weight[i] <= w
)

### Base cases
- `dp[0][w] = 0` for all `w` (no items → no value)
- `dp[i][0] = 0` for all `i` (no capacity → no value)

### Data structures
- A 2D table `dp` of size `(n+1) × (W+1)` of `long long`.
- A `std::vector<int>` for the selected item IDs (reconstructed by backtracking).
- `Deadline` to check the time limit periodically (every 100 rows).
- Memory check before allocation: `(n+1)*(W+1)*sizeof(long long)` compared with `memoryLimitBytes()`.

### Pseudocode
function dpBottomUp(items, W, timeLimit):
n = length(items)
if n == 0 or W <= 0:
return {value: 0, selected: [], status: "OK"}

// Memory check before allocation
bytes = (n + 1) * (W + 1) * sizeof(long long)
if tooBig(bytes):
return {status: "OUT_OF_MEMORY"}

// Initialise table with zeros (base cases)
dp = 2D array (n+1) x (W+1) filled with 0
deadline = Deadline(timeLimit)

// Fill the table bottom-up
for i = 1 to n:
if i % 100 == 0 and deadline.expired():
return {status: "TIMEOUT"}
for w = 1 to W:
dp[i][w] = dp[i-1][w] // option 1: skip item i
if items[i-1].weight <= w: // option 2: take item i
candidate = dp[i-1][w - items[i-1].weight] + items[i-1].value
if candidate > dp[i][w]:
dp[i][w] = candidate

// Reconstruct the selected items by backtracking
selected = []
w = W
for i = n down to 1:
if dp[i][w] != dp[i-1][w]:
selected.push(items[i-1].id)
w = w - items[i-1].weight
reverse(selected)

return {value: dp[n][W], selected: selected, status: "OK"}

### Theoretical complexity
- **Time:** O(n × W) — the table has (n+1)(W+1) cells, each filled in O(1), plus O(n) for backtracking.
- **Space:** O(n × W) for the full table, plus O(n) for the selected list.

*Note: The space can be reduced to O(W) if we do not need to reconstruct the items (only the optimal value), but here we need the solution, so we keep the full table for backtracking.*

### Correctness tests
Tested on the provided `n=10` benchmark (5 families, 1 repetition):

| Instance | Family | Value | Status | Valid |
|---|---|---|---|---|
| KB000001 | uncorrelated | 3310 | OK | YES |
| KB000101 | weakly_correlated | 3105 | OK | YES |
| KB000201 | strongly_correlated | 3112 | OK | YES |
| KB000301 | subset_sum | 1911 | OK | YES |
| KB000401 | inverse_strongly_correlated | 2130 | OK | YES |

The reported values match those of the iterative DFS (same optimal values on the n=10 instances).

---

## 2. Highest Value-to-Weight Ratio First — Fractional Knapsack

### General idea
For each item, we compute its value-to-weight ratio. We sort the items by decreasing ratio and greedily take them in that order: the whole item if it fits, or a fraction of it if only part fits. This greedy strategy is optimal for the Fractional Knapsack problem.

### Data structures
- A vector `order` of indices `0..n-1`, sorted by decreasing ratio (cross-multiplication to avoid floating-point issues).
- A vector `fractions` of `double` of size `n`, indexed by the original item order (0 = not taken, 1 = whole, 0 < f < 1 = fraction).
- The result structure `ResultFrac` with total value and fractions.

### Pseudocode
function greedyRatio(items, W):
n = length(items)
fractions = array of n zeros

if W <= 0:
return {value: 0, fractions: fractions, status: "OK"}

order = [0, 1, ..., n-1]

// Sort by ratio value/weight descending; ties broken by smaller id
sort order by:
ratio[a] > ratio[b] where ratio[i] = items[i].value / items[i].weight
(implemented via cross-multiplication: value[a]weight[b] > value[b]weight[a])
if equal: items[a].id < items[b].id

remaining = W
for index in order:
if remaining <= 0: break
item = items[index]
if item.weight <= 0:
if item.value > 0: fractions[index] = 1.0; value += item.value
continue
if item.value <= 0: continue
if item.weight <= remaining:
fractions[index] = 1.0
value += item.value
remaining -= item.weight
else:
fraction = remaining / item.weight
fractions[index] = fraction
value += fraction * item.value
remaining = 0

return {value: value, fractions: fractions, status: "OK"}


### Theoretical complexity
- **Time:** O(n log n) for the sort + O(n) for the scan = O(n log n).
- **Space:** O(n) for the order, fractions, and item vectors.

### Correctness tests
Tested on the `n=10` benchmark (5 families, 1 repetition):

| Instance | Family | Value | Status | Valid |
|---|---|---|---|---|
| KB000001 | uncorrelated | 3502.038 | OK | YES |
| KB000101 | weakly_correlated | 3259.947 | OK | YES |
| KB000201 | strongly_correlated | 3121.382 | OK | YES |
| KB000301 | subset_sum | 1911.000 | OK | YES |
| KB000401 | inverse_strongly_correlated | 2177.687 | OK | YES |

All instances return `status = OK` and `valid = YES`.

---

## 3. Extra task: Result tables and graphs

A Python script `graphs/make_graphs.py` has been written to:
- Parse all result files in `results/`
- Generate comparison graphs (execution time vs n):
  - Exhaustive search: recursive DFS, iterative DFS, BFS
  - Dynamic programming: top-down vs bottom-up
  - Exhaustive vs DP
  - Fractional greedy strategies: value first, weight first, ratio first
- Save graphs in `graphs/`.

The script works as soon as result files (`results/<algorithm>_results.txt`) are produced by the runner.
