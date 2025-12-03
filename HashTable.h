#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

class ChainNode {
public:
    char* key;
    ChainNode* next;

    ChainNode(const char* k) {
        key = new char[strlen(k) + 1];
        strcpy(key, k);
        next = nullptr;
    }

    ChainNode(const ChainNode&) = delete;
    ChainNode& operator=(const ChainNode&) = delete;

    ~ChainNode() {
        delete[] key;
    }
};

class ChainHashTable {
private:
    ChainNode** table;
    int tableSize;
    int elementCount;
    char tableName[20];
public:
    ChainHashTable();
    ChainHashTable(int size);
    ~ChainHashTable();

    ChainHashTable(const ChainHashTable&) = delete;
    ChainHashTable& operator=(const ChainHashTable&) = delete;

    void setName(const char* name);
    const char* getName() const;

    void insert(const char* key);
    bool contains(const char* key);
    bool remove(const char* key);
    void print() const;
    void save(ofstream& file) const;
    void load(ifstream& file);
};

class OpenHashTable {
private:
    char** table;
    int tableSize;
    int elementCount;
    char tableName[20];
public:
    OpenHashTable();
    OpenHashTable(int size);
    ~OpenHashTable();

    OpenHashTable(const OpenHashTable&) = delete;
    OpenHashTable& operator=(const OpenHashTable&) = delete;

    void setName(const char* name);
    const char* getName() const;

    void insert(const char* key);
    bool contains(const char* key);
    bool remove(const char* key);
    void print() const;
    void save(ofstream& file) const;
    void load(ifstream& file);
};

unsigned int hash1(const char* str);
unsigned int hash2(const char* str);
unsigned int hash3(const char* str);

#endif

