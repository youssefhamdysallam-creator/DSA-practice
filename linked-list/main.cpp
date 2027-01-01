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

    cout << "All tests passed\n";
}