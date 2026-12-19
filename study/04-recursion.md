# Chapter 3 — Recursion
Source: `Data Structure and Algorithm Chapter 3-RECURSIVE.pdf` (34 slides)

## 1. Teach me in this order
| # | Concept | Key sentence (STE) |
|---|---------|--------------------|
| 1 | Recursion | A recursive function calls itself on a smaller problem. |
| 2 | Base case | The base case stops the calls. Every recursive function needs one. |
| 3 | Recursive case | The recursive case moves toward the base case. |
| 4 | Call stack | Each call gets its own box on the stack. |
| 5 | Return phase | Values return in reverse order. |
| 6 | Classic examples | multiply, factorial, Fibonacci, GCD, print integers. |
| 7 | Infinite recursion | No base case (or no progress) = stack overflow. |

**3 factors:** (1) a stop condition, (2) the problem gets smaller each call, (3) the call can reach the stop condition.

## 2. Diagram — the stack of boxes
```
factorial(3)          return 3 * factorial(2)   -> 6
  factorial(2)        return 2 * factorial(1)   -> 2
    factorial(1)      return 1                  -> 1   <- base case
```
Animate: boxes **push** going down, then **pop** with return values going up (turn green).

```mermaid
flowchart TD
  F4["fib(4)"] --> F3["fib(3)"]
  F4 --> F2a["fib(2)"]
  F3 --> F2b["fib(2)"]
  F3 --> F1a["fib(1)"]
  F2a --> F1b["fib(1)"]
  F2a --> F0a["fib(0)"]
  F2b --> F1c["fib(1)"]
  F2b --> F0b["fib(0)"]
```
Colour repeated sub-trees red to show waste.

## 3. C++ code
```cpp
int multiply(int m, int n) {          // m x n by addition
    if (n == 1) return m;             // base
    return m + multiply(m, n - 1);    // recursive
}
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}
int fibonacci(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}
int gcd(int a, int b) {               // Euclid, a >= b
    if (a % b == 0) return b;
    return gcd(b, a % b);
}
void printIntegers(int n) {           // prints n, n-1 ... 1 then compare order of cout
    if (n == 0) return;
    cout << n << " ";
    printIntegers(n - 1);
}
```

## 4. Interactive widgets
1. **Call-stack stepper:** input `n`; buttons `Step ▶`, `◀`. Right side: code with current line highlighted.
2. **Base-case breaker:** delete the base case; watch stack grow until "Stack overflow".
3. **Fibonacci call counter:** slider `n` = 1…10; show number of calls (grows ~2ⁿ) next to loop version.
4. **Print before / after:** move `cout` before or after the recursive call; output order flips.

## 5. Exam traps
- Trace questions: write each call, then each return. Do not skip the return phase.
- `cout` before the call prints in descending order. After the call, ascending.
- Fibonacci recursion is O(2ⁿ).
