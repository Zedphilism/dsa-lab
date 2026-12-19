# Chapter 4 (+ Revision sheet) — Algorithm Efficiency & Big O
Sources: `Data Structure and Algorithm Chapter 4.pdf` (32 slides), `RevisionAlgoEfficiency2.pdf`. Highest exam value and needed for the project report.

## 1. Teach me in this order
| # | Concept | Key sentence (STE) |
|---|---------|--------------------|
| 1 | Why analyse | We compare algorithms by how steps grow when input size `n` grows. |
| 2 | Cases | Best, average, worst. Worst case is the safe limit. |
| 3 | Count steps | Count each statement. Loops multiply. Sequences add. |
| 4 | Summation | Sum of 1…n is n(n+1)/2. |
| 5 | Big O rules | Keep the largest term. Remove constants. Ignore log base. |
| 6 | Growth order | O(1) < O(log n) < O(n) < O(n log n) < O(n²) < O(n³) < O(2ⁿ). |
| 7 | Space | Space complexity counts extra memory. In-place = O(1) extra. |

## 2. Diagram — growth curves
Plot `1, log n, n, n log n, n², n³, 2ⁿ` on one chart. Slider for `n` (1…50). Show the table of values:

| n | log₂n | n log₂n | n² | 2ⁿ |
|---|------|---------|----|----|
| 8 | 3 | 24 | 64 | 256 |
| 16 | 4 | 64 | 256 | 65 536 |

## 3. C++ patterns → Big O
```cpp
cout << "x";                                    // O(1)
for (int i = 1; i <= n; i++) cout << i;         // O(n)
for (int i = 1; i <= n; i *= 2) cout << i;      // O(log n)  (i doubles)
for (int i = 1; i <= n; i++)
  for (int j = 1; j <= n; j *= 2) cout << j;    // O(n log n)
for (int i = 1; i <= n; i++)
  for (int j = 1; j <= n; j++) cout << j;       // O(n^2)
for (int i = 1; i <= n; i++)
  for (int j = 1; j <= i; j++) cout << j;       // n(n+1)/2 -> O(n^2)
```
Worked reduction: `3 + log₃n + 4n log₃n` → largest = `4n log₃n` → drop 4 → **O(n log n)**.

## 4. Interactive widgets
1. **Loop counter:** edit loop bounds in a code box; the page runs it and shows the exact step count vs `n`.
2. **Big-O quiz:** random snippet → pick the class → show the counting proof.
3. **Dominant-term eraser:** type a polynomial; click to cross out lower terms and constants.
4. **Triangle sum:** animate dots forming a staircase to prove n(n+1)/2.

## 5. Exam traps
- Inner loop bound depends on `i` → triangular sum → still O(n²).
- `i *= 2` or `i /= 2` → log. `i += 2` → still linear.
- Nested loops with independent bounds multiply; sequential loops add and the larger wins.
