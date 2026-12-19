# Semantic model: advanced file operations

> Source of truth for `index.html`. Quick-artifact tier. Source: `study/03-file-operations.md`. Needed for the project's file loading.

## Central question

How does a C++ stream read a file, and how do you move its cursor to a byte you choose?

## Audience and prior knowledge

A SCSJ2013 student who has used `cin` and `cout`, but not file streams or random access.

## Entities

| Entity | Definition | Status |
|---|---|---|
| stream | `ifstream` reads, `ofstream` writes, `fstream` does both. | fact |
| cursor | The byte position where the next read starts; `tellg()` returns it. | fact |
| origin | `ios::beg`, `ios::cur`, `ios::end`: where `seekg`'s offset counts from. | fact |
| fail state | After EOF or a bad seek the stream stops working until `clear()`. | fact |

## Causal chain

```text
open → read moves the cursor forward → seekg(offset, origin) sets the cursor → EOF sets a flag → clear() before the next seekg
```

## Quantities

- File "Data Structure and Algorithm": 28 bytes. seekg(19, ios::beg) and seekg(-9, ios::end) both go to 19 ('A').
- int 65 as text: "65" = 2 bytes (36 35 hex). As binary: 4 bytes (41 00 00 00, little-endian).

## Why this form

| Operation | Simplest alternative | What it breaks |
|---|---|---|
| getline | `>>` | `>>` stops at a space: "Aina Ali" reads only "Aina" |
| pass stream by reference | by value | a stream cannot be copied: compile error |
| clear() before seekg | seekg after EOF | the stream is in a fail state; the seek does nothing |

## Scope

seekp/tellp work the same way for output and are listed only. Error codes and exceptions are left out.

## Representation decision

Stage 3: the cursor is a position on a tape; moving it by hand teaches the three origins faster than a table.
