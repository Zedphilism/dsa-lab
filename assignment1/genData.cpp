#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "Attendance.h"
using namespace std;

const int N = 1000;
const unsigned int SEED = 2026;

int ids[N];

int main() {
    srand(SEED);

    for (int i = 0; i < N; i++) {
        ids[i] = 1001 + i;
    }

    // Fisher-Yates shuffle with fixed seed for repeatable data
    for (int i = N - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = ids[i];
        ids[i] = ids[j];
        ids[j] = temp;
    }

    const string names[6] = {
        "Ali Bin Abu", "Siti Aminah", "Ahmad Faiz",
        "Nurul Huda", "Tan Wei Ming", "Priya Devi"
    };
    const string sids[6] = {"S001", "S002", "S003", "S004", "S005", "S006"};
    const string times[3][4] = {
        {"08:00", "08:12", "08:25", "-"},
        {"10:02", "10:15", "10:22", "-"},
        {"14:00", "14:10", "14:28", "-"}
    };

    ofstream outFile("attendance_1000.txt");
    if (!outFile) {
        cout << "Failed to create attendance_1000.txt." << endl;
        return 1;
    }

    for (int i = 0; i < N; i++) {
        int s = i % 6;
        int c = i % TOTAL_COURSE;
        int day = (i % 28) + 1;
        int month = ((i / 28) % 12) + 1;
        string mStr = (month < 10 ? "0" : "") + to_string(month);
        string dStr = (day < 10 ? "0" : "") + to_string(day);
        string date = "2026-" + mStr + "-" + dStr;
        string t = times[c][rand() % 4];

        Attendance a(ids[i], sids[s], names[s], COURSES[c], date, t);
        outFile << a.toFileLine() << endl;
    }
    outFile.close();

    cout << "Generated " << N << " records in attendance_1000.txt (seed " << SEED << ")." << endl;
    return 0;
}
