# Linked List (C++)

A singly linked list of integers built from scratch.

## Operations

| Function | What it does | Time |
|---|---|---|
| `insertFront(value)` | Adds at the start | O(1) |
| `insertBack(value)` | Adds at the end | O(n) |
| `insertAt(index, value)` | Adds at a position | O(n) |
| `removeFront()` | Removes the first node | O(1) |
| `removeBack()` | Removes the last node | O(n) |
| `removeAt(index)` | Removes at a position | O(n) |
| `removeValue(value)` | Removes every match | O(n) |
| `clear()` | Removes all nodes | O(n) |
| `get(index, out)` | Reads the value at a position | O(n) |
| `contains(value)` | Searches for a value | O(n) |
| `size()` | Returns the number of nodes | O(1) |
| `isEmpty()` | Checks if the list is empty | O(1) |
| `print()` | Prints the list | O(n) |
| `reverse()` | Reverses the links | O(n) |
| `rotate(k)` | Moves the first k nodes to the end | O(n) |

## How to Run

From the repository folder:

```bash
g++ -std=c++17 -Wall -Wextra -g linked-list/*.cpp -o list && ./list
```

## What I Learned

Writing these functions myself was a fascinating experience. I tried to write them
without relying on AI, and used it mainly to spot errors I couldn't find on my own,
such as forgetting to update `count` after inserting or removing, or changing
pointers in the wrong order.

With `reverse()`, I was first writing what I had memorised, and it didn't work.
Then I asked myself a simple question: *what are we trying to do?* After that,
everything became clearer and I could follow the pointers.

The functions themselves weren't very hard, but small mistakes kept appearing.
With practice I became faster, noticed errors sooner and stopped forgetting
`count` in new functions. I learned that AI is most useful to me when it helps
me, not when it replaces my own work.