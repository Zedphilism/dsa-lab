# Semantic model: algorithm efficiency and Big O

> Source of truth for `index.html`. Quick-artifact tier. Sources: `study/05-algorithm-efficiency-bigO.md`, RevisionAlgoEfficiency2.pdf.

## Central question

How do you count the steps of a code segment, and how do you reduce the count to a Big O class?

## Audience and prior knowledge

A SCSJ2013 student who reads C++ loops. This lesson comes first in the study plan, because every later lesson uses it.

## Entities

| Entity | Definition | Status |
|---|---|---|
| step count | The number of times the innermost statement runs, as a function of n. | fact |
| dominant term | The term that grows fastest. | fact |
| Big O | The dominant term without its constant. | fact |

## Causal chain

```text
count each loop's iterations → nested loops multiply, sequential loops add → keep the dominant term → drop its constant → Big O
```

## Quantities

- `i *= 2` up to n = 1024: 11 iterations (⌊log₂n⌋ + 1).
- Triangular loop: 1 + 2 + … + n = n(n+1)/2; n = 8 → 36.
- Table: n = 8 → log₂n 3, n log₂n 24, n² 64, 2ⁿ 256. n = 16 → 4, 64, 256, 65536.
- `3 + log₃n + 4n log₃n` → O(n log n).

## Why this form

| Operation | Simplest alternative | What it breaks |
|---|---|---|
| drop lower terms | keep every term | at n = 1000, n² + 100n: the 100n term is under 10% and its share keeps falling |
| drop constants | keep 4n log n | the constant depends on the machine and compiler; the growth does not |
| ignore the log base | keep log₃n | log₃n = log₂n / log₂3: only a constant factor |

## Scope

Exact average-case analysis and space complexity proofs are left out. Space: in-place means O(1) extra memory.

## Representation decision

Stage 3. The reader must see the count change with n for several loop shapes. One static table shows only one n.
