#include "array.h"
#include <cstring>
#include <stdexcept>
#include <fstream>

DynamicArray::DynamicArray(int initialCapacity) {
    if (initialCapacity <= 0) initialCapacity = 1;

    data = new string[initialCapacity];
    capacity = initialCapacity;
    size = 0;
    name[0] = '\0';
}

DynamicArray::~DynamicArray() {
    delete[] data;
}

void DynamicArray::setName(const char* n) {
    strcpy(name, n);
}

const char* DynamicArray::getName() const {
    return name;
}

void DynamicArray::resizeIfNeeded() {
    if (size >= capacity) {
        int newCapacity = capacity * 2;
        string* newData = new string[newCapacity];

        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }
}

void DynamicArray::addToEnd(const string& value) {
    resizeIfNeeded();
    data[size] = value;
    size++;
}

void DynamicArray::addAtIndex(int index, const string& value) {
    if (index < 0 || index > size) {
        throw out_of_range("Индекс вне границ массива");
    }

    resizeIfNeeded();

    for (int i = size; i > index; i--) {
        data[i] = data[i - 1];
    }

    data[index] = value;
    size++;
}

void DynamicArray::removeAtIndex(int index) {
    if (index < 0 || index >= size) {
        throw out_of_range("Индекс вне границ массива");
    }

    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }

    size--;
}

string DynamicArray::getElement(int index) const {
    if (index < 0 || index >= size) {
        throw out_of_range("Индекс вне границ массива");
    }

    return data[index];
}

void DynamicArray::setElement(int index, const string& value) {
    if (index < 0 || index >= size) {
        throw out_of_range("Индекс вне границ массива");
    }

    data[index] = value;
}

int DynamicArray::getLength() const {
    return size;
}

void DynamicArray::print() const {
    if (size == 0) {
        cout << "Массив " << name << " пуст" << endl;
        return;
    }

    cout << "Массив " << name << ": ";
    for (int i = 0; i < size; i++) {
        cout << data[i];
        if (i < size - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

void DynamicArray::save(ofstream& file) const {
    file << size << " ";
    for (int i = 0; i < size; i++) {
        file << data[i] << " ";
    }
}

void DynamicArray::load(ifstream& file) {
    int newSize;
    file >> newSize;

    delete[] data;

    capacity = newSize > 10 ? newSize : 10;
    data = new string[capacity];
    size = newSize;

    for (int i = 0; i < newSize; i++) {
        file >> data[i];
    }
}
