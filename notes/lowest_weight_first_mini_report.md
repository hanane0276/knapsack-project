# Mini-Report: Lowest Weight First (Greedy Strategy 2)

**Problem:** Fractional Knapsack  |  **Method:** greedy  |  **Source file:** `src/greedy_weight.cpp`  |  **Function:** `greedyWeight`

## 1. Main Idea

Lowest Weight First is a greedy strategy for the Fractional Knapsack Problem, where any fraction of an item can be taken. Following the greedy procedure of the lecture:

1. **Greedy criterion:** the lightest item first (smallest weight).
2. **Choice:** among the remaining items, take the one with the smallest weight. Take it entirely if it fits in the remaining capacity; otherwise take the fraction that fills the knapsack and stop.
3. **No reconsideration:** a choice is never undone.

The strategy ranks the items only by weight: it ignores both the value of an item and its value-to-weight ratio. It is therefore a strategy to compare with the others, not a guaranteed optimal one (see Section 5).

## 2. Data Structures

| Name | Type | Role |
|---|---|---|
| `order` | `vector<int>` of $n$ positions | The positions $0 \dots n-1$ of the items, sorted by increasing weight (equal weights: smaller item ID first). |
| `fractions` | `vector<double>` of $n$ entries | `fractions[i]` is the fraction taken from item $i$ (0 = not taken, 1 = whole, between 0 and 1 = part). It stays in the **original** item order. |
| `remaining` | `long long` | Capacity still free in the knapsack. |
| `ResultFrac` | struct from `knapsack.h` | Returned result: total value, `fractions`, status. |

The algorithm sorts the **positions** instead of rearranging the items, so each fraction stays attached to its own item in the input order.

## 3. How It Works

1. Set the fraction of every item to 0.
2. Build the array of positions and sort it by increasing weight; if two items have the same weight, the one with the smaller ID comes first.
3. Set the remaining capacity to $W$ and the total value to 0.
4. Go through the sorted positions:
    - If the remaining capacity is 0, stop.
    - If the whole item fits, take it completely: fraction 1, add its value to the total, subtract its weight from the remaining capacity.
    - Otherwise take only the part that fits: fraction = remaining capacity / weight of the item, add the same fraction of its value, set the remaining capacity to 0 (the knapsack is full).
5. Return the total value and the fractions.

### Sorting without mixing the arrays

If we sorted the weights alone, the values and the fractions would no longer match their items. We avoid the problem by **not sorting the items or the arrays at all**. We sort a separate array `order` that contains the *positions* $0 \dots n-1$, using the weight of the item at each position as the sorting key. The arrays `values`, `weights` and `fractions` are never moved; to process the $k$-th lightest item we read its position $i$ = `order[k]` and use `weights[i]`, `values[i]` and `fractions[i]`.

Example: four items in the input order.

| Position $i$ | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
| weight | 5 | 2 | 4 | 3 |
| value | 14 | 3 | 5 | 20 |

Sorted by weight, `order` = [1, 3, 2, 0] (the lightest item is at position 1, then position 3, then 2, then 0). The loop goes through `order` and writes each fraction at the item's own position, for example `fractions[1]`, so the final array is still in the original order of the items. In the C++ code, the sort is:

```cpp
std::vector<int> order(n);
for (int i = 0; i < n; i++) order[i] = i;                 // positions 0 .. n-1
std::sort(order.begin(), order.end(), [&items](int a, int b) {
    if (items[a].weight != items[b].weight) return items[a].weight < items[b].weight;   // lighter first
    return items[a].id < items[b].id;                                                     // tie: smaller ID first
});
```

`std::sort` (from `<algorithm>`) takes a comparison function: given two positions `a` and `b`, it returns true if `a` must come before `b`. Only the integers in `order` are moved, so sorting costs $O(n \log n)$ comparisons and no item is copied.

## 4. Pseudocode

```text
Function F-LWF (values, weights: array of [] integer, n, W: integer): ResultFrac;
Var i, k: integer; remain_capacity, total_value: real; order: array of [] integer; fractions: array of [] real;
Begin
  For i ← 0 to n-1 Do
    fractions[i] ← 0;
  Done;
  order ← Sort_indices_by_weight_increasing (weights);   // ties: smaller item ID first
  remain_capacity ← W;
  total_value ← 0;
  For k ← 0 to n-1 Do
    If remain_capacity <= 0 Then
      return (total_value, fractions);
    EndIf;
    i ← order[k];
    If weights[i] <= remain_capacity Then
      fractions[i] ← 1;
      total_value ← total_value + values[i];
      remain_capacity ← remain_capacity - weights[i];
    Else
      fractions[i] ← remain_capacity / weights[i];
      total_value ← total_value + (fractions[i] * values[i]);
      remain_capacity ← 0;
    EndIf;
  Done;
  return (total_value, fractions);
End;
T(n) = O(n log n)
```

*Notation:* ← is assignment. The array `fractions` is created inside the function and returned together with the total value (the project requires both the value and the solution). `Sort_indices_by_weight_increasing` returns the item positions sorted by increasing weight, so the arrays `values`, `weights` and `fractions` keep the original order of the items (see the next paragraph).

## 5. Is This Strategy Optimal?

As in the lecture, we ask: *does this greedy selection strategy always produce the optimal solution?* **No.**

**Example 1 (lecture instance).** Items with weights 10, 20, 30 kg and values 60, 100, 120 DA, capacity $W = 50$. Lowest Weight First takes the 10 kg and 20 kg items and $\frac{20}{30}$ of the 30 kg item: $60 + 100 + \frac{2}{3} \times 120 = 240$. This is optimal, but only by coincidence: here the lightest items also have the best value-to-weight ratios (6, 5, 4).

**Example 2 (counterexample).** Two items: A with weight 1 and value 1, B with weight 10 and value 100. Capacity $W = 10$.

- Lowest Weight First: A (value 1), then $\frac{9}{10}$ of B (value 90): total **91**.
- Best choice (highest ratio first: B has ratio 10, A has ratio 1): all of B: total **100**.

**Example 3.** Four items with weights 2, 3, 4, 5 and values 3, 20, 5, 14; $W = 10$. Lowest Weight First takes items 1, 2, 3 and $\frac{1}{5}$ of item 4: $3 + 20 + 5 + 2.8 = $ **30.8**. The optimal fractional solution (highest ratio first) takes items 2, 4 and 1: $20 + 14 + 3 = $ **37**.

**Why it fails.** The lecture proves that the greedy-choice property holds for the value-to-weight ratio: an optimal solution always contains as much as possible of the item with the best ratio. The lightest item is not necessarily that item. Taking it can use capacity that a more valuable item would have used better (in Example 2, one unit of capacity is spent on an item worth 1 per unit instead of an item worth 10 per unit).

## 6. Theoretical Complexity Analysis

### Time complexity: $O(n \log n)$

- Sorting the $n$ positions by weight takes $O(n \log n)$.
- The selection loop visits each position at most once and does constant work per item: $O(n)$.
- The sort dominates, so the total is $O(n \log n)$.

### Space complexity: $O(n)$

The algorithm stores the array `order` of $n$ positions and the array `fractions` of $n$ values. Both are linear. The sorting routine may use some extra temporary memory, which does not change the $O(n)$ bound.

## 7. Correctness Tests

| Test | Expected | Observed |
|---|---|---|
| Example 1 (lecture instance, $W=50$) | 240 | 240 |
| Example 2 (A: 1,1 and B: 10,100, $W=10$) | 91 (the best is 100) | 91 |
| Example 3 (weights 2,3,4,5; values 3,20,5,14; $W=10$) | 30.8, fractions 1,1,1,0.2 | 30.8, fractions 1,1,1,0.2 |
| $W = 0$ | value 0, nothing taken | value 0, nothing taken |
| All the items fit in the capacity | every fraction is 1 | every fraction is 1 |
| 3,000 benchmark instances (all of $n$ = 1600, 2500 and 4000) | status OK and a valid answer | status OK and `valid = YES` on all |
| Independent re-implementation of the strategy, compared on 150 instances | same value | 0 differences |
| Comparison with the highest-ratio strategy on all 3,000 instances | never above it | never above it |

**Preliminary observation (test runs, $n = 1600$, 1000 instances; to be replaced by the official results).** Lowest Weight First reached the optimal value on 300 of the 1000 instances: all 100 instances of each of three families (strongly correlated, subset sum, multiple optima), and none of the other seven. The same count (300 of 1000) was obtained for $n = 2500$ and $n = 4000$. The average ratio of its value to the optimal value, by family, was:

| Family | Value / optimum |
|---|---|
| uncorrelated | 0.874 |
| weakly correlated | 0.913 |
| strongly correlated | 1.000 |
| subset sum | 1.000 |
| inverse strongly correlated | 0.849 |
| almost equal weights | 0.685 |
| multiple optima | 1.000 |
| greedy trap | 0.999 |
| small capacity | 0.866 |
| large capacity | 0.956 |

It is optimal when the value is determined by the weight in the same direction as the ratio ranking (value = weight, or value = weight + constant, or identical items), and loses the most when the weights are almost equal, because then the weight says almost nothing about which items are worth taking.

## 8. Output

The function returns a `ResultFrac`: the total value (a decimal number), the fraction taken from each item in the original order of the items, and a status (`OK`). There is no time limit to check, because the algorithm is fast.

## 9. To Add After the Official Runs

Measured execution times for the three greedy strategies (from `results/greedy_weight_results.txt`), compared with the $n \log n$ trend, and the comparison of the values obtained by the three strategies on the same instances.