#pragma once

class LinkedList {
public:
    LinkedList() = default;
    ~LinkedList();
    LinkedList(const LinkedList&) = delete;             // until Level 4
    LinkedList& operator=(const LinkedList&) = delete;

    void insertFront(int value);
    void insertBack(int value);
    bool insertAt(int index, int value);
    void removeFront();
    void removeBack();
    void removeValue(int value);
    void print() const;
    int size() const;
    bool isEmpty() const;
    bool contains(int value) const;
    void clear();

private:
    struct Node {
        int data;
        Node* next;
    };
    Node* head = nullptr;
    int count = 0;
};