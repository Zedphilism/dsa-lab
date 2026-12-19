# Semantic model: abstract data types and C++ classes

> Source of truth for `index.html`. Quick-artifact tier. Source: `study/02-adt-and-cpp-classes.md` (Sphere example).

## Central question

How does a C++ class hide its data behind public functions, and what happens to an object when you pass it, create it, and destroy it?

## Audience and prior knowledge

A SCSJ2013 student who knows functions and structs, but not access control or object lifetime.

## Entities

| Entity | Definition | Status |
|---|---|---|
| ADT | Data plus the operations on that data, used without knowing how they work. | fact |
| private / public | private members are visible only to member functions; public members to any code. | fact |
| constructor / destructor | Runs when an object starts / ends; no return type. | fact |
| pass by value / reference | Value copies the object; reference shares the caller's object. | fact |

## Causal chain

```text
private data → only member functions change it → setRadius can reject bad values → the object stays valid
```

## Quantities

- Sphere(2.0) area = 4·π·r² = 50.27; Sphere(2.5) area = 78.54; default radius 1.0.
- setRadius(9) inside byValue: caller radius stays 2; inside byRef: caller radius becomes 9.
- Scope `{ Sphere b(3.0); Sphere arr[2]; }`: 3 constructors, then 3 destructors in reverse order.

## Why this form

| Operation | Simplest alternative | What it breaks |
|---|---|---|
| private radius + setRadius | public radius | main can write radius = −4; area is then nonsense |
| const Sphere & | pass by value | copies the whole object for a read-only use |
| delete p | no delete | the heap object is never destroyed: memory leak |

## Scope

Inheritance, copy constructors, and operator overloading are left out.

## Representation decision

Stage 3: access errors and lifetime order are events in time; the reader learns them by causing them.
