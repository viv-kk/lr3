#ifndef DOUBLE_LIST_H
#define DOUBLE_LIST_H

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class DNode {
public:
    string key;
    DNode* next;
    DNode* prev;

    DNode(const string& k) : key(k), next(nullptr), prev(nullptr) {}
};

class DoubleList {
private:
    DNode* head;
    DNode* tail;
    char name[20];

public:
    DoubleList();
    ~DoubleList();

    DoubleList(const DoubleList&) = delete;
    DoubleList& operator=(const DoubleList&) = delete;

    void setName(const char* name);
    const char* getName() const;

    void create(const string& keyBegin);
    void addToEnd(const string& key);
    void addToBeginning(const string& key);
    void addBeforeNode(DNode* targetNode, const string& key);
    void addAfterNode(DNode* targetNode, const string& key);
    void deleteHead();
    void deleteTail();
    void deleteBeforeNode(DNode* targetNode);
    void deleteAfterNode(DNode* targetNode);
    bool deleteByValue(const string& value);
    DNode* findNodeByValue(const string& value);
    void print() const;
    string getFirst() const;
    void save(ofstream& file) const;
    void load(ifstream& file);
};

#endif
