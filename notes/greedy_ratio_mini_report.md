# Highest Value-to-Weight Ratio First — Fractional Knapsack

**File:** `src/greedy_ratio.cpp`  
**Function:** `ResultFrac greedyRatio(const std::vector<Item>& items, int W)`

## Main idea
For each item, compute its value-to-weight ratio (`value / weight`). Sort the items by decreasing ratio, then greedily take items in that order: take the whole item if it fits in the remaining capacity, otherwise take the fraction of the item that fills the remaining capacity. This greedy strategy is guaranteed to produce an optimal solution for the Fractional Knapsack Problem.

## How each algorithm works
1. **Ratio computation and sorting:** We create an array of indices `0..n-1` and sort it by decreasing `value/weight` ratio. To avoid floating-point precision issues, ratios are compared by cross-multiplication (`value[a] * weight[b] > value[b] * weight[a]`). Ties are broken by smaller item ID.
2. **Greedy selection:** We iterate through the sorted indices while `remaining > 0`:
   - If the whole item fits (`weight <= remaining`), take it (`fraction = 1.0`), add its full value, and decrease `remaining`.
   - Otherwise, take the fraction `remaining / weight`, add `fraction * value` to the total, and set `remaining = 0`.
3. **Result storage:** `fractions[i]` is stored in the original input order of `items[i]` (0 = not taken, 1 = whole, between 0 and 1 = fraction).
4. **Edge cases:** Handles `W <= 0`, zero-weight items with positive value, and non-positive value items safely.

## Pseudocode
function greedyRatio(items, W):
n = length(items)
fractions = array of n zeros

if W <= 0:
return {value: 0, fractions: fractions, status: "OK"}

order = [0, 1, ..., n-1]

// Sort by ratio value/weight descending; ties broken by smaller id
sort order by:
value[a] * weight[b] > value[b] * weight[a]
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

## Theoretical time complexity
- **O(n log n)**: sorting the `n` items dominates, and the subsequent greedy scan takes O(n).

## Theoretical space complexity
- **O(n)**: for the `order` index vector, the `fractions` vector, and the item storage.

## Correctness tests
Tested on the `n=10` benchmark (5 families, 1 repetition):

| Instance | Family | Value | Status | Valid |
|---|---|---|---|---|
| KB000001 | uncorrelated | 3502.038 | OK | YES |
| KB000101 | weakly_correlated | 3259.947 | OK | YES |
| KB000201 | strongly_correlated | 3121.382 | OK | YES |
| KB000301 | subset_sum | 1911.000 | OK | YES |
| KB000401 | inverse_strongly_correlated | 2177.687 | OK | YES |

All instances return `status = OK` and `valid = YES`.