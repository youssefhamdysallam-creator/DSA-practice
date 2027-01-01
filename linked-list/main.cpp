#include <cassert>
#include <iostream>
#include "LinkedList.h"
using namespace std;

int main()
{
    // empty list
    LinkedList a;
    assert(a.isEmpty());
    assert(a.size() == 0);
    assert(!a.contains(3));

    // insertion
    a.insertFront(2);
    a.insertFront(1);
    a.insertBack(4);
    assert(a.insertAt(2, 3));
    assert(!a.insertAt(9, 5));
    assert(!a.insertAt(-1, 5));
    assert(a.size() == 4);
    a.print();                  // 1->2->3->4

    // removal
    a.removeFront();
    a.removeBack();
    a.removeValue(3);
    assert(a.size() == 1);
    assert(a.contains(2));
    a.print();                  // 2

    // clear
    a.clear();
    assert(a.isEmpty());
    assert(a.size() == 0);
    a.clear();                  // safe on an empty list
    a.insertBack(5);
    assert(a.contains(5));

    LinkedList g;
int x = 0;
assert(!g.get(0, x));         // empty
assert(!g.removeAt(0));

g.insertBack(10);
g.insertBack(20);
g.insertBack(30);
g.insertBack(40);

assert(g.get(0, x) && x == 10);
assert(g.get(3, x) && x == 40);
assert(!g.get(4, x));
assert(!g.get(-1, x));

assert(!g.removeAt(4));
assert(g.removeAt(2));        // middle
assert(g.removeAt(2));        // last
assert(g.removeAt(0));        // front
assert(g.size() == 1);
assert(g.get(0, x) && x == 20);

LinkedList r;
r.reverse();                  // empty list
r.insertBack(1);
r.reverse();                  // one node
r.insertBack(2);
r.insertBack(3);
r.reverse();
int v = 0;
assert(r.get(0, v) && v == 3);
assert(r.get(1, v) && v == 2);
assert(r.get(2, v) && v == 1);
assert(r.size() == 3);

cout << "All tests passed\n";
}