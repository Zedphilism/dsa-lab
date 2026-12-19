# Chapter 5B — Advanced Sorting (Divide and Conquer)
Source: `DSA-chap5-advanced sort.pdf` (32 slides)

## 1. Teach me in this order
| # | Concept | Key sentence (STE) |
|---|---------|--------------------|
| 1 | Divide and conquer | Divide the problem. Solve each part. Combine the results. |
| 2 | Merge sort | Split in half until size 1. Then merge sorted halves. |
| 3 | Merge step | Compare the front of two sorted lists. Move the smaller one to a temp array. |
| 4 | Merge analysis | There are log₂n levels. Each level does n work. Total O(n log n) in all cases. |
| 5 | Quick sort | Choose a pivot. Put smaller items left, larger items right. Repeat on each side. |
| 6 | Partition | After partition, the pivot is in its final place. |
| 7 | Quick analysis | Average O(n log n). Worst O(n²) (sorted data with first-element pivot). |

| | Best | Average | Worst | Extra space |
|--|------|---------|-------|-------------|
| Merge | n log n | n log n | n log n | O(n) |
| Quick | n log n | n log n | **n²** | O(log n) stack |

## 2. Diagram
Merge sort tree on `[38 16 27 39 12 27]`: split level by level (blue), then merge level by level (green).
Quick sort: pivot bar in gold; two pointers `loop` and `cutPoint` move; partition `[5 15 7 2 4 1 8 10 3]`.

## 3. C++ code
```cpp
void merge(int a[], int first, int mid, int last) {
    int tmp[100]; int i = first, j = mid + 1, k = first;
    while (i <= mid && j <= last) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= mid)  tmp[k++] = a[i++];
    while (j <= last) tmp[k++] = a[j++];
    for (k = first; k <= last; k++) a[k] = tmp[k];
}
void mergeSort(int a[], int first, int last) {
    if (first < last) {
        int mid = (first + last) / 2;
        mergeSort(a, first, mid);
        mergeSort(a, mid + 1, last);
        merge(a, first, mid, last);
    }
}
int partition(int a[], int first, int last) {   // pivot = first element
    int pivot = a[first], cut = first;
    for (int i = first + 1; i <= last; i++)
        if (a[i] < pivot) swap(a[++cut], a[i]);
    swap(a[first], a[cut]);
    return cut;
}
void quickSort(int a[], int first, int last) {
    if (first < last) {
        int p = partition(a, first, last);
        quickSort(a, first, p - 1);
        quickSort(a, p + 1, last);
    }
}
```

## 4. Interactive widgets
1. **Recursion tree player:** play merge sort; each node shows its sub-array.
2. **Pivot picker:** click any element as pivot (or first / last / median) and watch tree balance change.
3. **Race:** quick vs merge vs bubble on n = 100…5000; show comparison counts, log-scale chart.
4. **Worst-case trigger:** button "feed sorted array" → quick sort's tree becomes a straight line.

## 5. Exam traps
- Merge sort is **not** affected by input order. Quick sort is.
- Always show the full partition result, then the two recursive calls.
