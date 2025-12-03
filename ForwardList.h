#ifndef FORWARD_LIST_H
#define FORWARD_LIST_H

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Node {
public:
    string key;
    Node* next;

    Node(const string& k) : key(k), next(nullptr) {}
};

class ForwardList {
private:
    Node* head;
    char name[20];

public:
    ForwardList();
    ~ForwardList();
    ForwardList(const ForwardList&) = delete;
    ForwardList& operator=(const ForwardList&) = delete;

    void setName(const char* name);
    const char* getName() const;

    void create(const string& keyBegin);
    void addNode(Node* targetNode, const string& key);
    void addToEnd(const string& key);
    void addToBeginning(const string& key);
    void addBeforeNode(Node* targetNode, const string& key);
    void deleteAfterNode(Node* targetNode);
    void deleteHead();
    void deleteTail();
    void deleteBeforeNode(Node* targetNode);
    bool deleteByValue(const string& value);
    Node* findNodeByValue(const string& value);
    void print() const;
    string getFirst() const;
    void save(ofstream& file) const;
    void load(ifstream& file);
};

#endif
