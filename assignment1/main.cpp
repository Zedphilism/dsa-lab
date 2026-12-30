#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Attendance.h"
#include "SortSearch.h"
using namespace std;

const int MAX = 1000;
const string DATA_FILE = "attendance.txt";
const string ADMIN_PASS = "admin123";

Attendance records[MAX];
int recordCount = 0;

// --- Input and date/time helpers ---

int readInt(string message) {
    int number;
    cout << message;
    while (!(cin >> number)) {
        if (cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid number, try again: ";
    }
    cin.ignore(1000, '\n');
    return number;
}

// text cannot be empty or have a comma
string readText(string message) {
    string text;
    while (true) {
        cout << message;
        if (!getline(cin, text)) {
            exit(0);
        }
        if (text != "" && text.find(',') == string::npos) {
            return text;
        }
        cout << "Cannot be empty or have a comma." << endl;
    }
}

string getToday() {
    time_t now = time(0);
    char text[20];
    strftime(text, 20, "%Y-%m-%d", localtime(&now));
    return text;
}

string getTimeNow() {
    time_t now = time(0);
    char text[20];
    strftime(text, 20, "%H:%M", localtime(&now));
    return text;
}

bool isDigits(const string &s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

bool isValidDate(const string &d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    string yStr = d.substr(0, 4);
    string mStr = d.substr(5, 2);
    string dayStr = d.substr(8, 2);
    if (!isDigits(yStr) || !isDigits(mStr) || !isDigits(dayStr)) return false;

    int year = stoi(yStr);
    int month = stoi(mStr);
    int day = stoi(dayStr);
    if (year < 2000 || year > 2100 || month < 1 || month > 12) return false;

    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (leap && month == 2) {
        daysInMonth[1] = 29;
    }
    return day >= 1 && day <= daysInMonth[month - 1];
}

bool isValidTime(const string &t) {
    if (t == "-") return true;
    if (t.size() != 5 || t[2] != ':') return false;
    string hStr = t.substr(0, 2);
    string mStr = t.substr(3, 2);
    if (!isDigits(hStr) || !isDigits(mStr)) return false;

    int hour = stoi(hStr);
    int minute = stoi(mStr);
    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}

string readCourse() {
    while (true) {
        cout << "Courses: ";
        for (int i = 0; i < TOTAL_COURSE; i++) {
            cout << COURSES[i] << "(" << CLASS_TIME[i] << ") ";
        }
        cout << endl;
        string c = readText("Enter course code: ");
        if (findCourse(c) != -1) {
            return c;
        }
        cout << "Unknown course. Try again." << endl;
    }
}

string readDate() {
    while (true) {
        string d = readText("Enter date (YYYY-MM-DD): ");
        if (isValidDate(d)) return d;
        cout << "Invalid date. Use YYYY-MM-DD." << endl;
    }
}

string readTime() {
    while (true) {
        string t = readText("Enter time in (HH:MM or - for absent): ");
        if (isValidTime(t)) return t;
        cout << "Invalid time. Use HH:MM (00:00 to 23:59) or -." << endl;
    }
}

// --- File handling ---

bool parseLine(const string &line, Attendance &record) {
    stringstream ss(line);
    string idStr, studentID, name, course, date, timeIn;

    if (!getline(ss, idStr, ',')) return false;
    if (!getline(ss, studentID, ',')) return false;
    if (!getline(ss, name, ',')) return false;
    if (!getline(ss, course, ',')) return false;
    if (!getline(ss, date, ',')) return false;
    if (!getline(ss, timeIn)) return false;

    if (!timeIn.empty() && timeIn[timeIn.size() - 1] == '\r') {
        timeIn.erase(timeIn.size() - 1);
    }
    if (!isDigits(idStr) || studentID.empty() || name.empty()) return false;
    if (findCourse(course) == -1 || !isValidDate(date) || !isValidTime(timeIn)) {
        return false;
    }

    int recordID = stoi(idStr);
    record = Attendance(recordID, studentID, name, course, date, timeIn);
    return true;
}

void loadRecords(const string &filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "Data file not found. Starting with empty data." << endl;
        return;
    }

    string line;
    int skipped = 0;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        if (recordCount >= MAX) {
            cout << "Array is full. Remaining lines were skipped." << endl;
            break;
        }
        Attendance temp;
        if (parseLine(line, temp)) {
            records[recordCount] = temp;
            recordCount++;
        } else {
            skipped++;
        }
    }
    inFile.close();

    cout << "Loaded " << recordCount << " records.";
    if (skipped > 0) {
        cout << " Skipped " << skipped << " invalid line(s).";
    }
    cout << endl;
}

void saveRecords(const string &filename) {
    ofstream outFile(filename);
    if (!outFile) {
        cout << "Error saving to file." << endl;
        return;
    }
    for (int i = 0; i < recordCount; i++) {
        outFile << records[i].toFileLine() << endl;
    }
    outFile.close();
}

// --- Data helpers ---

int getNextRecordID() {
    int maxID = 1000;
    for (int i = 0; i < recordCount; i++) {
        if (records[i].getRecordID() > maxID) {
            maxID = records[i].getRecordID();
        }
    }
    return maxID + 1;
}

bool isDuplicate(const string &studentID, const string &course, const string &date) {
    for (int i = 0; i < recordCount; i++) {
        if (records[i].getStudentID() == studentID &&
            records[i].getCourse() == course &&
            records[i].getDate() == date) {
            return true;
        }
    }
    return false;
}

string findStudentName(const string &studentID) {
    for (int i = 0; i < recordCount; i++) {
        if (records[i].getStudentID() == studentID) {
            return records[i].getName();
        }
    }
    return "";
}

void displayHeader() {
    cout << left << setw(8) << "RecID" << setw(10) << "StudID"
         << setw(20) << "Name" << setw(12) << "Course" << setw(12) << "Date"
         << setw(8) << "TimeIn" << "Status" << endl;
    cout << string(78, '-') << endl;
}

void displayAllRecords() {
    if (recordCount == 0) {
        cout << "No attendance records found." << endl;
        return;
    }
    displayHeader();
    for (int i = 0; i < recordCount; i++) {
        records[i].display();
    }
}

double calculateAttendancePercent(const string &studentID, int &total, int &attended) {
    total = 0;
    attended = 0;
    for (int i = 0; i < recordCount; i++) {
        if (records[i].getStudentID() == studentID) {
            total++;
            string st = records[i].getStatus();
            if (st == "Present" || st == "Late") {
                attended++;
            }
        }
    }
    if (total == 0) return 0.0;
    return (attended * 100.0) / total;
}

// --- Admin actions ---

void adminAddRecord() {
    if (recordCount >= MAX) {
        cout << "Array is full. Cannot add record." << endl;
        return;
    }
    string studentID = readText("Enter student ID: ");
    string name = findStudentName(studentID);
    if (name == "") {
        name = readText("Enter student name: ");
    } else {
        cout << "Student name: " << name << endl;
    }
    string course = readCourse();
    string date = readDate();
    if (isDuplicate(studentID, course, date)) {
        cout << "Duplicate record for this student, course and date." << endl;
        return;
    }
    string timeIn = readTime();

    int newID = getNextRecordID();
    records[recordCount] = Attendance(newID, studentID, name, course, date, timeIn);
    recordCount++;
    saveRecords(DATA_FILE);
    cout << "Record added with ID " << newID << "." << endl;
}

void adminUpdateTimeIn() {
    if (recordCount == 0) {
        cout << "No attendance records found." << endl;
        return;
    }
    int id = readInt("Enter record ID to update: ");
    int idx = linearSearch(records, recordCount, id);
    if (idx == -1) {
        cout << "Record not found." << endl;
        return;
    }
    displayHeader();
    records[idx].display();
    string newTime = readTime();
    records[idx].setTimeIn(newTime);
    saveRecords(DATA_FILE);
    cout << "Record updated." << endl;
}

void adminDeleteRecord() {
    if (recordCount == 0) {
        cout << "No attendance records found." << endl;
        return;
    }
    int id = readInt("Enter record ID to delete: ");
    int idx = linearSearch(records, recordCount, id);
    if (idx == -1) {
        cout << "Record not found." << endl;
        return;
    }
    for (int i = idx; i < recordCount - 1; i++) {
        records[i] = records[i + 1];
    }
    recordCount--;
    saveRecords(DATA_FILE);
    cout << "Record deleted." << endl;
}

void adminSortRecords() {
    if (recordCount == 0) {
        cout << "No attendance records found." << endl;
        return;
    }
    cout << "Sort by: 1. Record ID  2. Student ID  3. Date" << endl;
    int key = readInt("Choice: ");
    if (key < 1 || key > 3) {
        cout << "Invalid sort choice." << endl;
        return;
    }
    resetCounter();
    insertionSort(records, recordCount, key);
    cout << "Records sorted (comparisons: " << comparisons
         << ", moves: " << moves << ")." << endl;
    displayAllRecords();
}

void adminSearchByRecordID() {
    if (recordCount == 0) {
        cout << "No attendance records found." << endl;
        return;
    }
    int id = readInt("Enter record ID to search: ");
    // binary search requires data sorted by record ID first
    insertionSort(records, recordCount, 1);
    resetCounter();
    int idx = binarySearch(records, recordCount, id);
    if (idx == -1) {
        cout << "Record not found." << endl;
        return;
    }
    displayHeader();
    records[idx].display();
}

void adminSearchByStudentID() {
    if (recordCount == 0) {
        cout << "No attendance records found." << endl;
        return;
    }
    string studentID = readText("Enter student ID to search: ");
    bool found = false;
    for (int i = 0; i < recordCount; i++) {
        if (records[i].getStudentID() == studentID) {
            if (!found) {
                displayHeader();
                found = true;
            }
            records[i].display();
        }
    }
    if (!found) {
        cout << "Record not found." << endl;
    }
}

void adminLowAttendanceList() {
    if (recordCount == 0) {
        cout << "No attendance records found." << endl;
        return;
    }
    string checked[MAX];
    int checkedCount = 0;
    bool anyLow = false;

    cout << left << setw(10) << "StudID" << setw(20) << "Name"
         << setw(12) << "Attended" << "Percentage" << endl;
    cout << string(56, '-') << endl;

    for (int i = 0; i < recordCount; i++) {
        string sid = records[i].getStudentID();
        bool seen = false;
        for (int j = 0; j < checkedCount; j++) {
            if (checked[j] == sid) {
                seen = true;
                break;
            }
        }
        if (seen) continue;
        checked[checkedCount++] = sid;

        int total = 0, attended = 0;
        double pct = calculateAttendancePercent(sid, total, attended);
        if (total > 0 && pct < 80.0) {
            anyLow = true;
            cout << left << setw(10) << sid << setw(20) << records[i].getName()
                 << setw(12) << (to_string(attended) + "/" + to_string(total))
                 << fixed << setprecision(1) << pct << "% [WARNING]" << endl;
        }
    }
    if (!anyLow) {
        cout << "No students below 80% attendance." << endl;
    }
}

// --- Student actions ---

void studentCheckIn(const string &studentID, const string &name) {
    if (recordCount >= MAX) {
        cout << "Array is full. Cannot check in." << endl;
        return;
    }
    string course = readCourse();
    string today = getToday();
    string nowTime = getTimeNow();

    if (isDuplicate(studentID, course, today)) {
        cout << "You already checked in for " << course << " today (" << today << ")." << endl;
        return;
    }
    int newID = getNextRecordID();
    records[recordCount] = Attendance(newID, studentID, name, course, today, nowTime);
    recordCount++;
    saveRecords(DATA_FILE);
    cout << "Checked in! Record ID: " << newID << ", Date: " << today
         << ", Time: " << nowTime << ", Status: " << records[recordCount - 1].getStatus() << endl;
}

void studentViewMyRecords(const string &studentID) {
    bool found = false;
    for (int i = 0; i < recordCount; i++) {
        if (records[i].getStudentID() == studentID) {
            if (!found) {
                displayHeader();
                found = true;
            }
            records[i].display();
        }
    }
    if (!found) {
        cout << "No records found for " << studentID << "." << endl;
    }
}

void studentViewMyPercent(const string &studentID) {
    int total = 0, attended = 0;
    double pct = calculateAttendancePercent(studentID, total, attended);
    if (total == 0) {
        cout << "No attendance records yet." << endl;
        return;
    }
    cout << "Attendance: " << attended << "/" << total << " ("
         << fixed << setprecision(1) << pct << "%)" << endl;
    if (pct < 80.0) {
        cout << "WARNING: Your attendance is below 80%." << endl;
    } else {
        cout << "Attendance status is satisfactory." << endl;
    }
}

// --- Menus ---

void adminMenu() {
    string pass = readText("Enter admin password: ");
    if (pass != ADMIN_PASS) {
        cout << "Wrong password." << endl;
        return;
    }
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Admin Menu ===" << endl;
        cout << "1. Add record" << endl;
        cout << "2. Display all records" << endl;
        cout << "3. Update time in" << endl;
        cout << "4. Delete record" << endl;
        cout << "5. Sort records (record ID / student ID / date)" << endl;
        cout << "6. Search by record ID" << endl;
        cout << "7. Search by student ID" << endl;
        cout << "8. Low attendance list (below 80%)" << endl;
        cout << "0. Logout" << endl;
        choice = readInt("Choice: ");

        switch (choice) {
            case 1: adminAddRecord(); break;
            case 2: displayAllRecords(); break;
            case 3: adminUpdateTimeIn(); break;
            case 4: adminDeleteRecord(); break;
            case 5: adminSortRecords(); break;
            case 6: adminSearchByRecordID(); break;
            case 7: adminSearchByStudentID(); break;
            case 8: adminLowAttendanceList(); break;
            case 0: cout << "Logged out." << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    }
}

void studentMenu() {
    string studentID = readText("Enter student ID: ");
    string name = findStudentName(studentID);
    if (name == "") {
        cout << "Student ID not found." << endl;
        return;
    }
    cout << "Welcome, " << name << " (" << studentID << ")" << endl;

    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Student Menu ===" << endl;
        cout << "1. Check in" << endl;
        cout << "2. View my records" << endl;
        cout << "3. View my attendance %" << endl;
        cout << "0. Logout" << endl;
        choice = readInt("Choice: ");

        switch (choice) {
            case 1: studentCheckIn(studentID, name); break;
            case 2: studentViewMyRecords(studentID); break;
            case 3: studentViewMyPercent(studentID); break;
            case 0: cout << "Logged out." << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    }
}

int main() {
    loadRecords(DATA_FILE);

    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Smart Attendance Tracking System (Array) ===" << endl;
        cout << "1. Admin" << endl;
        cout << "2. Student" << endl;
        cout << "0. Exit" << endl;
        choice = readInt("Choice: ");

        switch (choice) {
            case 1: adminMenu(); break;
            case 2: studentMenu(); break;
            case 0: cout << "Goodbye." << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    }
    return 0;
}
