# Semantic model: advanced sorting (divide and conquer)

> Source of truth for `index.html`. Quick-artifact tier. Source: `study/07-advanced-sorting.md`.

## Central question

How do merge sort and quick sort split the work, and why does input order change quick sort's cost but not merge sort's?

## Audience and prior knowledge

A SCSJ2013 student who knows the simple sorts (lesson 06) and recursion (lesson 04).

## Entities

| Entity | Definition | Status |
|---|---|---|
| merge | Make one sorted list from two sorted lists: compare the fronts, move the smaller one to `tmp`. | fact |
| pivot | The item that partition puts in its final place. | fact |
| partition | Smaller items go left of the pivot, larger items go right. | fact |
| level | One depth of the recursion tree. | fact |

## Causal chain

```text
merge sort: halve → halve → … size 1 → merge pairs back up; log₂n levels × n work per level
quick sort: partition → pivot final → recurse left and right; tree shape depends on the pivot
```

## Quantities

- Merge sort on `[38 16 27 39 12 27]`: result `[12 16 27 27 38 39]`, 11 comparisons.
- Partition of `[5 15 7 2 4 1 8 10 3]` with pivot 5: `[3 2 4 1 5 15 8 10 7]`, pivot at index 4.
- Quick sort with first-element pivot on sorted data: n(n−1)/2 comparisons, recursion depth n−1.

## Why this form

| Operation | Simplest alternative | What it breaks |
|---|---|---|
| merge uses a `tmp` array | merge in place | writes over items not yet compared; costs O(n) extra memory instead |
| split at the middle | split off one item | becomes insertion sort: n levels instead of log₂n |
| choose a better pivot (median of three) | always the first item | sorted input of 8 items: 28 comparisons instead of about 13 |

## Scope

Stability, iterative merge sort, and three-way partition are left out.

## Representation decision

Stage 3. The recursion tree shape is the explanation, and it depends on the pivot choice and the input order.
