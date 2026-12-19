# Chapter 5A — Simple (Quadratic) Sorting
Source: `DSA-chap5-simple sort.pdf` (60 slides) + `insertion sort.docx`, `Selecion sort.docx`. Needed for **Group Project Assignment 1** (sorting + searching + efficiency table).

## 1. Teach me in this order
| # | Concept | Key sentence (STE) |
|---|---------|--------------------|
| 1 | Sorting | Sorting puts data in order by a key. |
| 2 | Core actions | Sorting uses two actions: compare and swap/move. |
| 3 | Bubble sort | Compare neighbours. Swap if wrong. The largest item moves to the end each pass. |
| 4 | Improved bubble | Stop if a pass makes no swap. Best case becomes O(n). |
| 5 | Selection sort | Find the largest in the unsorted part. Swap it to the end. |
| 6 | Insertion sort | Take the next item. Shift larger items right. Insert it. |
| 7 | Compare the three | See table below. |

| Sort | Best | Average | Worst | Swaps | Space |
|------|------|---------|-------|-------|-------|
| Bubble | O(n²) | O(n²) | O(n²) | O(n²) | O(1) |
| Bubble (improved) | **O(n)** | O(n²) | O(n²) | O(n²) | O(1) |
| Selection | O(n²) | O(n²) | O(n²) | **O(n)** | O(1) |
| Insertion | **O(n)** | O(n²) | O(n²) | shifts O(n²) | O(1) |

Comparisons for bubble/selection: (n−1)+(n−2)+…+1 = n(n−1)/2.

## 2. Diagram
Bars with heights = values. Highlight the two bars being compared (yellow), swapped (red), and the sorted region (green). Trace `[7 8 3 1 6]` from the slides:
```
Pass 1: 7 3 1 6 | 8      Pass 2: 3 1 6 | 7 8
Pass 3: 1 3 | 6 7 8      Pass 4: 1 3 6 7 8
```

## 3. C++ code
```cpp
void bubbleSort(int a[], int n) {
    bool swapped = true;
    for (int pass = 1; pass < n && swapped; pass++) {
        swapped = false;
        for (int i = 0; i < n - pass; i++)
            if (a[i] > a[i + 1]) { swap(a[i], a[i + 1]); swapped = true; }
    }
}
void selectionSort(int a[], int n) {
    for (int last = n - 1; last >= 1; last--) {
        int big = 0;
        for (int i = 1; i <= last; i++) if (a[i] > a[big]) big = i;
        swap(a[big], a[last]);
    }
}
void insertionSort(int a[], int n) {
    for (int p = 1; p < n; p++) {
        int item = a[p], i = p;
        while (i > 0 && a[i - 1] > item) { a[i] = a[i - 1]; i--; }
        a[i] = item;
    }
}
```
Searching (project needs ≥1):
```cpp
int linearSearch(int a[], int n, int key) {       // O(n), any order
    for (int i = 0; i < n; i++) if (a[i] == key) return i;
    return -1;
}
int binarySearch(int a[], int n, int key) {       // O(log n), SORTED only
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
```

## 4. Interactive widgets
1. **Bar-race:** choose algorithm + input type (random / sorted / reversed). Live counters for comparisons and swaps.
2. **Step mode:** `Next` runs one comparison; code line highlights beside the bars.
3. **Custom input:** user types `7 8 3 1 6`.
4. **Binary search halver:** show the range shrinking; try on unsorted data and see it fail.
5. **Project helper:** export comparisons/swaps table for n = 10, 100, 1000.

## 5. Exam traps
- Improved bubble best case = O(n). Plain bubble best case = O(n²).
- Selection sort always does n(n−1)/2 comparisons, even on sorted data.
- Insertion sort best case (sorted) = n−1 comparisons.
