# Semantic model: simple (quadratic) sorting

> Source of truth for `index.html`. Quick-artifact tier. Source: `study/06-simple-sorting-and-searching.md`.

## Central question

How do bubble, selection, and insertion sort put an array in order, and how many comparisons and swaps does each one make?

## Audience and prior knowledge

A SCSJ2013 student. They know C++ arrays, loops, and `if`. They do not yet count steps per algorithm, and they need the counts for Assignment 1's efficiency table.

## Entities

| Entity | Definition (one sentence) | Status |
|---|---|---|
| comparison | One test of two keys, `a[i] > a[j]`. | fact |
| swap | Two items change places through `swap()`. | fact |
| shift | Insertion sort copies one item one place right. | fact |
| pass | One trip of the outer loop. | fact |
| sorted region | The part of the array that is in final order. | fact |

## Causal chain

```text
compare two keys → wrong order? → swap (or shift) → after each pass one more item is in its final place → n−1 passes sort n items
```

## Quantities

- Bubble and selection: (n−1)+(n−2)+…+1 = n(n−1)/2 comparisons in the worst case. n = 5 → 10.
- Improved bubble on `[7 8 3 1 6]`: passes 4/3, 3/3, 2/1, 1/0 (comparisons/swaps): 10 comparisons, 7 swaps.
- Selection on `[2 4 6 8 10]`: 10 comparisons; `swap()` runs 4 times, and each one swaps an item with itself, so no value moves.
- Insertion on `[7 8 3 1 6]`: 9 comparisons, 7 shifts. On sorted data: n−1 = 4 comparisons, 0 shifts.
- Binary search: at most ⌊log₂n⌋+1 probes; n = 15 → 4.

## Alternative states

| State | What changes | Why |
|---|---|---|
| sorted input | improved bubble and insertion stop early: O(n) | no swap in a pass / no shift per item |
| reversed input | every comparison causes a swap or shift | each pair is in the wrong order |
| unsorted data in binary search | the search can miss a key that is present | halving assumes order |

## Why this form

| Operation | Simplest alternative | What the alternative breaks |
|---|---|---|
| `swapped` flag in bubble sort | always run n−1 passes | sorted `[1 2 3 4 5]` costs 10 comparisons instead of 4 |
| selection swaps once per pass | swap at every larger item (like bubble) | `[7 8 3 1 6]`: 3 moving swaps instead of 7 |
| insertion shifts, then writes `item` once | swap the item down | each swap writes 3 values; a shift writes 1 |

## Scope

Merge and quick sort: lesson 07. Stability is not covered.

## Representation decision

Stage 3. The counts depend on two choices that interact (the algorithm and the input order). Step mode with the C++ line beside the bars removes the mental simulation of the loops.
