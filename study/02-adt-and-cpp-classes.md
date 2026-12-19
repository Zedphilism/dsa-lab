# Chapter 2A — Abstract Data Type & C++ Classes
Source: `Data Structure and Algorithm Chapter 2A.pdf` (52 slides)

## 1. Teach me in this order
| # | Concept | Key sentence (STE) |
|---|---------|--------------------|
| 1 | Abstraction | Abstraction shows what an object does. It hides how it does it. |
| 2 | ADT | An ADT is data plus the operations on that data. |
| 3 | Information hiding | Make data `private`. Let other code use only `public` functions. |
| 4 | Encapsulation | A class puts data and functions in one unit. |
| 5 | Constructor | A constructor makes and starts an object. It has no return type. |
| 6 | Destructor | A destructor removes an object. Its name starts with `~`. |
| 7 | Parameter passing | Pass by value copies. Pass by reference shares. `const` blocks changes. |
| 8 | Array of objects | You can make an array of a class. Each cell is one object. |
| 9 | Pointer to object | Use `->` to reach a member through a pointer. |
| 10 | Header / implementation / client | `.h` declares. `.cpp` defines. `main.cpp` uses. |

## 2. Diagram
```mermaid
classDiagram
  class Sphere {
    -double radius
    +Sphere()
    +Sphere(double r)
    +setRadius(double r)
    +getRadius() double
    +area() double
    +~Sphere()
  }
```
Draw a wall: `private` data behind the wall, `public` functions in the wall as doors.

## 3. C++ code (the Sphere example from the slides)
```cpp
// Sphere.h
class Sphere {
private:
    double radius;
public:
    Sphere();                       // default constructor
    Sphere(double r);               // constructor with argument
    void   setRadius(double r);
    double getRadius() const;       // const = does not change object
    double area() const;
    ~Sphere();                      // destructor
};
// Sphere.cpp
Sphere::Sphere() : radius(1.0) {}
Sphere::Sphere(double r) { setRadius(r); }
void   Sphere::setRadius(double r) { radius = (r > 0) ? r : 1.0; }
double Sphere::getRadius() const { return radius; }
double Sphere::area() const { return 4 * 3.14159 * radius * radius; }
Sphere::~Sphere() {}
```
```cpp
void byValue(Sphere s)        { s.setRadius(9); }   // copy: caller unchanged
void byRef(Sphere &s)         { s.setRadius(9); }   // caller changes
void readOnly(const Sphere &s){ cout << s.area(); } // safe, no copy

Sphere arr[3];                 // array of objects
Sphere *p = new Sphere(2.5);   // pointer to object
cout << p->area();             // same as (*p).area()
delete p;
```

## 4. Interactive widgets
1. **Wall toggle:** click a member to try `obj.radius` from `main` → show the compiler error when it is private.
2. **Copy vs reference lab:** two memory boxes. Run `byValue` and `byRef` and watch which box changes.
3. **Object lifetime timeline:** constructor and destructor calls appear as the scope opens and closes.
4. **Pointer arrow:** drag a pointer arrow to an object; `->` highlights the member.

## 5. Exam traps
- Constructor has **no return type**, even `void`.
- `const` after a member function = function cannot change members.
- Forgetting `delete` after `new` = memory leak.
