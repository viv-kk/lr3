#include "queue.h"
#include <stdexcept>
#include <fstream>
#include <cstring>
Queue::Queue() : front(nullptr), rear(nullptr) {
    name[0] = '\0';
}

Queue::~Queue() {
    while (front != nullptr) {
        Node* temp = front;
        front = front->next;
        delete temp;
    }
}

void Queue::setName(const char* n) {
    strcpy(name, n);
}

const char* Queue::getName() const {
    return name;
}

void Queue::create() {
    front = nullptr;
    rear = nullptr;
}

void Queue::enqueue(string& data) {
    Node* newNode = new Node(data);
    if (rear == nullptr) {
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
}

string Queue::dequeue() {
    if (front == nullptr) {
        throw runtime_error("извлечение из пустой очереди");
    }
    Node* temp = front;
    string data = temp->key;
    front = front->next;

    if (front == nullptr) {
        rear = nullptr;
    }

    delete temp;
    return data;
}

string Queue::peek() const {
    if (front == nullptr) {
        throw runtime_error("чтение из пустой очереди");
    }
    return front->key;
}

void Queue::print() const {
    if (front == nullptr) {
        cout << "Очередь " << name << " пустая" << endl;
        return;
    }

    cout << "Очередь " << name << ": ";
    Node* current = front;
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

void Queue::save(ofstream& file) const {
    int count = 0;
    Node* current = front;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    file << count << " ";
    
    current = front;
    while (current != nullptr) {
        file << current->key << " ";
        current = current->next;
    }
}

void Queue::load(ifstream& file) {
    int count;
    file >> count;
    
    // Очистка очереди
    while (front != nullptr) {
        dequeue();
    }
    
    for (int i = 0; i < count; i++) {
        string value;
        file >> value;
        enqueue(value);
    }
}
