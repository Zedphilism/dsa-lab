#ifndef ATTENDANCELIST_H
#define ATTENDANCELIST_H

#include "Attendance.h"

struct Node {
    Attendance data;
    Node *next;
};

class AttendanceList {
private:
    Node *head;
    Node *tail;
    int count;

    // the list owns its nodes, so copying is not allowed
    AttendanceList(const AttendanceList &);
    AttendanceList &operator=(const AttendanceList &);

    bool isGreater(const Attendance &a, const Attendance &b, int key) const {
        if (key == 1) {
            return a.getRecordID() > b.getRecordID();
        } else if (key == 2) {
            return a.getStudentID() > b.getStudentID();
        }
        return a.getDate() > b.getDate();
    }

public:
    AttendanceList() {
        head = NULL;
        tail = NULL;
        count = 0;
    }

    ~AttendanceList() {
        while (head != NULL) {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool isEmpty() const { return head == NULL; }
    int getCount() const { return count; }
    Node *getHead() const { return head; }

    void addFront(const Attendance &a) {
        Node *newNode = new Node;
        newNode->data = a;
        newNode->next = head;
        head = newNode;
        if (tail == NULL) {
            tail = newNode;
        }
        count++;
    }

    void addEnd(const Attendance &a) {
        Node *newNode = new Node;
        newNode->data = a;
        newNode->next = NULL;
        if (head == NULL) {
            head = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;
        count++;
    }

    // position starts from 1
    bool addAt(const Attendance &a, int pos) {
        if (pos < 1 || pos > count + 1) {
            return false;
        }
        if (pos == 1) {
            addFront(a);
            return true;
        }
        if (pos == count + 1) {
            addEnd(a);
            return true;
        }
        Node *current = head;
        for (int i = 1; i < pos - 1; i++) {
            current = current->next;
        }
        Node *newNode = new Node;
        newNode->data = a;
        newNode->next = current->next;
        current->next = newNode;
        count++;
        return true;
    }

    // return NULL if not found
    Node *search(int id) const {
        Node *current = head;
        while (current != NULL) {
            if (current->data.getRecordID() == id) {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

    bool deleteNode(int id) {
        Node *current = head;
        Node *prev = NULL;
        while (current != NULL && current->data.getRecordID() != id) {
            prev = current;
            current = current->next;
        }
        if (current == NULL) {
            return false;
        }
        if (prev == NULL) {
            head = current->next;
        } else {
            prev->next = current->next;
        }
        if (current == tail) {
            tail = prev;
        }
        delete current;
        count--;
        return true;
    }

    // selection sort: swaps data only, pointers stay unchanged
    void selectionSort(int key) {
        for (Node *i = head; i != NULL && i->next != NULL; i = i->next) {
            Node *smallest = i;
            for (Node *j = i->next; j != NULL; j = j->next) {
                if (isGreater(smallest->data, j->data, key)) {
                    smallest = j;
                }
            }
            if (smallest != i) {
                Attendance temp = i->data;
                i->data = smallest->data;
                smallest->data = temp;
            }
        }
    }

    void display() const {
        if (isEmpty()) {
            cout << "List is empty." << endl;
            return;
        }
        Node *current = head;
        while (current != NULL) {
            current->data.display();
            current = current->next;
        }
    }
};

#endif
