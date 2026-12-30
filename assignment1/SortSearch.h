#ifndef SORTSEARCH_H
#define SORTSEARCH_H

#include "Attendance.h"

// counters for the efficiency analysis
long long comparisons = 0;
long long moves = 0;

void resetCounter() {
    comparisons = 0;
    moves = 0;
}

// key: 1 = record ID, 2 = student ID, 3 = date
bool isGreater(const Attendance &a, const Attendance &b, int key) {
    comparisons++;
    if (key == 1) {
        return a.getRecordID() > b.getRecordID();
    } else if (key == 2) {
        return a.getStudentID() > b.getStudentID();
    }
    return a.getDate() > b.getDate();
}

// main sorting method
void insertionSort(Attendance arr[], int n, int key) {
    for (int i = 1; i < n; i++) {
        Attendance temp = arr[i];
        moves++;
        int j = i - 1;
        while (j >= 0 && isGreater(arr[j], temp, key)) {
            arr[j + 1] = arr[j];
            moves++;
            j--;
        }
        arr[j + 1] = temp;
        moves++;
    }
}

// second sorting method, for comparison
void selectionSort(Attendance arr[], int n, int key) {
    for (int i = 0; i < n - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < n; j++) {
            if (isGreater(arr[smallest], arr[j], key)) {
                smallest = j;
            }
        }
        if (smallest != i) {
            Attendance temp = arr[i];
            arr[i] = arr[smallest];
            arr[smallest] = temp;
            moves = moves + 3;   // one swap is 3 moves
        }
    }
}

// data can be in any order
int linearSearch(const Attendance arr[], int n, int id) {
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i].getRecordID() == id) {
            return i;
        }
    }
    return -1;
}

// data must be sorted by record ID first
int binarySearch(const Attendance arr[], int n, int id) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        comparisons++;   // count one check for each loop
        if (arr[mid].getRecordID() == id) {
            return mid;
        } else if (arr[mid].getRecordID() < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

#endif
