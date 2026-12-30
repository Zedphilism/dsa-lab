#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Attendance.h"
#include "AttendanceList.h"
using namespace std;

const string DATA_FILE = "attendance.txt";
const string ADMIN_PASS = "admin123";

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

void loadRecords(AttendanceList &list, const string &filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "Data file not found. Starting with empty data." << endl;
        return;
    }

    string line;
    int skipped = 0;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        Attendance temp;
        if (parseLine(line, temp)) {
            list.addEnd(temp);
        } else {
            skipped++;
        }
    }
    inFile.close();

    cout << "Loaded " << list.getCount() << " records.";
    if (skipped > 0) {
        cout << " Skipped " << skipped << " invalid line(s).";
    }
    cout << endl;
}

void saveRecords(const AttendanceList &list, const string &filename) {
    ofstream outFile(filename);
    if (!outFile) {
        cout << "Error saving to file." << endl;
        return;
    }
    Node *current = list.getHead();
    while (current != NULL) {
        outFile << current->data.toFileLine() << endl;
        current = current->next;
    }
    outFile.close();
}

// --- Data helpers ---

int getNextRecordID(const AttendanceList &list) {
    int maxID = 1000;
    Node *current = list.getHead();
    while (current != NULL) {
        if (current->data.getRecordID() > maxID) {
            maxID = current->data.getRecordID();
        }
        current = current->next;
    }
    return maxID + 1;
}

bool isDuplicate(const AttendanceList &list, const string &studentID,
                 const string &course, const string &date) {
    Node *current = list.getHead();
    while (current != NULL) {
        if (current->data.getStudentID() == studentID &&
            current->data.getCourse() == course &&
            current->data.getDate() == date) {
            return true;
        }
        current = current->next;
    }
    return false;
}

string findStudentName(const AttendanceList &list, const string &studentID) {
    Node *current = list.getHead();
    while (current != NULL) {
        if (current->data.getStudentID() == studentID) {
            return current->data.getName();
        }
        current = current->next;
    }
    return "";
}

void displayHeader() {
    cout << left << setw(8) << "RecID" << setw(10) << "StudID"
         << setw(20) << "Name" << setw(12) << "Course" << setw(12) << "Date"
         << setw(8) << "TimeIn" << "Status" << endl;
    cout << string(78, '-') << endl;
}

void displayAllRecords(const AttendanceList &list) {
    if (list.isEmpty()) {
        cout << "No attendance records found." << endl;
        return;
    }
    displayHeader();
    list.display();
}

double calculateAttendancePercent(const AttendanceList &list, const string &studentID,
                                  int &total, int &attended) {
    total = 0;
    attended = 0;
    Node *current = list.getHead();
    while (current != NULL) {
        if (current->data.getStudentID() == studentID) {
            total++;
            string st = current->data.getStatus();
            if (st == "Present" || st == "Late") {
                attended++;
            }
        }
        current = current->next;
    }
    if (total == 0) return 0.0;
    return (attended * 100.0) / total;
}

// --- Admin actions ---

void adminAddRecord(AttendanceList &list) {
    string studentID = readText("Enter student ID: ");
    string name = findStudentName(list, studentID);
    if (name == "") {
        name = readText("Enter student name: ");
    } else {
        cout << "Student name: " << name << endl;
    }
    string course = readCourse();
    string date = readDate();
    if (isDuplicate(list, studentID, course, date)) {
        cout << "Duplicate record for this student, course and date." << endl;
        return;
    }
    string timeIn = readTime();

    cout << "Insert at: 1. Front  2. End  3. Position" << endl;
    int where = readInt("Choice: ");
    int newID = getNextRecordID(list);
    Attendance item(newID, studentID, name, course, date, timeIn);

    if (where == 1) {
        list.addFront(item);
    } else if (where == 2) {
        list.addEnd(item);
    } else if (where == 3) {
        int pos = readInt("Enter position (1 to " + to_string(list.getCount() + 1) + "): ");
        if (!list.addAt(item, pos)) {
            cout << "Invalid position. Record not added." << endl;
            return;
        }
    } else {
        cout << "Invalid insert choice. Record not added." << endl;
        return;
    }

    saveRecords(list, DATA_FILE);
    cout << "Record added with ID " << newID << "." << endl;
}

void adminUpdateTimeIn(AttendanceList &list) {
    if (list.isEmpty()) {
        cout << "No attendance records found." << endl;
        return;
    }
    int id = readInt("Enter record ID to update: ");
    Node *node = list.search(id);
    if (node == NULL) {
        cout << "Record not found." << endl;
        return;
    }
    displayHeader();
    node->data.display();
    string newTime = readTime();
    node->data.setTimeIn(newTime);
    saveRecords(list, DATA_FILE);
    cout << "Record updated." << endl;
}

void adminDeleteRecord(AttendanceList &list) {
    if (list.isEmpty()) {
        cout << "No attendance records found." << endl;
        return;
    }
    int id = readInt("Enter record ID to delete: ");
    if (!list.deleteNode(id)) {
        cout << "Record not found." << endl;
        return;
    }
    saveRecords(list, DATA_FILE);
    cout << "Record deleted." << endl;
}

void adminSortRecords(AttendanceList &list) {
    if (list.isEmpty()) {
        cout << "No attendance records found." << endl;
        return;
    }
    cout << "Sort by: 1. Record ID  2. Student ID  3. Date" << endl;
    int key = readInt("Choice: ");
    if (key < 1 || key > 3) {
        cout << "Invalid sort choice." << endl;
        return;
    }
    list.selectionSort(key);
    cout << "Records sorted." << endl;
    displayAllRecords(list);
}

void adminSearchByRecordID(const AttendanceList &list) {
    if (list.isEmpty()) {
        cout << "No attendance records found." << endl;
        return;
    }
    int id = readInt("Enter record ID to search: ");
    Node *node = list.search(id);
    if (node == NULL) {
        cout << "Record not found." << endl;
        return;
    }
    displayHeader();
    node->data.display();
}

void adminSearchByStudentID(const AttendanceList &list) {
    if (list.isEmpty()) {
        cout << "No attendance records found." << endl;
        return;
    }
    string studentID = readText("Enter student ID to search: ");
    bool found = false;
    Node *current = list.getHead();
    while (current != NULL) {
        if (current->data.getStudentID() == studentID) {
            if (!found) {
                displayHeader();
                found = true;
            }
            current->data.display();
        }
        current = current->next;
    }
    if (!found) {
        cout << "Record not found." << endl;
    }
}

void adminLowAttendanceList(const AttendanceList &list) {
    if (list.isEmpty()) {
        cout << "No attendance records found." << endl;
        return;
    }
    bool anyLow = false;
    cout << left << setw(10) << "StudID" << setw(20) << "Name"
         << setw(12) << "Attended" << "Percentage" << endl;
    cout << string(56, '-') << endl;

    Node *current = list.getHead();
    while (current != NULL) {
        string sid = current->data.getStudentID();
        bool seen = false;
        Node *check = list.getHead();
        while (check != current) {
            if (check->data.getStudentID() == sid) {
                seen = true;
                break;
            }
            check = check->next;
        }
        if (!seen) {
            int total = 0, attended = 0;
            double pct = calculateAttendancePercent(list, sid, total, attended);
            if (total > 0 && pct < 80.0) {
                anyLow = true;
                cout << left << setw(10) << sid << setw(20) << current->data.getName()
                     << setw(12) << (to_string(attended) + "/" + to_string(total))
                     << fixed << setprecision(1) << pct << "% [WARNING]" << endl;
            }
        }
        current = current->next;
    }
    if (!anyLow) {
        cout << "No students below 80% attendance." << endl;
    }
}

// --- Student actions ---

void studentCheckIn(AttendanceList &list, const string &studentID, const string &name) {
    string course = readCourse();
    string today = getToday();
    string nowTime = getTimeNow();

    if (isDuplicate(list, studentID, course, today)) {
        cout << "You already checked in for " << course << " today (" << today << ")." << endl;
        return;
    }
    int newID = getNextRecordID(list);
    Attendance item(newID, studentID, name, course, today, nowTime);
    list.addEnd(item);
    saveRecords(list, DATA_FILE);
    cout << "Checked in! Record ID: " << newID << ", Date: " << today
         << ", Time: " << nowTime << ", Status: " << item.getStatus() << endl;
}

void studentViewMyRecords(const AttendanceList &list, const string &studentID) {
    bool found = false;
    Node *current = list.getHead();
    while (current != NULL) {
        if (current->data.getStudentID() == studentID) {
            if (!found) {
                displayHeader();
                found = true;
            }
            current->data.display();
        }
        current = current->next;
    }
    if (!found) {
        cout << "No records found for " << studentID << "." << endl;
    }
}

void studentViewMyPercent(const AttendanceList &list, const string &studentID) {
    int total = 0, attended = 0;
    double pct = calculateAttendancePercent(list, studentID, total, attended);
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

void adminMenu(AttendanceList &list) {
    string pass = readText("Enter admin password: ");
    if (pass != ADMIN_PASS) {
        cout << "Wrong password." << endl;
        return;
    }
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Admin Menu (Linked List) ===" << endl;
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
            case 1: adminAddRecord(list); break;
            case 2: displayAllRecords(list); break;
            case 3: adminUpdateTimeIn(list); break;
            case 4: adminDeleteRecord(list); break;
            case 5: adminSortRecords(list); break;
            case 6: adminSearchByRecordID(list); break;
            case 7: adminSearchByStudentID(list); break;
            case 8: adminLowAttendanceList(list); break;
            case 0: cout << "Logged out." << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    }
}

void studentMenu(AttendanceList &list) {
    string studentID = readText("Enter student ID: ");
    string name = findStudentName(list, studentID);
    if (name == "") {
        cout << "Student ID not found." << endl;
        return;
    }
    cout << "Welcome, " << name << " (" << studentID << ")" << endl;

    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Student Menu (Linked List) ===" << endl;
        cout << "1. Check in" << endl;
        cout << "2. View my records" << endl;
        cout << "3. View my attendance %" << endl;
        cout << "0. Logout" << endl;
        choice = readInt("Choice: ");

        switch (choice) {
            case 1: studentCheckIn(list, studentID, name); break;
            case 2: studentViewMyRecords(list, studentID); break;
            case 3: studentViewMyPercent(list, studentID); break;
            case 0: cout << "Logged out." << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    }
}

int main() {
    AttendanceList list;
    loadRecords(list, DATA_FILE);

    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Smart Attendance Tracking System (Linked List) ===" << endl;
        cout << "1. Admin" << endl;
        cout << "2. Student" << endl;
        cout << "0. Exit" << endl;
        choice = readInt("Choice: ");

        switch (choice) {
            case 1: adminMenu(list); break;
            case 2: studentMenu(list); break;
            case 0: cout << "Goodbye." << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    }
    return 0;
}
