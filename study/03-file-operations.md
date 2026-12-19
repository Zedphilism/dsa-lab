# Chapter 2B — Advanced File Operations
Source: `Data Structure and Algorithm Chapter 2B.pdf` (44 slides). Directly needed for the **group project** (load/save text file).

## 1. Teach me in this order
| # | Concept | Key sentence (STE) |
|---|---------|--------------------|
| 1 | Streams | `ifstream` reads. `ofstream` writes. `fstream` does both. |
| 2 | Open modes | Use flags: `ios::in`, `ios::out`, `ios::app`, `ios::binary`. Join them with `\|`. |
| 3 | Pass stream to function | Always pass a stream **by reference**. |
| 4 | Text read | `>>` stops at a space. `getline` reads a full line. |
| 5 | Char I/O | `get(ch)` reads one char. `put(ch)` writes one char. |
| 6 | Binary files | `read` and `write` move raw bytes. |
| 7 | Random access | `seekg/seekp` move the position. `tellg/tellp` show it. |

## 2. Diagram
A file is a tape of bytes with a **cursor**:
```
 D a t a _ S t r u c t u r e _ a n d _ A l g o r i t h m
 0                                  ^ tellg()=19
 seekg(19, ios::beg)  ==  seekg(-9, ios::end)   (file size 28)
```
Interactive: drag the cursor; show `beg / cur / end` as three origin choices.

## 3. C++ code
```cpp
ifstream in("data.txt");
if (!in) { cerr << "Cannot open"; return 1; }
string name; int score;
while (getline(in, name, ',') && (in >> score)) {  // CSV: name,score
    in.ignore();                                    // skip '\n'
    cout << name << " " << score << "\n";
}
```
```cpp
void readAll(ifstream &f) { string s; while (getline(f, s)) cout << s << "\n"; } // by reference!
```
```cpp
// Binary: write and read a struct
struct Rec { int id; char name[20]; };
Rec r{1, "Aina"};
fstream out("rec.dat", ios::out | ios::binary);
out.write(reinterpret_cast<char*>(&r), sizeof(r));
out.close();
fstream in2("rec.dat", ios::in | ios::binary);
in2.read(reinterpret_cast<char*>(&r), sizeof(r));
```
```cpp
// Random access: file size
f.seekg(0L, ios::end);
long size = f.tellg();
f.clear();                  // clear eof BEFORE seeking again
f.seekg(0L, ios::beg);
```

## 4. Interactive widgets
1. **Cursor tape:** type `seekg(n, mode)` and see the cursor jump.
2. **`>>` vs `getline`:** type an input line; show how each splits it.
3. **Text vs binary viewer:** show the same `int 65` as `"65"` (2 bytes) versus `41 00 00 00` (4 bytes).

## 5. Exam traps
- `seekg` is for input streams, `seekp` for output. Test 1 (2022) asks `seekg(-9, ios::end)`.
- After EOF, call `clear()` before `seekg`.
- Binary I/O of non-`char` data needs a cast to `char*`.
