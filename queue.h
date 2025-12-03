#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>
#include "ForwardList.h"
using namespace std;

class Queue {
private:
    Node* front;
    Node* rear;
    char name[20];

public:
    Queue();
    ~Queue();

    void setName(const char* name);
    const char* getName() const;

    void create();
    void enqueue(string& data);
    string dequeue();
    string peek() const;
    void print() const;
    void save(ofstream& file) const;
    void load(ifstream& file);
};

#endif
