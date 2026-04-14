#include "LinkedList.h"
#include <iostream>

using namespace std;

LinkedList::LinkedList() {
    head = nullptr;
    tail = nullptr;
    count = 0;
}

LinkedList::~LinkedList() {
    Node* tmp = head;
    while (tmp != nullptr) {
        Node* nextNode = tmp->next;
        delete tmp;
        tmp = nextNode;
    }
}

int LinkedList::getSize() { return count; }

void LinkedList::addFront(int value) {
    Node* newNode = new Node(value);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    count++;
}

void LinkedList::addBack(int value) {
    Node* newNode = new Node(value);
    if (tail == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
    count++;
}

void LinkedList::insertAt(int index, int value) {
    if (index <= 0) {
        addFront(value);
        return;
    }
    if (index >= count) {
        addBack(value);
        return;
    }

    Node* cur = head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }

    Node* n = new Node(value);
    n->prev = cur->prev;
    n->next = cur;
    cur->prev->next = n;
    cur->prev = n;
    count++;
}

void LinkedList::removeFront() {
    if (head == nullptr) return;
    Node* tmp = head;
    head = head->next;
    if (head != nullptr)
        head->prev = nullptr;
    else
        tail = nullptr; // jak lista pusta
    delete tmp;
    count--;
}

void LinkedList::removeBack() {
    if (!tail) return;
    Node* tmp = tail;
    tail = tail->prev;

    if (tail) tail->next = nullptr;
    else head = nullptr;

    delete tmp;
    count--;
}

void LinkedList::removeAt(int idx) {
    if (idx < 0 || idx >= count) {
        cout << "Error: bad index" << endl;
        return;
    }
    if (idx == 0) { removeFront(); return; }
    if (idx == count - 1) { removeBack(); return; }

    Node* cur = head;
    for (int i = 0; i < idx; i++)
        cur = cur->next;

    cur->prev->next = cur->next;
    cur->next->prev = cur->prev;
    delete cur;
    count--;
}

// szukanie elementu
int LinkedList::find(int x) {
    Node* cur = head;
    int i = 0;
    while (cur != nullptr) {
        if (cur->val == x) return i;
        cur = cur->next;
        i++;
    }
    return -1;
}
