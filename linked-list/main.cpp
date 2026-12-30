#include <iostream>
#include "LinkedList.h"
using namespace std;

int main()
{
    LinkedList List;
    List.insertFront(4);
    List.print();
    List.insertFront(5);
    List.print();
    List.insertFront(3);
    List.print();
    List.insertBack(7);
    List.print();
    List.insertBack(7);
    List.print();
}