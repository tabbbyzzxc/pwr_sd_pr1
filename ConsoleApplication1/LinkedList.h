#pragma once

class LinkedList {
private:
    struct Node {
        int val;
        Node* prev;
        Node* next;
        Node(int v) : val(v), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail; // koncowka listy
    int count;

public:
    LinkedList();
    ~LinkedList();

    int getSize();
    void addFront(int value);
    void addBack(int value);
    void insertAt(int index, int value);
    void removeFront();
    void removeBack();
    void removeAt(int idx);
    int find(int x);
};
