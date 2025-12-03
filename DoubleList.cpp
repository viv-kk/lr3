#include "DoubleList.h"
#include <cstring>
#include <stdexcept>
#include <fstream>

DoubleList::DoubleList() : head(nullptr), tail(nullptr) {
    name[0] = '\0';
}

DoubleList::~DoubleList() {
    DNode* current = head;
    while (current != nullptr) {
        DNode* next = current->next;
        delete current;
        current = next;
    }
}

void DoubleList::setName(const char* n) {
    strcpy(name, n);
}

const char* DoubleList::getName() const {
    return name;
}

void DoubleList::create(const string& keyBegin) {
    DNode* newNode = new DNode(keyBegin);
    head = newNode;
    tail = newNode;
}

void DoubleList::addToEnd(const string& key) {
    DNode* newNode = new DNode(key);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        return;
    }

    newNode->prev = tail;
    tail->next = newNode;
    tail = newNode;
}

void DoubleList::addToBeginning(const string& key) {
    DNode* newNode = new DNode(key);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        return;
    }

    newNode->next = head;
    head->prev = newNode;
    head = newNode;
}

void DoubleList::addBeforeNode(DNode* targetNode, const string& key) {
    if (targetNode == nullptr) return;

    if (targetNode == head) {
        addToBeginning(key);
        return;
    }

    DNode* newNode = new DNode(key);
    newNode->prev = targetNode->prev;
    newNode->next = targetNode;
    targetNode->prev->next = newNode;
    targetNode->prev = newNode;
}

void DoubleList::addAfterNode(DNode* targetNode, const string& key) {
    if (targetNode == nullptr) return;

    if (targetNode == tail) {
        addToEnd(key);
        return;
    }

    DNode* newNode = new DNode(key);
    newNode->prev = targetNode;
    newNode->next = targetNode->next;
    targetNode->next->prev = newNode;
    targetNode->next = newNode;
}

void DoubleList::deleteHead() {
    if (head == nullptr) return;

    DNode* temp = head;
    head = head->next;

    if (head != nullptr) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }

    delete temp;
}

void DoubleList::deleteTail() {
    if (tail == nullptr) return;

    DNode* temp = tail;
    tail = tail->prev;

    if (tail != nullptr) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }

    delete temp;
}

void DoubleList::deleteBeforeNode(DNode* targetNode) {
    if (targetNode == nullptr || targetNode->prev == nullptr) return;

    DNode* nodeToDelete = targetNode->prev;

    if (nodeToDelete->prev != nullptr) {
        nodeToDelete->prev->next = targetNode;
    } else {
        head = targetNode;
    }

    targetNode->prev = nodeToDelete->prev;
    delete nodeToDelete;
}

void DoubleList::deleteAfterNode(DNode* targetNode) {
    if (targetNode == nullptr || targetNode->next == nullptr) return;

    DNode* nodeToDelete = targetNode->next;
    targetNode->next = nodeToDelete->next;

    if (nodeToDelete->next != nullptr) {
        nodeToDelete->next->prev = targetNode;
    } else {
        tail = targetNode;
    }

    delete nodeToDelete;
}

bool DoubleList::deleteByValue(const string& value) {
    if (head == nullptr) return false;
    if (head->key == value) {
        deleteHead();
        return true;
    }
    if (tail->key == value) {
        deleteTail();
        return true;
    }

    DNode* current = head;
    while (current != nullptr && current->key != value) {
        current = current->next;
    }
    if (current != nullptr) {
        current->prev->next = current->next;
        if (current->next != nullptr) {
            current->next->prev = current->prev;
        }
        delete current;
        return true;
    }

    return false;
}

DNode* DoubleList::findNodeByValue(const string& value) {
    DNode* current = head;
    while (current != nullptr) {
        if (current->key == value) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void DoubleList::print() const {
    DNode* current = head;
    cout << "Двусвязный список " << name << ": ";
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

string DoubleList::getFirst() const {
    if (head == nullptr) {
        throw runtime_error("список пуст");
    }
    return head->key;
}

void DoubleList::save(ofstream& file) const {
    int count = 0;
    DNode* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    file << count << " ";
    
    current = head;
    while (current != nullptr) {
        file << current->key << " ";
        current = current->next;
    }
}

void DoubleList::load(ifstream& file) {
    int count;
    file >> count;
    

    while (head != nullptr) {
        deleteHead();
    }
    
    if (count > 0) {
        string firstValue;
        file >> firstValue;
        create(firstValue);
        
        for (int i = 1; i < count; i++) {
            string value;
            file >> value;
            addToEnd(value);
        }
    }
}
