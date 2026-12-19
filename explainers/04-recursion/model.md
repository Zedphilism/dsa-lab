# Semantic model: recursion

> Source of truth for `index.html`. Quick-artifact tier. Source: `study/04-recursion.md`.

## Central question

How does a function that calls itself reach an answer, and what does the call stack hold at each moment?

## Audience and prior knowledge

A SCSJ2013 student who knows C++ functions and parameters, but has not traced recursive calls.

## Entities

| Entity | Definition | Status |
|---|---|---|
| base case | The case that returns without a call. It stops the recursion. | fact |
| recursive case | The case that calls the function on a smaller problem. | fact |
| call stack | One box for each active call; the newest box is on top. | fact |
| return phase | Boxes leave the stack in reverse order and pass values back. | fact |

## Causal chain

```text
call → test base case → (no) call on smaller input → … base case returns → each waiting box finishes its expression → value reaches the first caller
```

## Quantities

- factorial(4) = 24; the stack holds 4 boxes at its deepest.
- gcd(48, 18) = 6 (48 % 18 = 12, 18 % 12 = 6, 12 % 6 = 0).
- Recursive fibonacci makes 2·F(n+1) − 1 calls: n = 5 → 15, n = 10 → 177, n = 20 → 21891. The loop version makes n − 1 iterations. The count grows about 1.618ⁿ; O(2ⁿ) is the textbook upper bound.

## Why this form

| Operation | Simplest alternative | What it breaks |
|---|---|---|
| base case | no base case | factorial never stops; the stack fills: stack overflow |
| argument n − 1 | argument n | no progress: the base case is never reached |
| cout after the call | cout before the call | order flips: 3 2 1 instead of 1 2 3 |

## Scope

Tail recursion and memoisation are left out.

## Representation decision

Stage 3 (step mode). The stack changes at every line; a static trace hides the return phase, which exams test.
