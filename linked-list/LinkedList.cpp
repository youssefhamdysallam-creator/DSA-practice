#include "LinkedList.h"
#include <iostream>
using namespace std;

void LinkedList::insertFront(int value) {
    Node* n = new Node;
    n->data = value;
    count++;
    n->next = head;
    head = n;

}

void LinkedList::print() const {
    if(head == NULL)
    {cout<<"The Linked List is empty!!\n";
     return;
    }
    Node* current = head;
    while (current != NULL)
    {
        if(current-> next != NULL)
        cout<< current->data << "->";
        else
        cout<< current->data;
    current = current->next;
    }
    cout<<"\n";
}

void LinkedList::insertBack(int value){
    Node * n = new Node;
    count++;
    n->data = value;
    if(head == NULL)
    {
        n->next = NULL;
        head = n;
        return;
    }
    Node* current = head;
    while(current->next != NULL)
    {
        current = current->next;
    }
    current->next = n;
    n->next = NULL;
}

int LinkedList::size() const{
    return count;
}

bool LinkedList::isEmpty() const{
    return (head==NULL)?true:false;
    }

bool LinkedList::contains(int value) const{
Node* current = head;
while(current != NULL)
{
    if(current->data == value)
    return true;
current = current->next;
}
return false;
}

LinkedList::~LinkedList() {
    Node* n = head;
    while(head != NULL)
    {
        head=head->next;
        delete n;
        n = head;
    }
}