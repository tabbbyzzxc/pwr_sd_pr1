#include "DynamicArray.h"
#include <iostream>

using namespace std;

DynamicArray::DynamicArray(int start) {
    if (start < 1) start = 1;
    capacity = start;
    count = 0;
    data = new int[capacity];
}

DynamicArray::~DynamicArray() {
    delete[] data;
}

int DynamicArray::getSize() { return count; }

void DynamicArray::addFront(int x) {
    // powiekszamy tablice 2x
    if (count >= capacity) {
        capacity = capacity * 2;
        int* newData = new int[capacity];
        // reczne kopiowanie, bo tak bezpieczniej
        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

    for (int i = count; i > 0; i--) {
        data[i] = data[i - 1];
    }
    data[0] = x;
    count++;
}

void DynamicArray::addBack(int x) {
    if (count >= capacity) {
        capacity = capacity * 2;
        int* newData = new int[capacity];
        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }
    data[count] = x;
    count++;
}

void DynamicArray::insertAt(int index, int x) {
    if (index < 0) index = 0;
    if (index > count) index = count;

    if (count >= capacity) {
        capacity *= 2;
        int* newData = new int[capacity];
        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }
    // przesuwamy w prawo
    for (int i = count; i > index; i--)
        data[i] = data[i - 1];

    data[index] = x;
    count++;
}

void DynamicArray::removeFront() {
    if (count == 0) return;
    for (int i = 0; i < count - 1; i++)
        data[i] = data[i + 1];
    count--;
}

void DynamicArray::removeBack() {
    if (count > 0) count--;
}

void DynamicArray::removeAt(int index) {
    if (index < 0 || index >= count) {
        cout << "Array index error!" << endl;
        return;
    }
    for (int i = index; i < count - 1; i++) {
        data[i] = data[i + 1];
    }
    count--;
}

int DynamicArray::find(int x) {
    for (int i = 0; i < count; i++) {
        if (data[i] == x) return i;
    }
    return -1;
}
