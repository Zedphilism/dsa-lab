# Semantic model: linked lists

> Source of truth for `index.html`. Quick-artifact tier. Source: `study/08-linked-lists.md`. Needed for Assignment 2 and Test 2.

## Central question

How does a linked list insert and delete by changing pointers, and which pointer order keeps every node reachable?

## Audience and prior knowledge

A SCSJ2013 student who knows arrays, structs, `new`/`delete`, and pointers (lesson 02).

## Entities

| Entity | Definition | Status |
|---|---|---|
| node | Data plus a pointer `next` to the next node. | fact |
| head | Pointer to the first node; NULL when the list is empty. | fact |
| prev / cur | Two pointers that walk the list; prev stays one node behind cur. | fact |
| orphan | A node that no pointer reaches; its memory leaks. | fact |

## Causal chain

```text
walk with prev and cur → find the place → new->next = prev->next (keep the rest) → prev->next = new (link in)
```

## Quantities

- Insert into a sorted list: 4 cases (empty, front, middle, back); two `if` branches cover them.
- Array insert at index k in n items: n − k moves. List insert: 2 pointer changes after an O(k) walk.
- Example list `head → 7 → 5 → 3 → NULL`, insert 6 after 7.

## Why this form

| Operation | Simplest alternative | What it breaks |
|---|---|---|
| set new->next first | set cur->next first | cur->next is lost: 5 and 3 become orphans |
| keep prev | only cur | at the place, you cannot change the node before cur |
| test `!prev` | always use prev->next | empty list or front insert: prev is NULL, crash |

## Scope

Doubly and circular lists: shown as diagrams only. Templates and the STL list are left out.

## Representation decision

Stage 3. The order of two pointer assignments is the whole lesson; seeing the orphan appear is faster than reading about it.
