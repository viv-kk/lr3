#include "HashTable.h"
#include <fstream>

ChainHashTable::ChainHashTable() {
    tableSize = 10;
    elementCount = 0;
    table = new ChainNode*[tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }
    tableName[0] = '\0';
}

ChainHashTable::ChainHashTable(int size) {
    if (size <= 0) size = 10;
    tableSize = size;
    elementCount = 0;
    table = new ChainNode*[tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }
    tableName[0] = '\0';
}

OpenHashTable::OpenHashTable() {
    tableSize = 10;
    elementCount = 0;
    table = new char*[tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }
    tableName[0] = '\0';
}

OpenHashTable::OpenHashTable(int size) {
    if (size <= 0) size = 10;
    tableSize = size;
    elementCount = 0;
    table = new char*[tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }
    tableName[0] = '\0';
}

unsigned int hash1(const char* str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash;
}

unsigned int hash2(const char* str) {
    unsigned int hash = 0;
    for (; *str; str++) {
        hash = (hash * 31) + *str;
    }
    return hash;
}

unsigned int hash3(const char* str) {
    unsigned int hash = 0;
    for (; *str; str++) {
        hash = (hash * 17) + *str;
    }
    return hash;
}

void ChainHashTable::insert(const char* key) {
    unsigned int index = hash1(key) % tableSize;
    ChainNode* current = table[index];

    while (current != nullptr) {
        if (strcmp(current->key, key) == 0) {
            return;
        }
        current = current->next;
    }

    ChainNode* newNode = new ChainNode(key);
    newNode->next = table[index];
    table[index] = newNode;
    elementCount++;
}

bool ChainHashTable::contains(const char* key) {
    unsigned int index = hash1(key) % tableSize;
    ChainNode* current = table[index];

    while (current != nullptr) {
        if (strcmp(current->key, key) == 0) {
            return true;
        }
        current = current->next;
    }
    return false;
}

bool ChainHashTable::remove(const char* key) {
    unsigned int index = hash1(key) % tableSize;
    ChainNode* current = table[index];
    ChainNode* prev = nullptr;

    while (current != nullptr) {
        if (strcmp(current->key, key) == 0) {
            if (prev == nullptr) {
                table[index] = current->next;
            } else {
                prev->next = current->next;
            }

            delete current;
            elementCount--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

void ChainHashTable::print() const {
    cout << "Хэш-таблица (метод цепочек) '" << tableName << "':" << endl;
    for (int i = 0; i < tableSize; i++) {
        if (table[i] != nullptr) {
            cout << "  Ячейка " << i << ": ";
            ChainNode* current = table[i];
            while (current != nullptr) {
                cout << current->key;
                if (current->next != nullptr) cout << " -> ";
                current = current->next;
            }
            cout << endl;
        }
    }
}

void ChainHashTable::save(ofstream& file) const {
    file << tableSize << " " << elementCount << " ";
    for (int i = 0; i < tableSize; i++) {
        ChainNode* current = table[i];
        int count = 0;

        ChainNode* temp = table[i];
        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }
        file << count << " ";

        current = table[i];
        while (current != nullptr) {
            file << current->key << " ";
            current = current->next;
        }
    }
    file << endl;
}

void ChainHashTable::load(ifstream& file) {
    int newSize;
    file >> newSize >> elementCount;

    if (table != nullptr) {
        for (int i = 0; i < tableSize; i++) {
            while (table[i] != nullptr) {
                ChainNode* temp = table[i];
                table[i] = table[i]->next;
                delete temp;
            }
        }
        delete[] table;
    }

    tableSize = newSize;
    table = new ChainNode*[tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }

    for (int i = 0; i < tableSize; i++) {
        int count;
        file >> count;
        for (int j = 0; j < count; j++) {
            string key;
            file >> key;
            ChainNode* newNode = new ChainNode(key.c_str());
            newNode->next = table[i];
            table[i] = newNode;
        }
    }
}

void OpenHashTable::insert(const char* key) {
    if (elementCount >= tableSize) {
        cout << "Таблица переполнена!" << endl;
        return;
    }

    for (int attempt = 0; attempt < tableSize; attempt++) {
        int index = (hash2(key) + attempt) % tableSize;

        if (table[index] == nullptr) {
            table[index] = new char[strlen(key) + 1];
            strcpy(table[index], key);
            elementCount++;
            return;
        } else if (strcmp(table[index], key) == 0) {
            return;
        }
    }
}

bool OpenHashTable::contains(const char* key) {
    for (int attempt = 0; attempt < tableSize; attempt++) {
        int index = (hash2(key) + attempt) % tableSize;
        if (table[index] == nullptr) {
            return false;
        } else if (strcmp(table[index], key) == 0) {
            return true;
        }
    }
    return false;
}

bool OpenHashTable::remove(const char* key) {
    for (int attempt = 0; attempt < tableSize; attempt++) {
        int index = (hash2(key) + attempt) % tableSize;
        if (table[index] != nullptr && strcmp(table[index], key) == 0) {
            delete[] table[index];
            table[index] = nullptr;
            elementCount--;
            return true;
        }
    }
    return false;
}

void OpenHashTable::print() const {
    cout << "Хэш-таблица (открытая адресация) '" << tableName << "':" << endl;
    for (int i = 0; i < tableSize; i++) {
        if (table[i] != nullptr) {
            cout << "  Ячейка " << i << ": " << table[i] << endl;
        }
    }
}

void OpenHashTable::save(ofstream& file) const {
    file << tableSize << " " << elementCount << " ";
    for (int i = 0; i < tableSize; i++) {
        if (table[i] != nullptr) {
            file << "1 " << table[i] << " ";
        } else {
            file << "0 ";
        }
    }
    file << endl;
}

void OpenHashTable::load(ifstream& file) {
    int newSize;
    file >> newSize >> elementCount;

    if (table != nullptr) {
        for (int i = 0; i < tableSize; i++) {
            if (table[i] != nullptr) {
                delete[] table[i];
            }
        }
        delete[] table;
    }

    tableSize = newSize;
    table = new char*[tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }

    for (int i = 0; i < tableSize; i++) {
        int hasValue;
        file >> hasValue;
        if (hasValue == 1) {
            string key;
            file >> key;
            table[i] = new char[key.length() + 1];
            strcpy(table[i], key.c_str());
        }
    }
}

ChainHashTable::~ChainHashTable() {
    for (int i = 0; i < tableSize; i++) {
        ChainNode* current = table[i];
        while (current != nullptr) {
            ChainNode* next = current->next;
            delete current;
            current = next;
        }
    }
    delete[] table;
}

OpenHashTable::~OpenHashTable() {
    for (int i = 0; i < tableSize; i++) {
        if (table[i] != nullptr) {
            delete[] table[i];
        }
    }
    delete[] table;
}

void ChainHashTable::setName(const char* name) {
    strcpy(tableName, name);
}

const char* ChainHashTable::getName() const {
    return tableName;
}

void OpenHashTable::setName(const char* name) {
    strcpy(tableName, name);
}

const char* OpenHashTable::getName() const {
    return tableName;
}
