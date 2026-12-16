# Recursive Depth-First Search (Recursive DFS)

## 1. Main Idea

Recursive DFS is the most direct way to solve the 0/1 Knapsack Problem:
it simply tries every possible selection of items and remembers the best
one.

For each item we have two choices. We can leave it out, or we can take
it if it still fits in the knapsack. Each choice is handled by a
recursive call that moves on to the next item. Once every item has been
decided, we compare the value we collected with the best value seen so
far, and we keep it if it is better.

## 2. How It Works

1.  Start with a best value of zero, an empty current selection and an
    empty best selection.
2.  Call the recursive function on the first item, with the full capacity
    and a value of zero.
3.  In each call:
    -   If the time limit has run out, stop everything.
    -   If all the items have been decided, check whether the current
        value beats the best one. If it does, save it together with a
        copy of the current selection, then go back.
    -   Otherwise, first try leaving the item out and move on to the next
        item.
    -   Then, if the item fits in the remaining capacity, try taking it:
        add its ID to the current selection, move on to the next item
        with less capacity and more value, and remove the ID again when
        we come back (this is the backtracking step).
4.  When the search is over, return the best value and the IDs of the
    chosen items.

We can picture the search as a tree with one level per item. The
algorithm follows one branch all the way down, then comes back up to try
the other choice, which is what depth-first means.

The time limit is checked from time to time during the search. If it has
expired, the function returns the status `TIMEOUT` instead of a result.

## 3. Pseudocode

``` text
Function Recursive-DFS-KP (values, weights: array of [] integer, n, W: integer): (integer, array of [] integer, integer);
Var best, size, bestSize: integer; current, bestSel: array of [] integer; timedOut: boolean;
Begin
    best ← 0;
    size ← 0;
    bestSize ← 0;
    timedOut ← false;
    DFS(1, W, 0);
    If timedOut Then
        return TIMEOUT;
    EndIf;
    return best, bestSel, bestSize;
End;

Procedure DFS (i, cap, val: integer);
Var k: integer;
Begin
    If TimeExpired() Then       
        timedOut ← true;
    EndIf;
    If timedOut Then
        return;
    EndIf;
    If i > n Then              
        If val > best Then
            best ← val;
            For k←0 to size-1 Do
                bestSel[k] ← current[k];
            Done;
            bestSize ← size;
        EndIf;
        return;
    EndIf;
    DFS(i+1, cap, val);         
    If weights[i] ≤ cap Then    
        current[size] ← i;
        size ++;
        DFS(i+1, cap - weights[i], val + values[i]);
        size --;            
    EndIf;
End;
```

The variables `values`, `weights`, `n`, `best`, `size`, `bestSize`,
`current`, `bestSel` and `timedOut` are shared by the two routines.

## 4. Theoretical Complexity Analysis

### Time Complexity: O(2^n)

Every item gives two choices, so the number of possible selections
doubles each time we add an item. In the worst case, when the capacity
never stops us from taking an item, the search has to visit the whole
tree.

With n items there are 2^n selections, and the tree has 2^(n+1) - 1 nodes
in total. So the worst-case running time is:

\[ O(2^n) \]

### Space Complexity: O(n)

The algorithm keeps two lists, the current selection and the best one,
and each of them holds at most n item IDs.

The recursion also uses the call stack. Because the search goes down one
branch at a time, there is only one pending call per level of the tree,
so the stack never holds more than n + 1 calls.

Altogether, the extra memory needed is:

\[ O(n) \]