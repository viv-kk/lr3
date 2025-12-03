#ifndef TREE_H
#define TREE_H

#include <iostream>
using namespace std;

enum Color { RED, BLACK };

class TNode {
public:
    int key;
    Color color;
    TNode* left;
    TNode* right;
    TNode* parent;
    
    TNode(int k) : key(k), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RBTree {
private:
    TNode* root;
    TNode* nil;
    char name[20];
    
public:
    RBTree();
    ~RBTree();
    
    void setName(const char* name);
    const char* getName() const;
    
    void create();
    void insert(int key);
    bool remove(int key);
    bool search(int key);
    void destroy();
    void print() const;
    int getRoot() const;
    void save(ofstream& file) const;
    void load(ifstream& file);
    
private:
    TNode* createNode(int key);
    TNode* searchNode(TNode* node, int key);
    void leftRotate(TNode* x);
    void rightRotate(TNode* y);
    void insertFixup(TNode* z);
    TNode* minimum(TNode* x);
    void deleteFixup(TNode* x);
    void freeTree(TNode* node);
    void printHorizontal(TNode* node, int level) const;
    void saveNodes(TNode* node, ofstream& file) const;
    void countNodes(TNode* node, int& count) const;
};

#endif
