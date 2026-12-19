# Semantic model: introduction to data structures and algorithms

> Source of truth for `index.html`. Quick-artifact tier. Source: `study/01-intro-data-structures.md`.

## Central question

What is an algorithm, what is a data structure, and how do you choose the structure that fits a problem?

## Audience and prior knowledge

A first-week SCSJ2013 student who can write basic C++.

## Entities

| Entity | Definition | Status |
|---|---|---|
| algorithm | A finite list of clear steps with input, process, and output. | fact |
| data structure | A way to store data so that you can use it fast. | fact |
| stack | Linear with restriction: last in, first out (LIFO). | fact |
| queue | Linear with restriction: first in, first out (FIFO). | fact |
| tree, graph | Non-linear: one item links to many. | fact |

## Causal chain

```text
the problem's access pattern (newest first? oldest first? many links?) → the structure → the operations you can do fast
```

## Quantities

- Sandbox capacity: MAX = 5 items.
- sumPositive on `[3 -1 4 -5 2]` returns 9.

## Why this form

| Operation | Simplest alternative | What it breaks |
|---|---|---|
| stack for undo | queue | undo would reverse the oldest edit, not the newest |
| queue for clinic tickets | stack | the last patient would go in first |

## Scope

Software phases and the seven programming issues are listed as facts only.

## Representation decision

Stage 3: the reader learns LIFO and FIFO fastest by doing push/pop and enqueue/dequeue.
