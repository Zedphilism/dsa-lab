/* Quick checks, written in the style of past SCSJ2013 tests from the exam-trap notes in study/*.md. */
window.DSA_QUIZZES = {
  "01-intro": [
    { q: "Which item is NOT an operation on a data structure?", choices: ["Merge", "Search", "Linked list", "Sort"], answer: 2, why: "A linked list is a structure. Merge, search, and sort are operations." },
    { q: "A clinic gives each patient a ticket. Patients go in by ticket order. Which structure fits?", choices: ["Stack", "Queue", "Tree", "Graph"], answer: 1, why: "The first patient in is the first patient out. That is FIFO, a queue." },
    { q: "Which structures are non-linear?", choices: ["Stack and queue", "Array and list", "Tree and graph", "Queue and list"], answer: 2, why: "One node in a tree or graph can link to many nodes." },
    { q: "The team fixes errors after the release. Which software phase is this?", choices: ["Design", "Implementation", "Testing", "Maintenance"], answer: 3, why: "Work after release is maintenance." },
  ],
  "02-adt": [
    { q: "What is the return type of a constructor?", choices: ["void", "int", "It has no return type", "The class type"], answer: 2, why: "A constructor has no return type, not even void." },
    { q: "What does const after a member function mean?", code: "double getRadius() const;", choices: ["The return value is constant", "The function cannot change the members", "The function is static", "The object must be const"], answer: 1, why: "The function promises not to change the object's data." },
    { q: "main() runs s.radius = 5; and radius is private. What happens?", choices: ["radius becomes 5", "A compile error", "A run-time error", "Nothing"], answer: 1, why: "Only member functions can use private data. The compiler stops the build." },
    { q: "You run byValue(s) where byValue sets the radius to 9. What is s's radius after the call?", choices: ["9", "It does not change", "0", "Undefined"], answer: 1, why: "Pass by value works on a copy. The caller's object does not change." },
  ],
  "03-files": [
    { q: "A file holds 28 characters. Where is the cursor after seekg(-9, ios::end)?", choices: ["9", "19", "27", "37"], answer: 1, why: "End is position 28. 28 − 9 = 19." },
    { q: "Which flag adds data to the end of a file?", choices: ["ios::in", "ios::out", "ios::app", "ios::binary"], answer: 2, why: "ios::app writes every output at the end." },
    { q: "How must you pass a stream to a function?", choices: ["By value", "By reference", "By const value", "As a string"], answer: 1, why: "A stream cannot be copied. Pass it by reference." },
    { q: "The read hit end-of-file. What must you call before seekg?", choices: ["close()", "open()", "clear()", "flush()"], answer: 2, why: "clear() removes the eof flag. Then seekg works again." },
  ],
  "04-recursion": [
    { q: "What does this print for printIntegers(3)?", code: "void printIntegers(int n) {\n  if (n == 0) return;\n  printIntegers(n - 1);\n  cout << n << \" \";\n}", choices: ["3 2 1", "1 2 3", "3", "Nothing"], answer: 1, why: "The cout comes after the call. It runs in the return phase, so the order is ascending." },
    { q: "What is the value of factorial(4)?", choices: ["10", "16", "24", "4"], answer: 2, why: "4 × 3 × 2 × 1 = 24." },
    { q: "A recursive function has no base case. What happens?", choices: ["It returns 0", "Stack overflow", "Compile error", "It runs once"], answer: 1, why: "Each call adds a box to the call stack. The stack fills up." },
    { q: "What is the Big O of the recursive fibonacci?", choices: ["O(n)", "O(n log n)", "O(n²)", "O(2ⁿ)"], answer: 3, why: "Each call makes two calls. The tree has fewer than 2ⁿ nodes, so O(2ⁿ) is the limit." },
  ],
  "05-big-o": [
    { q: "What is the Big O of this segment?", code: "for (int i = 1; i <= n; i *= 2)\n  cout << i;", choices: ["O(1)", "O(log n)", "O(n)", "O(n²)"], answer: 1, why: "i doubles each time. It reaches n after about log₂n steps." },
    { q: "What is the Big O of this segment?", code: "for (int i = 1; i <= n; i++)\n  for (int j = 1; j <= i; j++)\n    cout << j;", choices: ["O(n)", "O(n log n)", "O(n²)", "O(2ⁿ)"], answer: 2, why: "The count is 1 + 2 + … + n = n(n+1)/2. The largest term is n²/2, so O(n²)." },
    { q: "Simplify 3 + log₃n + 4n log₃n.", choices: ["O(log n)", "O(n)", "O(n log n)", "O(4n)"], answer: 2, why: "Keep the largest term, 4n log₃n. Remove the 4 and the log base." },
    { q: "Two loops run one after the other: one is O(n), one is O(n²). What is the total?", choices: ["O(n)", "O(n²)", "O(n³)", "O(n + 2)"], answer: 1, why: "Sequences add: n + n². The larger term wins." },
  ],
  "06-simple-sort": [
    { q: "Improved bubble sort gets sorted data. What is its best case?", choices: ["O(1)", "O(n)", "O(n log n)", "O(n²)"], answer: 1, why: "One pass makes no swap. The loop stops after n − 1 comparisons." },
    { q: "How many comparisons does selection sort make on [2 4 6 8 10]?", choices: ["4", "5", "10", "25"], answer: 2, why: "It always makes n(n−1)/2 = 5 × 4 / 2 = 10 comparisons, even on sorted data." },
    { q: "Show [7 8 3 1 6] after pass 1 of bubble sort.", choices: ["3 1 6 7 8", "7 3 1 6 8", "1 3 6 7 8", "7 8 3 1 6"], answer: 1, why: "Pass 1 moves the largest item, 8, to the end: 7 3 1 6 | 8." },
    { q: "Binary search needs which condition?", choices: ["The array is sorted", "n is even", "No duplicate keys", "The key is in the array"], answer: 0, why: "Binary search removes half the range by order. Unsorted data breaks this." },
  ],
  "07-adv-sort": [
    { q: "Which sort does not change its step count when the input order changes?", choices: ["Quick sort", "Merge sort", "Improved bubble sort", "Insertion sort"], answer: 1, why: "Merge sort always splits in half and merges every level: O(n log n) in all cases." },
    { q: "Quick sort uses the first item as the pivot. Which input gives the worst case?", choices: ["Random data", "Sorted data", "All different keys", "Short arrays"], answer: 1, why: "Each partition puts every item on one side. The tree becomes a line: O(n²)." },
    { q: "After one partition, where is the pivot?", choices: ["At index 0", "In its final place", "At the middle index", "At the end"], answer: 1, why: "All smaller items are on its left and all larger items on its right." },
    { q: "Merge sort on n items has how many levels of merging?", choices: ["n", "log₂n", "n²", "1"], answer: 1, why: "Each level halves the size. You reach size 1 after log₂n halvings." },
  ],
  "08-linked-list": [
    { q: "You insert new after cur. Which order is correct?", choices: ["cur->next = new; new->next = cur->next;", "new->next = cur->next; cur->next = new;", "Either order", "new->next = cur; cur->next = new;"], answer: 1, why: "Save the link to the rest of the list first. The other order loses it and makes an orphan." },
    { q: "Which case must the insert code test first?", choices: ["Insert at back", "The list is empty (head == NULL)", "Insert in middle", "The list is full"], answer: 1, why: "With no nodes, you cannot read head->next. Set head to the new node." },
    { q: "You delete the first node. What must change?", choices: ["tail = NULL", "head = head->next", "head->next = NULL", "Nothing"], answer: 1, why: "head must point to the second node before you free the first." },
    { q: "What is the cost to reach item k in a singly linked list?", choices: ["O(1)", "O(log n)", "O(n)", "O(n²)"], answer: 2, why: "You must follow next pointers from head. There is no index." },
  ],
};
