#include "ForwardList.h"
#include <cstring>
#include <stdexcept>
#include <fstream>

ForwardList::ForwardList() : head(nullptr) {
    name[0] = '\0';
}

ForwardList::~ForwardList() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
}

void ForwardList::setName(const char* n) {
    strcpy(name, n);
}

const char* ForwardList::getName() const {
    return name;
}

void ForwardList::create(const string& keyBegin) {
    head = new Node(keyBegin);
}

void ForwardList::addNode(Node* targetNode, const string& key) {
    Node* newNode = new Node(key);
    newNode->next = targetNode->next;
    targetNode->next = newNode;
}

void ForwardList::addToEnd(const string& key) {
    Node* newNode = new Node(key);
    if (head == nullptr) {
        head = newNode;
        return;
    }

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = newNode;
}

void ForwardList::addToBeginning(const string& key) {
    Node* newNode = new Node(key);
    newNode->next = head;
    head = newNode;
}

void ForwardList::addBeforeNode(Node* targetNode, const string& key) {
    if (targetNode == nullptr) return;

    if (head == targetNode) {
        Node* newNode = new Node(key);
        newNode->next = targetNode;
        head = newNode;
        return;
    }

    Node* current = head;
    while (current != nullptr && current->next != targetNode) {
        current = current->next;
    }

    if (current != nullptr) {
        Node* newNode = new Node(key);
        newNode->next = targetNode;
        current->next = newNode;
    }
}

void ForwardList::deleteAfterNode(Node* targetNode) {
    if (targetNode == nullptr || targetNode->next == nullptr) return;
    Node* deleteNode = targetNode->next;
    targetNode->next = deleteNode->next;
    delete deleteNode;
}

void ForwardList::deleteHead() {
    if (head == nullptr) return;
    Node* temp = head;
    head = head->next;
    delete temp;
}

void ForwardList::deleteTail() {
    if (head == nullptr) return;

    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        return;
    }

    Node* current = head;
    while (current->next->next != nullptr) {
        current = current->next;
    }

    delete current->next;
    current->next = nullptr;
}

void ForwardList::deleteBeforeNode(Node* targetNode) {
    if (targetNode == nullptr || head == nullptr) return;
    if (head == targetNode) return;

    if (head->next == targetNode) {
        deleteHead();
        return;
    }

    Node* current = head;
    while (current != nullptr && current->next != nullptr && current->next->next != targetNode) {
        current = current->next;
    }
    if (current != nullptr && current->next != nullptr && current->next->next == targetNode) {
        Node* nodeToDelete = current->next;
        current->next = targetNode;
        delete nodeToDelete;
    }
}

bool ForwardList::deleteByValue(const string& value) {
    if (head == nullptr) return false;
    if (head->key == value) {
        deleteHead();
        return true;
    }

    Node* current = head;
    while (current->next != nullptr && current->next->key != value) {
        current = current->next;
    }

    if (current->next != nullptr && current->next->key == value) {
        Node* nodeToDelete = current->next;
        current->next = nodeToDelete->next;
        delete nodeToDelete;
        return true;
    }

    return false;
}

Node* ForwardList::findNodeByValue(const string& value) {
    Node* current = head;
    while (current != nullptr) {
        if (current->key == value) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void ForwardList::print() const {
    Node* current = head;
    cout << "Односвязный список " << name << ": ";
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

string ForwardList::getFirst() const {
    if (head == nullptr) {
        throw runtime_error("список пуст");
    }
    return head->key;
}

void ForwardList::save(ofstream& file) const {
    int count = 0;
    Node* current = head;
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

void ForwardList::load(ifstream& file) {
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
