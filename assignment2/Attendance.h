#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int LATE_LIMIT = 15;   // minutes
const int TOTAL_COURSE = 3;
const string COURSES[TOTAL_COURSE] = {"SCSE2103", "SECR1013", "SECI1013"};
const string CLASS_TIME[TOTAL_COURSE] = {"08:00", "10:00", "14:00"};

// change "08:15" to 495 minutes
int toMinutes(string t) {
    int hour = stoi(t.substr(0, 2));
    int minute = stoi(t.substr(3, 2));
    return hour * 60 + minute;
}

// return index of the course, -1 if not found
int findCourse(string course) {
    for (int i = 0; i < TOTAL_COURSE; i++) {
        if (COURSES[i] == course) {
            return i;
        }
    }
    return -1;
}

class Attendance {
private:
    int recordID;
    string studentID;
    string name;
    string course;
    string date;
    string timeIn;   // "-" means absent

public:
    Attendance() {
        recordID = 0;
        timeIn = "-";
    }

    Attendance(int r, string s, string n, string c, string d, string t) {
        recordID = r;
        studentID = s;
        name = n;
        course = c;
        date = d;
        timeIn = t;
    }

    int getRecordID() const { return recordID; }
    string getStudentID() const { return studentID; }
    string getName() const { return name; }
    string getCourse() const { return course; }
    string getDate() const { return date; }
    string getTimeIn() const { return timeIn; }

    void setTimeIn(string t) { timeIn = t; }

    string getStatus() const {
        if (timeIn == "-") {
            return "Absent";
        }
        int index = findCourse(course);
        if (index == -1) {
            return "Unknown";
        }
        int late = toMinutes(timeIn) - toMinutes(CLASS_TIME[index]);
        if (late > LATE_LIMIT) {
            return "Late";
        }
        return "Present";
    }

    void display() const {
        cout << left << setw(8) << recordID << setw(10) << studentID
             << setw(20) << name << setw(12) << course << setw(12) << date
             << setw(8) << timeIn << getStatus() << endl;
    }

    string toFileLine() const {
        return to_string(recordID) + "," + studentID + "," + name + "," +
               course + "," + date + "," + timeIn;
    }
};

#endif
