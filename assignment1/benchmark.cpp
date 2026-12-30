#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include "Attendance.h"
#include "SortSearch.h"
using namespace std;

const int MAX_DATA = 1000;

Attendance fullData[MAX_DATA];
Attendance baseData[MAX_DATA];
Attendance workData[MAX_DATA];
int totalLoaded = 0;

void loadData(const string &filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "Cannot open " << filename << endl;
        return;
    }
    string line;
    while (getline(inFile, line) && totalLoaded < MAX_DATA) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr, sid, name, course, date, timeIn;
        if (!getline(ss, idStr, ',')) continue;
        if (!getline(ss, sid, ',')) continue;
        if (!getline(ss, name, ',')) continue;
        if (!getline(ss, course, ',')) continue;
        if (!getline(ss, date, ',')) continue;
        if (!getline(ss, timeIn)) continue;
        if (!timeIn.empty() && timeIn[timeIn.size() - 1] == '\r') {
            timeIn.erase(timeIn.size() - 1);
        }
        fullData[totalLoaded] = Attendance(stoi(idStr), sid, name, course, date, timeIn);
        totalLoaded++;
    }
    inFile.close();
}

void copyArray(const Attendance src[], Attendance dst[], int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

void reverseArray(Attendance arr[], int n) {
    for (int i = 0; i < n / 2; i++) {
        Attendance temp = arr[i];
        arr[i] = arr[n - 1 - i];
        arr[n - 1 - i] = temp;
    }
}

int getSortRepeats(int n) {
    if (n <= 10) return 5000;
    if (n <= 100) return 500;
    return 20;
}

int getSearchRepeats(int n) {
    if (n <= 10) return 2000;
    if (n <= 100) return 500;
    return 100;
}

void benchmarkSort(const string &algName, bool useInsertion,
                   const string &orderName, int n, ofstream &csv) {
    int repeats = getSortRepeats(n);
    long long singleComp = 0;
    long long singleMove = 0;
    double totalUs = 0.0;

    for (int r = 0; r < repeats; r++) {
        copyArray(baseData, workData, n);
        resetCounter();

        chrono::steady_clock::time_point t1 = chrono::steady_clock::now();
        if (useInsertion) {
            insertionSort(workData, n, 1);
        } else {
            selectionSort(workData, n, 1);
        }
        chrono::steady_clock::time_point t2 = chrono::steady_clock::now();

        totalUs += chrono::duration<double, micro>(t2 - t1).count();
        if (r == 0) {
            singleComp = comparisons;
            singleMove = moves;
        }
    }

    double avgUs = totalUs / repeats;
    csv << algName << "," << orderName << "," << n << ","
        << singleComp << "," << singleMove << ","
        << fixed << setprecision(3) << avgUs << endl;

    cout << left << setw(16) << algName << setw(14) << orderName
         << setw(6) << n << setw(12) << singleComp << setw(12) << singleMove
         << fixed << setprecision(3) << avgUs << " us (repeats=" << repeats << ")" << endl;
}

void benchmarkSearch(const string &algName, bool useBinary, int n, ofstream &csv) {
    int repeats = getSearchRepeats(n);

    // 1. Average over every existing ID
    long long sumComp = 0;
    long long maxComp = 0;
    double totalUs = 0.0;

    for (int r = 0; r < repeats; r++) {
        for (int i = 0; i < n; i++) {
            int target = baseData[i].getRecordID();
            resetCounter();
            chrono::steady_clock::time_point t1 = chrono::steady_clock::now();
            if (useBinary) {
                binarySearch(baseData, n, target);
            } else {
                linearSearch(baseData, n, target);
            }
            chrono::steady_clock::time_point t2 = chrono::steady_clock::now();
            totalUs += chrono::duration<double, micro>(t2 - t1).count();
            if (r == 0) {
                sumComp += comparisons;
                if (comparisons > maxComp) maxComp = comparisons;
            }
        }
    }

    double avgComp = (double)sumComp / n;
    double avgUs = totalUs / (repeats * n);
    csv << algName << ",existing_avg," << n << ","
        << fixed << setprecision(2) << avgComp << ",0,"
        << fixed << setprecision(3) << avgUs << endl;

    cout << left << setw(16) << algName << setw(14) << "existing_avg"
         << setw(6) << n << setw(12) << fixed << setprecision(2) << avgComp
         << setw(12) << 0 << fixed << setprecision(3) << avgUs
         << " us (maxChecks=" << maxComp << ", repeats=" << repeats << ")" << endl;

    // 2. Missing ID (worst case)
    int missingID = 999999;
    long long missComp = 0;
    totalUs = 0.0;
    int missRepeats = repeats * 10;

    for (int r = 0; r < missRepeats; r++) {
        resetCounter();
        chrono::steady_clock::time_point t1 = chrono::steady_clock::now();
        if (useBinary) {
            binarySearch(baseData, n, missingID);
        } else {
            linearSearch(baseData, n, missingID);
        }
        chrono::steady_clock::time_point t2 = chrono::steady_clock::now();
        totalUs += chrono::duration<double, micro>(t2 - t1).count();
        if (r == 0) {
            missComp = comparisons;
        }
    }

    avgUs = totalUs / missRepeats;
    csv << algName << ",missing," << n << ","
        << missComp << ",0,"
        << fixed << setprecision(3) << avgUs << endl;

    cout << left << setw(16) << algName << setw(14) << "missing"
         << setw(6) << n << setw(12) << missComp << setw(12) << 0
         << fixed << setprecision(3) << avgUs << " us (repeats=" << missRepeats << ")" << endl;
}

int main() {
    loadData("attendance_1000.txt");
    if (totalLoaded < 1000) {
        cout << "Need 1000 records in attendance_1000.txt. Run genData first." << endl;
        return 1;
    }

    ofstream csv("results.csv");
    csv << "algorithm,order,n,comparisons,moves,time_us" << endl;

    int sizes[3] = {10, 100, 1000};

    cout << left << setw(16) << "Algorithm" << setw(14) << "Order"
         << setw(6) << "n" << setw(12) << "Comparisons" << setw(12) << "Moves"
         << "Avg Time" << endl;
    cout << string(78, '-') << endl;

    for (int s = 0; s < 3; s++) {
        int n = sizes[s];

        // 1. Shuffled
        copyArray(fullData, baseData, n);
        benchmarkSort("InsertionSort", true, "shuffled", n, csv);
        benchmarkSort("SelectionSort", false, "shuffled", n, csv);

        // 2. Sorted
        insertionSort(baseData, n, 1);
        benchmarkSort("InsertionSort", true, "sorted", n, csv);
        benchmarkSort("SelectionSort", false, "sorted", n, csv);

        // Search tests on sorted data
        benchmarkSearch("LinearSearch", false, n, csv);
        benchmarkSearch("BinarySearch", true, n, csv);

        // 3. Reversed
        reverseArray(baseData, n);
        benchmarkSort("InsertionSort", true, "reversed", n, csv);
        benchmarkSort("SelectionSort", false, "reversed", n, csv);
    }

    csv.close();
    cout << "\nSaved results to results.csv." << endl;
    return 0;
}
