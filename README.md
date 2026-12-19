# DSA Lab

Interactive lessons for SCSJ2013 Data Structures and Algorithms. Each lesson lets you step through an algorithm, with the C++ line that runs highlighted beside the picture. Styled after 3Blue1Brown.

**Live site:** https://zedphilism.github.io/dsa-lab/

| Lesson | Topic | You can |
|---|---|---|
| 01 | [Intro](explainers/01-intro/index.html) | match scenarios to structures, stack/queue sandbox |
| 02 | [ADT & classes](explainers/02-adt/index.html) | toggle private/public, pass by value vs reference, object lifetime |
| 03 | [File operations](explainers/03-files/index.html) | move a cursor with `seekg`, `>>` vs `getline`, text vs binary |
| 04 | [Recursion](explainers/04-recursion/index.html) | call-stack stepper, stack overflow, Fibonacci call counter |
| 05 | [Big O](explainers/05-big-o/index.html) | build loops and count steps, compare growth curves |
| 06 | [Simple sorting](explainers/06-simple-sort/index.html) | step bubble / selection / insertion sort, binary search, efficiency table |
| 07 | [Advanced sorting](explainers/07-adv-sort/index.html) | play the merge sort tree, pick quick sort pivots, race the sorts |
| 08 | [Linked lists](explainers/08-linked-list/index.html) | insert/delete with prev and cur, pointer surgery |

Keys: `←` `→` step, `Space` play. Works offline: open `index.html` from a local copy. No build step.

## Layout

- `core/` shared step engine, code panel, and theme
- `data/` glossary and quick-check questions
- `explainers/<lesson>/` each page, with `model.md` / `model.yaml`, the semantic model it is checked against by [Explainer](https://github.com/ifrit98/Explainer) (`explainer check`)
- `study/` the study guides the lessons come from, and the implementation plan
