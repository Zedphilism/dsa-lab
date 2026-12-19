# Implementation Plan — Interactive DSA Learning Page

Goal: one static HTML site (no server) where you **manipulate** each DSA concept, in 3Blue1Brown style, with **C++ code beside every output**. Content comes from the guides `01`–`08` in this folder.

## 1. Decisions
| Topic | Choice |
|-------|--------|
| Stack | Plain HTML + CSS + JS modules. No build step. Open `index.html` directly. |
| Animation | SVG + `requestAnimationFrame`. Optional GSAP (CDN) for easing. |
| Code view | `<pre>` with a tiny custom highlighter. Line highlighting is driven by the engine. |
| Math | KaTeX (CDN) for Big O formulas. |
| Execution | **Not real C++.** Each algorithm is re-written in JS as a *generator* that `yield`s `{line, state}` after each C++ line. The code panel shows the original C++ and highlights the `line` value. |
| Offline | Vendor KaTeX/GSAP into `/vendor` so it works without internet. |

## 2. Look and feel (3Blue1Brown style)
- Background `#0b0f1a` (near black), text `#e8e8e8`.
- Palette: blue `#58c4dd`, yellow `#ffff00`, green `#83c167`, red `#fc6255`, gold `#f0ac5f`.
- Shapes drawn on a dark canvas: thin strokes, rounded boxes, smooth `ease-in-out` (300–600 ms).
- One idea per screen. A caption line under the visual, like a narrator.
- Math/labels in a serif font; code in `JetBrains Mono` / `Consolas`.

## 3. ASD-STE100 writing rules (apply to every on-screen text)
1. Max 20 words per sentence (25 in explanation text, 20 in steps).
2. One instruction per sentence. Use imperative: "Click **Next**."
3. Active voice. Simple present tense.
4. Use one word for one meaning: *swap* (never exchange/interchange), *node*, *pointer*, *pass*.
5. Use articles (*the*, *a*). Do not skip them.
6. Do not use idioms or phrasal verbs when a plain verb works.
7. Put warnings before the step: **Warning:** Save `prev` before you move `cur`.
8. Keep a glossary file (`glossary.json`) and load terms from it in tooltips.

## 4. Layout of every lesson page
```
┌───────────────────────────────────────────────────────────┐
│ Sidebar (chapters)  │  Title + 1-line goal                │
│ 01 Intro            ├──────────────────┬──────────────────┤
│ 02 ADT & Classes    │  VISUAL (SVG)    │  C++ CODE        │
│ ...                 │  user controls   │  active line ▶   │
│ 08 Linked lists     ├──────────────────┴──────────────────┤
│                     │  Narration caption (STE)            │
│                     │  [◀ Step] [▶ Step] [⟲] speed ▁▃▅    │
│                     │  Variables panel (i, j, cur, prev)  │
│                     │  Quick check (1 question)           │
└───────────────────────────────────────────────────────────┘
```
Rule: **code is always next to the output**. On narrow screens, stack the code under the visual.

## 5. File structure
```
Dsalab/web/
  index.html            # chapter menu + progress
  css/theme.css         # palette, layout
  js/core/engine.js     # step engine (generators, play/pause/step/back)
  js/core/codeview.js   # code panel + line highlight
  js/core/svgkit.js     # draw box, arrow, bar, node with animation
  js/core/quiz.js       # quick-check component
  js/lessons/01-intro.js … 08-linked-list.js
  data/glossary.json
  data/quizzes.json     # from past test questions
  vendor/               # katex, gsap
```

## 6. Core engine design
```js
// every algorithm is a generator
function* bubbleSort(a){            // maps to C++ line numbers
  for (let p=1; p<a.length; p++){
    yield {line:3, a, i:null};
    for (let i=0;i<a.length-p;i++){
      yield {line:5, a, cmp:[i,i+1]};            // compare
      if (a[i]>a[i+1]){ [a[i],a[i+1]]=[a[i+1],a[i]];
        yield {line:6, a, swap:[i,i+1]}; }       // swap
    }
  }
}
```
Engine keeps a **history array** of snapshots, so `◀ Step` works. Counters (`comparisons`, `swaps`, `calls`) are updated from yielded events.

## 7. Lesson spec (what to build in each lesson)
| File | Visual | User can manipulate | Code panel shows |
|------|--------|---------------------|------------------|
| 01 intro | Stack/queue boxes; structure tree | push/pop/enqueue/dequeue; drag scenarios to structures | `push/pop`, `struct Person` |
| 02 ADT | Class box with private wall | toggle private/public; pass by value vs ref | Sphere.h / .cpp |
| 03 files | Byte tape + cursor | `seekg(n, mode)`; text vs binary | `ifstream`, `getline`, `seekg` |
| 04 recursion | Call-stack boxes, fib tree | input `n`; remove base case; move `cout` | `factorial`, `fibonacci`, `gcd` |
| 05 Big O | Growth curves; step counter | edit loop code; slider `n` | loop snippets |
| 06 simple sort | Bars + counters | pick algorithm / input type / custom list; step mode | bubble / selection / insertion / binary search |
| 07 adv sort | Split-merge tree; pivot partition | choose pivot; feed sorted data | `mergeSort`, `partition` |
| 08 linked list | Nodes and arrows | drag-rewire pointers; choose insert case; array vs list shifter | `insertSorted`, `deleteNode` |

## 8. Build phases
| Phase | Work | Done when |
|-------|------|-----------|
| 1 | `theme.css`, layout shell, sidebar, `svgkit`, `codeview` | Empty lesson page shows visual + code side by side |
| 2 | Step engine (play, pause, step, back, speed) | Bubble sort steps forward and back with line highlight |
| 3 | Lessons 06 and 07 (sorting) | Counters match hand calculation for `[7 8 3 1 6]` |
| 4 | Lessons 04 and 05 (recursion, Big O) | Fib call count = 2ⁿ trend; loop counter matches formula |
| 5 | Lesson 08 (linked list) | All 4 insert cases and delete work; orphan warning appears |
| 6 | Lessons 01, 02, 03 | Each has at least 2 manipulable widgets |
| 7 | Quizzes from past tests, glossary tooltips, progress in `localStorage` | Quiz score persists after reload |
| 8 | QA | Checklist below passes |

## 9. Acceptance checklist
- [ ] Every example shows C++ code next to the output.
- [ ] Highlighted line always matches the visual step.
- [ ] Every lesson has at least one input the user can change.
- [ ] Step-back works in every animation.
- [ ] All on-screen sentences follow the STE rules (spot-check with word count ≤ 20).
- [ ] Sorting counters equal hand-computed values (bubble `[7 8 3 1 6]`, selection `[2 4 6 8 10]`).
- [ ] Works offline in Chrome and Edge. Keyboard: `←`/`→` step, `Space` play.
- [ ] Reduced-motion setting disables animation but keeps step mode.

## 10. Study order and time plan
1. Big O (05) → needed for everything else.
2. Simple sort (06) + advanced sort (07) → project Assignment 1.
3. ADT/classes (02) + files (03) → project structure and file loading.
4. Linked list (08) → project Assignment 2 and Test 2.
5. Recursion (04) → merge/quick sort, trace questions.
6. Intro (01) → objective questions.

## 11. Past-test coverage (use for quizzes)
- Objective: data-structure definitions, linear vs non-linear, scenarios (queue/stack), software phases, `seekg` position, Big O of code segments.
- Structured: trace recursion, sort passes, Big O step counting, class + linked list programming (Test 2).
- Project (SCSE2103): arrays + file load + sort + search + efficiency table (Assignment 1); linked list version (Assignment 2).
