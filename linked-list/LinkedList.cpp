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
    clear();
}

void LinkedList::removeFront(){
    if(head == NULL) return;
    Node* n = head;
    head = head -> next;
    delete n;
    count--;
}
void LinkedList::removeBack(){
    if(head == NULL) return;
    Node* n = head;
    Node* prev = NULL;
    if(n->next == NULL)
    {
        delete n;
        head = NULL;
        count--;
        return;
    }
    while(n->next != NULL)
    {
        prev = n;
        n = n->next;
    }
    delete n;
    prev->next = NULL;
    count--;
}
void LinkedList::removeValue(int value){
    if(head == NULL) return;
    Node* n = head;
    Node* prev = NULL;
    while(head != NULL && head->data == value)
    {
       head = head->next;
       delete n;
       n = head;
       count--;
    }
    while(n != NULL)
    {
       if(n->data != value)
       {
        prev = n;
        n = n->next;
       }
       else{
        n = n->next;
        delete prev->next;
        prev->next = n;
        count--;
       }
    }
}

bool LinkedList::insertAt(int index, int value){
    if(index > count || index < 0)
    {
        return false;
    }
    if(index == 0)
    {
        insertFront(value);
        return true;
    }
    Node* n = new Node;
    n->data = value;
    Node* p = head;
    for(int i=0; i<index-1; i++)
    {
        p = p-> next;
    }
    n->next = p->next;
    p->next = n;
    count++;
    return true;
}

void LinkedList::clear(){
  if(head == NULL) return;
  Node* p;
  while(head != NULL)
  {
    p = head;
    head = head->next;
    delete p;
  }
  count = 0;
}

bool LinkedList::removeAt(int index){
    if(index < 0 || index >= count) return false;
    if(index == 0){
    removeFront();    
    return true;
}
    Node* p = head;
    for(int i=0; i<index-1; i++){
       p = p->next;
    }
    Node* q = p->next;
    p->next = q->next;
    delete q;
    count--;
    return true;
}
bool LinkedList::get(int index, int& out) const{
   if(index < 0 || index >= count) return false;
   Node* p = head;
   for(int i=0; i<index; i++){
    p = p->next;
   }
   out = p->data;
   return true;
}

void LinkedList::reverse(){
    if(count <= 1) return;
    Node* p = head;
    Node* prev = NULL;
    while(head != NULL){
        p = head->next;
        head->next = prev;
        prev = head;
        head = p;   
    }
    head = prev;
}

void LinkedList::rotate(int k){
    if(count<=1 || k < 0 ) return;
    k = k % count;
    if(k == 0) return;
    Node* p = head; 
    Node* q;
    int c = 1;
    while(c < k)
    {
        p = p->next;
        c++;
    }
    q = p;
    while(q->next != NULL)
    {
        q = q-> next;
    }
    q->next = head;
    head = p->next;
    p->next = NULL;
}