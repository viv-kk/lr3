#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>
#include "ForwardList.h"
using namespace std;

class Stack {
private:
    Node* top;
    char name[20];

public:
    Stack();
    ~Stack();
    void setName(const char* name);
    const char* getName() const;

    void create();
    void push(string data);
    string pop();
    void print() const;
    string peek() const;
    void save(ofstream& file) const;
    void load(ifstream& file);
};

#endif
