#include <iostream>
#include <iomanip>
#include "Attendance.h"
#include "AttendanceList.h"
using namespace std;

// Doubly linked list node for memory comparison only
struct DNode {
    Attendance data;
    DNode *next;
    DNode *prev;
};

int main() {
    size_t szAtt = sizeof(Attendance);
    size_t szNode = sizeof(Node);
    size_t szDNode = sizeof(DNode);
    size_t szPtr = sizeof(Node *);

    cout << "Pointer size:         " << szPtr << " bytes" << endl;
    cout << "sizeof(Attendance):   " << szAtt << " bytes" << endl;
    cout << "sizeof(Node)  [SLL]:  " << szNode << " bytes" << endl;
    cout << "sizeof(DNode) [DLL]:  " << szDNode << " bytes" << endl;
    cout << "Extra per node (DLL - SLL): " << (szDNode - szNode) << " bytes" << endl;
    cout << endl;

    int counts[4] = {10, 30, 100, 1000};
    cout << left << setw(10) << "Records" << setw(16) << "Array (bytes)"
         << setw(16) << "SLL (bytes)" << setw(16) << "DLL (bytes)"
         << "DLL - SLL (bytes)" << endl;
    cout << string(72, '-') << endl;

    for (int i = 0; i < 4; i++) {
        int n = counts[i];
        cout << left << setw(10) << n
             << setw(16) << (szAtt * n)
             << setw(16) << (szNode * n)
             << setw(16) << (szDNode * n)
             << ((szDNode - szNode) * n) << endl;
    }

    cout << "\nNote: sizeof(string) does not include heap memory for long strings." << endl;
    return 0;
}
