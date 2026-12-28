# ADS-LAB

C++ implementations of classic Algorithms and Data Structures lab exercises.

## Programs

| File | Description |
| --- | --- |
| `array_linear_queue.cpp` | Linear queue implemented using a fixed-size array |
| `array_circular_queue.cpp` | Circular queue implemented using a fixed-size array |
| `array_dequeue.cpp` | Double-ended queue (deque) implemented using a circular array |
| `array_priority_queue.cpp` | Priority queue implemented using a sorted array (higher value = higher priority) |
| `ll_queue.cpp` | Queue implemented using a singly linked list |
| `ll_dequeue.cpp` | Double-ended queue (deque) implemented using a doubly linked list |
| `fibonacci.cpp` | Fibonacci series using iterative and memoized recursive approaches |
| `power_recursion.cpp` | Recursive binary exponentiation supporting negative integer exponents |
| `infix_postfix.cpp` | Infix to postfix expression converter using a stack |
| `infix_prefix.cpp` | Infix to prefix expression converter using a stack |
| `rightView.cpp` | Right view of a binary tree using level-order traversal (BFS) |
| `topView.cpp` | Top view of a binary tree using horizontal-distance BFS |

## Compile and Run

Requires a C++17-compatible compiler such as `g++` or `clang++`:

```bash
g++ -std=c++17 -Wall -Wextra array_circular_queue.cpp -o array_circular_queue
./array_circular_queue
```
