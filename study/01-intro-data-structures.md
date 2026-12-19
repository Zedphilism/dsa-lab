# Chapter 1 — Introduction to Data Structures & Algorithms
Source: `Data Structure and Algorithm Chapter 1.pdf` (48 slides)

> Writing rule (ASD-STE100): one idea per sentence, max ~20 words, active voice, simple present tense, one word = one meaning.

## 1. Teach me in this order
| # | Concept | Key sentence (STE) |
|---|---------|--------------------|
| 1 | Algorithm | An algorithm is a list of clear steps. It has input, process, and output. It must stop. |
| 2 | Data structure | A data structure is a way to store data. It lets you use the data fast. |
| 3 | Control structures | Every algorithm uses sequence, selection, or repetition. |
| 4 | Operations | You can traverse, search, insert, delete, sort, and merge data. |
| 5 | Data type families | Basic types hold one value. Structured types hold many values. Linked types connect values. |
| 6 | Linear vs non-linear | Stack, queue, list are linear. Tree and graph are non-linear. |
| 7 | Software phases | Requirements → Design → Implementation → Testing → Maintenance. |
| 8 | 7 programming issues | Modularity, style, modifiability, ease of use, fail-safe, debugging, testing. |

## 2. Core facts
- **Algorithm characteristics:** finite, clear, has input, has output, effective.
- **Good algorithm measure:** running time and memory use.
- **Basic C++ types:** `bool`, `enum`, `char`, `short/int/long`, `float/double`.
- **Structured:** `array` (same type), `struct` (mixed types).
- **Queue = FIFO.** First item in is first item out (bank line).
- **Stack = LIFO.** Last item in is first item out (pile of plates).
- **Testing levels:** unit → integration → system. **Test types:** open-box (white), closed-box (black).

## 3. Diagram to draw (3Blue1Brown style)
```mermaid
flowchart LR
  I[Input] --> P[Process] --> O[Output]
  DS[(Data structure)] <--> P
```
```mermaid
flowchart TD
  DS[Data structures] --> L[Linear]
  DS --> N[Non-linear]
  L --> R[With restriction: Stack, Queue]
  L --> U[No restriction: Linked list]
  N --> T[Tree]
  N --> G[Graph]
```

## 4. C++ examples to show next to the visual
```cpp
// struct = many types in one object
struct Person {
    int  age;
    char name[20];
    enum { male, female } gender;
};
// Selection + repetition in one algorithm
int sumPositive(int a[], int n) {
    int sum = 0;                       // sequence
    for (int i = 0; i < n; i++)        // repetition
        if (a[i] > 0) sum += a[i];     // selection
    return sum;
}
```

## 5. Interactive widgets to build
1. **Pick-the-structure game:** user reads a scenario (clinic ticket → queue, undo button → stack, map route → graph) and drags it to the right structure.
2. **Stack/Queue sandbox:** buttons `push/pop/enqueue/dequeue`; animated boxes; C++ `push()`/`pop()` highlights the running line.
3. **Algorithm tracer:** step through `sumPositive` with a slider for array values.

## 6. Exam traps (from past tests)
- "Linked list" is a **structure**, not an **operation**. Merge, search, sort are operations.
- Graph and tree are **non-linear**. Stack and queue are **linear with restriction**.
- Software phase "find errors after release" = **Maintenance**.
