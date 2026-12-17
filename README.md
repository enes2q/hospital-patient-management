# Hospital Patient Management System

Console program in C++ for a small clinic, written as Project 2 of Data Structures and Algorithms (SWE209), December 2026.

Waiting patients are kept in a **queue built on a circular array**, finished consultations go into a **stack**, and the last consultation can be undone (it is popped from the stack and goes back to the queue). Both structures are written by hand with a fixed capacity of 5, `new` in the constructor and `delete[]` in the destructor. No STL containers are used.

## Features

1. Register patient (rejects duplicate IDs)
2. Call next patient
3. Complete consultation
4. Undo last consultation
5. to 7. Display waiting queue, completed stack and active patient

Every operation checks for empty and full structures first, so nothing is lost when the queue or stack is full.

## Complexity

All queue and stack operations are O(1). Display and the duplicate ID check are O(n). Because the queue is circular, dequeue does not shift elements.

## Build and run

```bash
g++ -std=c++17 hospital.cpp -o hospital
./hospital
```

`test_report.pdf` has the test scenarios (empty structures, FIFO/LIFO order, full queue, full stack, circular reuse) with terminal screenshots. `bash test.sh` checks which patient names are accepted.
