# Mini-Report: Lowest Weight First Greedy Algorithm

## 1. Main Idea

Lowest Weight First is a greedy strategy for the Fractional Knapsack
Problem. It sorts the items in increasing order of weight and considers
the lightest items first.

The algorithm takes an entire item whenever it fits in the remaining
capacity. If the next item is too heavy to fit entirely, it takes the
fraction that fills the remaining capacity and stops.

This strategy prioritizes item weight; it does not prioritize the item's
value or its value-to-weight ratio.

## 2. How It Works

1.  Initialize the fraction selected for every item to zero.
2.  Create an array of item positions and sort these positions by
    increasing item weight. If two items have the same weight, the item
    with the smaller ID comes first.
3.  Set the remaining capacity to the knapsack capacity (W).
4.  Go through the sorted items:
    -   If the remaining capacity is zero, stop.
    -   If the whole item fits, select it completely, add its value to
        the total value, and subtract its weight from the remaining
        capacity.
    -   Otherwise, select only the fraction that fits in the remaining
        capacity, add the corresponding fraction of its value, and set
        the remaining capacity to zero.
5.  Return the total value and the selected fraction of each item.

The implementation sorts item positions rather than rearranging the
original item list. This keeps the fractions associated with the items
in their original order.

## 3. Pseudocode

``` text
LOWEST-WEIGHT-FIRST(items, W):
    n ← number of items
    fractions ← array of n zeros

    order ← positions of all items
    SORT order by increasing weight
        (use increasing item ID to break equal-weight ties)

    remaining ← W
    totalValue ← 0

    FOR each index in order:
        IF remaining ≤ 0:
            BREAK

        item ← items[index]

        IF item.weight ≤ remaining:
            fractions[index] ← 1
            totalValue ← totalValue + item.value
            remaining ← remaining - item.weight
        ELSE:
            fraction ← remaining / item.weight
            fractions[index] ← fraction
            totalValue ← totalValue + fraction × item.value
            remaining ← 0

    RETURN totalValue, fractions
```

## 4. Theoretical Complexity Analysis

### Time Complexity: O(n log n)

The algorithm first sorts the (n) item positions by weight. Sorting
takes (O(n `\log `{=tex}n)) time.

It then traverses the sorted positions once, performing constant-time
selection and capacity updates for each item. This traversal takes
(O(n)) time.

The sorting step dominates, so the overall time complexity is:

\[ O(n `\log `{=tex}n) \]

### Space Complexity: O(n)

The algorithm stores: - An array of (n) item positions used for
sorting. - An array of (n) fractions, one for each item.

These arrays require linear space. Therefore, the auxiliary space
complexity is:

\[ O(n) \]

The sorting implementation may also use additional temporary space, but
the overall space complexity remains (O(n)).
