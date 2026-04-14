#pragma once

class DynamicArray {
private:
    int* data;
    int count;
    int capacity;

public:
    DynamicArray(int start = 16);
    ~DynamicArray();

    int getSize();
    void addFront(int x);
    void addBack(int x);
    void insertAt(int index, int x);
    void removeFront();
    void removeBack();
    void removeAt(int index);
    int find(int x);
};
