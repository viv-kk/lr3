#include "stack.h"
#include <cstring>
#include <stdexcept>
#include <fstream>

Stack::Stack() : top(nullptr) {
    name[0] = '\0';
}

Stack::~Stack() {
    while (top != nullptr) {
        Node* temp = top;
        top = top->next;
        delete temp;
    }
}

void Stack::setName(const char* n) {
    strcpy(name, n);
}

const char* Stack::getName() const {
    return name;
}

void Stack::create() {
    top = nullptr;
}

void Stack::push(string data) {
    Node* newNode = new Node(data);
    newNode->next = top;
    top = newNode;
}

string Stack::pop() {
    if (top == nullptr) {
        throw runtime_error("извлечение из пустого стека");
    }

    Node* temp = top;
    string data = temp->key;
    top = top->next;
    delete temp;
    return data;
}

void Stack::print() const {
    if (top == nullptr) {
        cout << "Стек " << name << " пустой" << endl;
        return;
    }

    cout << "Стек " << name << ": ";
    Node* current = top;
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

string Stack::peek() const {
    if (top == nullptr) {
        throw runtime_error("стек пустой");
    }
    return top->key;
}

void Stack::save(ofstream& file) const {
    int count = 0;
    Node* current = top;

    while (current != nullptr) {
        count++;
        current = current->next;
    }
    file << count << " ";

    current = top;
    while (current != nullptr) {
        file << current->key << " ";
        current = current->next;
    }
}

void Stack::load(ifstream& file) {
    int count;
    file >> count;

    while (top != nullptr) {
        pop();
    }

    string* values = new string[count];

    for (int i = 0; i < count; i++) {
        file >> values[i];
    }

    for (int i = count - 1; i >= 0; i--) {
        push(values[i]);
    }

    delete[] values;
}
