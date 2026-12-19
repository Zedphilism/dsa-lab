# Chapter 7 — Linked Lists
Source: `DSA-Chapter 7 - Linked List.pdf` (49 slides). Needed for **Group Project Assignment 2** and Test 2 (build `List` class with head/tail).

## 1. Teach me in this order
| # | Concept | Key sentence (STE) |
|---|---------|--------------------|
| 1 | Array problem | An array has a fixed size. Insert or delete in the middle shifts many items. |
| 2 | Node | A node holds data and a pointer to the next node. |
| 3 | Head | `head` points to the first node. The last node points to `NULL`. |
| 4 | Types | Singly, doubly, circular, circular doubly, sorted, unsorted. |
| 5 | Traverse | Start at `head`. Follow `next` until `NULL`. |
| 6 | Insert | 4 cases: empty list, front, back, middle. |
| 7 | Delete | Find the node. Link its previous node to its next node. Then free it. |
| 8 | Destructor | Delete every node, or memory leaks. |
| 9 | Compare | Array = random access O(1), costly insert. List = O(n) access, cheap insert. |

## 2. Diagram
```
head → [7|•]→[5|•]→[3|•]→NULL         insert 6 after 7:
        1. new->next = cur->next       2. cur->next = new      (ORDER MATTERS)
```
Doubly: `NULL ← [A] ⇄ [B] ⇄ [C] → NULL`. Show 4 pointer changes for a middle insert.

## 3. C++ code
```cpp
struct Node { double data; Node *next; };
class List {
    Node *head;
public:
    List() : head(NULL) {}
    ~List() { while (head) { Node *t = head; head = head->next; delete t; } }
    bool isEmpty() const { return head == NULL; }

    Node* insertSorted(double x) {                   // keeps ascending order
        Node *cur = head, *prev = NULL;
        while (cur && x > cur->data) { prev = cur; cur = cur->next; }
        Node *n = new Node{x, NULL};
        if (!prev) { n->next = head; head = n; }     // empty or front
        else       { n->next = prev->next; prev->next = n; }  // middle or back
        return n;
    }
    int findNode(double x) {                         // position or 0
        int i = 1;
        for (Node *c = head; c; c = c->next, i++) if (c->data == x) return i;
        return 0;
    }
    int deleteNode(double x) {
        Node *cur = head, *prev = NULL; int i = 1;
        while (cur && cur->data != x) { prev = cur; cur = cur->next; i++; }
        if (!cur) return 0;
        if (prev) prev->next = cur->next; else head = cur->next;
        delete cur; return i;
    }
    void display() const {
        int n = 0;
        for (Node *c = head; c; c = c->next, n++) cout << c->data << " ";
        cout << "\nNodes: " << n << "\n";
    }
};
```
Doubly-linked node for Test 2 style tasks: `struct N { string name; float cpa; N *next, *prev; };` with `head` and `tail`.

## 4. Interactive widgets
1. **Pointer surgery board:** drag arrows to rewire `next`. Wrong order → node becomes orphan (red, "memory leak").
2. **Insert-case selector:** pick empty / front / back / middle; see the matching `if` branch light up in code.
3. **Array vs list shifter:** insert at index 3; array shows items sliding right, list shows only 2 arrows changing; counter of moves.
4. **Type switcher:** singly → doubly → circular; show the pointers each type adds.
5. **Practice:** implement `task1…task6` style (add head, add tail, print, delete head, insert at position, reverse).

## 5. Exam traps
- `prev` must be saved **before** moving `cur`.
- Handle `head == NULL` first.
- Deleting the head needs `head = head->next`.
- In a doubly list update both `next` and `prev`, and update `tail` when inserting or deleting at the end.
