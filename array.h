#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class DynamicArray {
private:
    string* data;
    int capacity;
    int size;
    char name[20];
public:
    DynamicArray(int initialCapacity = 10);
    ~DynamicArray();
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;
    void setName(const char* name);
    const char* getName() const;
    void addToEnd(const string& value);
    void addAtIndex(int index, const string& value);
    void removeAtIndex(int index);
    string getElement(int index) const;
    void setElement(int index, const string& value);
    int getLength() const;
    void print() const;
    void save(ofstream& file) const;
    void load(ifstream& file);
private:
    void resizeIfNeeded();
};

#endif
