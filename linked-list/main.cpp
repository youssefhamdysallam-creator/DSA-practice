#include <iostream>
#include "LinkedList.h"
using namespace std;

int main()
{
    LinkedList List;
    List.print();
    cout<<List.size()<<"\n";
    cout<<List.isEmpty()<<"\n";
    cout<<List.contains(3)<<"\n";
    List.insertFront(4);
    List.print();
    cout<<List.size()<<"\n";
    cout<<List.isEmpty()<<"\n";
    cout<<List.contains(3)<<"\n";
    List.insertFront(5);
    List.print();
    cout<<List.size()<<"\n";
    cout<<List.isEmpty()<<"\n";
    cout<<List.contains(3)<<"\n";
    List.insertFront(3);
    List.print();
    cout<<List.size()<<"\n";
    cout<<List.isEmpty()<<"\n";
    cout<<List.contains(3)<<"\n";
    List.insertBack(7);
    List.print();
    cout<<List.size()<<"\n";
    cout<<List.isEmpty()<<"\n";
    cout<<List.contains(7)<<"\n";
    List.insertBack(7);
    List.print();
    cout<<List.size()<<"\n";
    cout<<List.isEmpty()<<"\n";
    cout<<List.contains(8)<<"\n";
    
    List.removeFront();
    List.print();
    cout<<List.size()<<"\n";
    cout<<List.isEmpty()<<"\n";
    cout<<List.contains(3)<<"\n";

    List.removeBack();
    List.print();
    cout<<List.size()<<"\n";
    cout<<List.isEmpty()<<"\n";
    cout<<List.contains(7)<<"\n";

    List.removeValue(7);
    List.print();
    cout<<List.size()<<"\n";
    cout<<List.isEmpty()<<"\n";
    cout<<List.contains(7)<<"\n";

    LinkedList empty1, empty2;
    empty1.insertBack(9);
    empty2.insertFront(0);
    empty1.print();   
    empty2.print();   
    empty1.removeBack();
    empty1.print();
    empty2.removeFront();
    empty2.print();
}