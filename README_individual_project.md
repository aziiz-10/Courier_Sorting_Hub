# Courier Sorting Hub

**Course:** CS212 – Data Structures (Fall 2026–2027), CRN 7235
**University:** Misr University for Science & Technology (MUST) – College of Information Technology
**Project number:** 39
**Language:** C++ (console, menu-driven)

---

## 1. Overview

A console application for a courier sorting center. Parcels are registered as they arrive and wait in a queue. Each one is then sorted into the bin of its destination city, and the scan is saved so it can be undone. All four data structures are written by us (no `std::stack`, `std::queue`, `std::list`, `std::map` or ready-made trees) and work together in one workflow.

## 2. Data Structures and Their Roles

| Structure | In the code | Role in the system | Why it fits |
|-----------|-------------|--------------------|-------------|
| **Stack** (array, size 10, LIFO) | `stackData`, `stackTop` | Recent scans, used for **Undo** | The latest scan is the first one to undo |
| **Queue** (linked, FIFO) | `qFront`, `qRear` | Parcels waiting to be sorted | The parcel that arrived first is sorted first |
| **Singly Linked List** | `binHead` | Destination bins (ID, city, capacity, count) | Bins can be added and removed at any time |
| **Binary Search Tree** | `root` | Parcels indexed by tracking code | Fast lookup by code, plus sorted (inorder) output |

### Operations implemented

- **Stack:** `stackPush`, `stackPop`, `stackPeek`, `stackIsEmpty`, `stackIsFull`, `stackSize`, `stackDisplay`, `stackDropOldest` (used when the history is full).
- **Queue:** `enqueue`, `dequeue`, `queueFront`, `queueIsEmpty`, `queueSize`, `queueRemoveCode`, `queueDisplay`.
- **Linked List:** `binInsert` (at the end), `binRemove`, `binFind`, `binDisplay`.
- **BST:** `bstInsert` (duplicates rejected), `bstRemove` (leaf, one child, two children), `bstSearch`, inorder and preorder traversal.

## 3. Menu

```
=========== COURIER SORTING HUB ===========
 1. Add bin                9. View queue
 2. Remove bin            10. Search parcel
 3. Display bins          11. Update parcel
 4. Register parcel       12. Delete parcel
 5. Sort next parcel      13. Display parcels
 6. Sort all parcels      14. Sort by weight
 7. Undo last scan        15. Hub status
 8. View scans            16. Load sample data
 0. Exit
```

## 4. Integrated Workflow

**Scenario A – Register and sort a parcel**
1. Option 4 stores the parcel in the BST and adds its code to the queue.
2. Option 5 takes the first code from the queue, finds the parcel (BST) and its bin (linked list).
3. If the bin has room, its count goes up, the parcel becomes *Sorted*, and the scan is pushed on the stack.
4. If the bin is full, the code goes to the back of the queue.

**Scenario B – Undo the last scan**
1. Option 7 pops the latest scan from the stack.
2. The bin count goes down, the parcel becomes *Waiting* again, and it returns to the **back** of the queue.

**Scenario C – Delete a waiting parcel**
1. Option 12 finds the parcel in the BST. A sorted parcel cannot be deleted before its scan is undone.
2. The code is removed from both the queue and the BST, so they stay consistent.

## 5. Validation and Error Handling

- Numbers are checked for range and extra characters, and asked for again if wrong.
- Weight must be greater than 0.
- City, sender and tracking code must be one word. Tracking codes are saved in upper case.
- Duplicate bin IDs and duplicate tracking codes are rejected.
- A parcel can only be registered to an existing bin.
- A bin with parcels assigned to it cannot be removed.
- Only waiting parcels can be updated or deleted.
- Empty-state messages for the bins, queue, scan history and parcels.

## 6. Searching, Sorting and Complexity

**Searching:** linear search on the bin list (`binFind`), because a linked list has no random access. Parcels are found with BST search (`bstSearch`).

**Sorting:** insertion sort by weight (`insertionSortByWeight`). It is simple, stable and good enough for a small number of parcels.

| Operation | Time complexity |
|-----------|-----------------|
| Stack: push, pop, peek | O(1) |
| Stack: drop oldest | O(1), at most 9 shifts |
| Queue: enqueue, dequeue, front | O(1) |
| Queue: remove by code | O(q), q = waiting parcels |
| Bin list: find, insert, remove | O(b), b = number of bins |
| BST: insert, search, delete | O(log n) average, O(n) worst case |
| BST: traversals, count parcels in a bin | O(n) |
| Insertion sort | O(n) best, O(n²) average and worst |

## 7. Limitations

- **No persistence:** all data is lost when the program exits.
- **Unbalanced BST:** codes entered in sorted order make the tree behave like a linked list. An AVL tree would fix this.
- Undo works one scan at a time, and only the last 10 scans are kept.
- There is no dispatch operation, so a full bin stays full unless scans are undone.
- Loading the sample data twice adds bins 1–3 again, so load it only once.

## 8. How to Compile and Run

**Requirements:** a C++ compiler such as g++ or MSVC (Visual Studio 2022).

```bash
# Linux / macOS / MinGW
g++ -Wall -Wextra -o courier Source_Code/main.cpp
./courier        # on Windows: courier.exe  (PowerShell: .\courier.exe)
```

**Visual Studio:** create an empty C++ console project, add `Source_Code/main.cpp`, then press Ctrl+F5.

## 9. Repository Layout

```
CS212_Courier_Sorting_Hub/
├── README.md
├── Source_Code/
│   └── main.cpp
├── Report/
│   └── project_report.docx
├── Screenshots/
└── Tests/
    └── test_cases.txt
```

## 10. Suggested Quick Test

```
16        -> load sample data (bins 1-3, 6 parcels)
15        -> 6 parcels, 6 waiting, 0 scans
6         -> 5 sorted, P107 held back (Giza is full)
7         -> undo last scan: P102 returns to the queue
9         -> queue shows P107, then P102
10, p105  -> P105 found, status Sorted
13, 1     -> parcels in order of tracking code
14        -> parcels in order of weight
0         -> exit
```
