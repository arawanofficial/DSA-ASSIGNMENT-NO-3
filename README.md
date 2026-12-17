# Assignment 3 — Bank Counter Service System

**Student:** Abdul Rehman Awan  
**Roll Number:** F24-0651  
**Course:** Data Structures and Algorithms  
**Language:** C++

## Personalized values
- RR = 51 (last two digits of F24-0651)
- T = 5, U = 1
- N = 8 + (51 mod 5) = 9
- Assigned scenario: Bank Counter Service System (U = 1)
- Record IDs: 5101–5109; VIP ID: 5199
- Existing search ID: 5107; missing ID: 5100

## Project description
A menu-style practical demonstration of a bank service counter using a linked-list FIFO queue, a stable priority queue implemented with a sorted linked list, a deque implemented with a doubly linked list, and linear/binary searching on records.

## Implemented operations
- Queue: enqueue, dequeue, front, isEmpty, display, front/rear/size status.
- Priority queue: sorted insertion and serving/removal. Equal priorities preserve arrival order.
- Deque: insertFront, insertRear, deleteFront, deleteRear, display.
- Searching: linear search with comparison count; insertion sort; binary search with low/mid/high trace.

## Compile and run
```bash
g++ -std=c++11 Assignment3.cpp -o Assignment3
./Assignment3
```
On Windows MinGW:
```bash
g++ -std=c++11 Assignment3.cpp -o Assignment3.exe
Assignment3.exe
```

## Repository structure
```text
DSA-Assignment-3-F24-0651/
|-- README.md
|-- Source_Code/
|   `-- Assignment3.cpp
|-- Screenshots/
|   |-- Queue/
|   |-- Priority_Queue/
|   |-- Deque/
|   `-- Searching/
`-- Report/
    `-- Assignment3_Report.pdf
```

Capture your own full-screen screenshots showing the source editor, running console, banner, taskbar and system clock. Add the required operation/input/output/explanation under each screenshot. The priority-queue diagram and reflection must be completed by hand/in your own words for the printed report.
