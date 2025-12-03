#include "database.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <cstring>
#include <stdexcept>
using namespace std;

Database::Database() {
    init();
}

Database::~Database() {
    destroy();
}

void Database::init() {
    arrayCount = 0;
    forwardListCount = 0;
    doubleListCount = 0;
    stackCount = 0;
    queueCount = 0;
    treeCount = 0;
    chainTableCount = 0;
    openTableCount = 0;
}

void Database::destroy() {
    // Для массивов и списков достаточно сбросить счетчики
    // так как они уничтожаются автоматически
    arrayCount = 0;
    forwardListCount = 0;
    doubleListCount = 0;
    stackCount = 0;
    queueCount = 0;
    treeCount = 0;
    chainTableCount = 0;
    openTableCount = 0;
}

DynamicArray* Database::findArray(const char* name) {
    for (int i = 0; i < arrayCount; i++) {
        if (strcmp(arrays[i].getName(), name) == 0) {
            return &arrays[i];
        }
    }
    return nullptr;
}

ForwardList* Database::findForwardList(const char* name) {
    for (int i = 0; i < forwardListCount; i++) {
        if (strcmp(forwardLists[i].getName(), name) == 0) {
            return &forwardLists[i];
        }
    }
    return nullptr;
}

DoubleList* Database::findDoubleList(const char* name) {
    for (int i = 0; i < doubleListCount; i++) {
        if (strcmp(doubleLists[i].getName(), name) == 0) {
            return &doubleLists[i];
        }
    }
    return nullptr;
}

Stack* Database::findStack(const char* name) {
    for (int i = 0; i < stackCount; i++) {
        if (strcmp(stacks[i].getName(), name) == 0) {
            return &stacks[i];
        }
    }
    return nullptr;
}

Queue* Database::findQueue(const char* name) {
    for (int i = 0; i < queueCount; i++) {
        if (strcmp(queues[i].getName(), name) == 0) {
            return &queues[i];
        }
    }
    return nullptr;
}

RBTree* Database::findTree(const char* name) {
    for (int i = 0; i < treeCount; i++) {
        if (strcmp(trees[i].getName(), name) == 0) {
            return &trees[i];
        }
    }
    return nullptr;
}

ChainHashTable* Database::findChainTable(const char* name) {
    for (int i = 0; i < chainTableCount; i++) {
        if (strcmp(chainTables[i].getName(), name) == 0) {
            return &chainTables[i];
        }
    }
    return nullptr;
}

OpenHashTable* Database::findOpenTable(const char* name) {
    for (int i = 0; i < openTableCount; i++) {
        if (strcmp(openTables[i].getName(), name) == 0) {
            return &openTables[i];
        }
    }
    return nullptr;
}

void Database::saveToFile(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи: " << filename << endl;
        return;
    }

    file << "ARRAYS " << arrayCount << endl;
    for (int i = 0; i < arrayCount; i++) {
        file << arrays[i].getName() << " ";
        arrays[i].save(file);
        file << endl;
    }

    file << "FORWARD_LISTS " << forwardListCount << endl;
    for (int i = 0; i < forwardListCount; i++) {
        file << forwardLists[i].getName() << " ";
        forwardLists[i].save(file);
        file << endl;
    }

    file << "DOUBLE_LISTS " << doubleListCount << endl;
    for (int i = 0; i < doubleListCount; i++) {
        file << doubleLists[i].getName() << " ";
        doubleLists[i].save(file);
        file << endl;
    }

    file << "STACKS " << stackCount << endl;
    for (int i = 0; i < stackCount; i++) {
        file << stacks[i].getName() << " ";
        stacks[i].save(file);
        file << endl;
    }

    file << "QUEUES " << queueCount << endl;
    for (int i = 0; i < queueCount; i++) {
        file << queues[i].getName() << " ";
        queues[i].save(file);
        file << endl;
    }

    file << "TREES " << treeCount << endl;
    for (int i = 0; i < treeCount; i++) {
        file << trees[i].getName() << " ";
        trees[i].save(file);
        file << endl;
    }

    file << "CHAIN_TABLES " << chainTableCount << endl;
    for (int i = 0; i < chainTableCount; i++) {
        file << chainTables[i].getName() << " ";
        chainTables[i].save(file);
        file << endl;
    }

    file << "OPEN_TABLES " << openTableCount << endl;
    for (int i = 0; i < openTableCount; i++) {
        file << openTables[i].getName() << " ";
        openTables[i].save(file);
        file << endl;
    }

    file.close();
}

void Database::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Файл не найден, будет создан новый: " << filename << endl;
        return;
    }

    destroy();
    init();

    string section;
    int count;

    while (file >> section) {
        if (section == "ARRAYS") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name;
                file >> name;
                if (arrayCount < MAX_STRUCTURES) {
                    arrays[arrayCount].setName(name.c_str());
                    arrays[arrayCount].load(file);
                    arrayCount++;
                }
            }
        }
        else if (section == "FORWARD_LISTS") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name;
                file >> name;

                if (forwardListCount < MAX_STRUCTURES) {
                    forwardLists[forwardListCount].setName(name.c_str());
                    forwardLists[forwardListCount].load(file);
                    forwardListCount++;
                }
            }
        }
        else if (section == "DOUBLE_LISTS") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name;
                file >> name;
                if (doubleListCount < MAX_STRUCTURES) {
                    doubleLists[doubleListCount].setName(name.c_str());
                    doubleLists[doubleListCount].load(file);
                    doubleListCount++;
                }
            }
        }
        else if (section == "STACKS") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name;
                file >> name;

                if (stackCount < MAX_STRUCTURES) {
                    stacks[stackCount].setName(name.c_str());
                    stacks[stackCount].load(file);
                    stackCount++;
                }
            }
        }
        else if (section == "QUEUES") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name;
                file >> name;
                
                if (queueCount < MAX_STRUCTURES) {
                    queues[queueCount].setName(name.c_str());
                    queues[queueCount].load(file);
                    queueCount++;
                }
            }
        }
        else if (section == "TREES") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name;
                file >> name;
                
                if (treeCount < MAX_STRUCTURES) {
                    trees[treeCount].setName(name.c_str());
                    trees[treeCount].load(file);
                    treeCount++;
                }
            }
        }
        else if (section == "CHAIN_TABLES") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name;
                file >> name;
                
                if (chainTableCount < MAX_STRUCTURES) {
                    chainTables[chainTableCount].setName(name.c_str());
                    chainTables[chainTableCount].load(file);
                    chainTableCount++;
                }
            }
        }
        else if (section == "OPEN_TABLES") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name;
                file >> name;
                
                if (openTableCount < MAX_STRUCTURES) {
                    openTables[openTableCount].setName(name.c_str());
                    openTables[openTableCount].load(file);
                    openTableCount++;
                }
            }
        }
    }

    file.close();
}

void Database::processCommand(const string& command) {
    istringstream iss(command);
    string cmd, structName, op;
    int index;
    string value, targetValue;
    iss >> cmd;

    //----------------------------------массив----------------------------------
    if (cmd == "MPUSHTOEND") {
        iss >> structName >> value;
        DynamicArray* arr = findArray(structName.c_str());
        if (!arr) {
            if (arrayCount < MAX_STRUCTURES) {
                arrays[arrayCount].setName(structName.c_str());
                arr = &arrays[arrayCount];
                arrayCount++;
                cout << "Создан новый массив: " << structName << endl;
            }
        }
        if (arr) {
            arr->addToEnd(value);
            cout << value << endl;
        }
        else {
            cout << "Не удалось создать массив " << structName << endl;
        }
    }
    else if (cmd == "MPUSHTOINDEX") {
        iss >> structName >> index >> value;
        DynamicArray* arr = findArray(structName.c_str());
        if (!arr) {
            if (arrayCount < MAX_STRUCTURES) {
                arrays[arrayCount].setName(structName.c_str());
                arr = &arrays[arrayCount];
                arrayCount++;
                cout << "Создан новый массив: " << structName << endl;
            }
        }
        if (arr) {
            arr->addAtIndex(index, value);
            cout << value << endl;
        }
        else {
            cout << "Массив " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "MGET") {
        iss >> structName >> index;
        DynamicArray* arr = findArray(structName.c_str());
        if (arr) {
            cout << arr->getElement(index) << endl;
        }
        else {
            cout << "Массив " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "MDEL") {
        iss >> structName >> index;
        DynamicArray* arr = findArray(structName.c_str());
        if (arr) {
            arr->removeAtIndex(index);
            cout << "Удален элемент по индексу " << index << " из массива " << structName << endl;
        }
        else {
            cout << "Массив " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "MSET") {
        iss >> structName >> index >> value;
        DynamicArray* arr = findArray(structName.c_str());
        if (arr) {
            arr->setElement(index, value);
            cout << "Заменен элемент по индексу " << index << " в массиве " << structName << " на значение " << value << endl;
        }
        else {
            cout << "Массив " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "MLENGTH") {
        iss >> structName;
        DynamicArray* arr = findArray(structName.c_str());
        if (arr) {
            cout << arr->getLength() << endl;
        }
        else {
            cout << "Массив " << structName << " не найден" << endl;
        }
    }

    //----------------------------------односвязный список----------------------------------
    else if (cmd == "FPUSHHEAD") {
        iss >> structName >> value;
        ForwardList* list = findForwardList(structName.c_str());
        if (!list) {
            if (forwardListCount < MAX_STRUCTURES) {
                forwardLists[forwardListCount].setName(structName.c_str());
                forwardLists[forwardListCount].create(value);
                list = &forwardLists[forwardListCount];
                forwardListCount++;
                cout << "Создан новый односвязный список: " << structName << endl;
            }
        } else {
            list->addToBeginning(value);
        }
        if (list) {
            cout << value << endl;
        }
        else {
            cout << "Не удалось создать односвязный список " << structName << endl;
        }
    }
    else if (cmd == "FPUSHTAIL") {
        iss >> structName >> value;
        ForwardList* list = findForwardList(structName.c_str());
        if (!list) {
            if (forwardListCount < MAX_STRUCTURES) {
                forwardLists[forwardListCount].setName(structName.c_str());
                forwardLists[forwardListCount].create(value);
                list = &forwardLists[forwardListCount];
                forwardListCount++;
                cout << "Создан новый односвязный список: " << structName << endl;
            }
        } else {
            list->addToEnd(value);
        }
        if (list) {
            cout << value << endl;
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "FDELVALUE") {
        iss >> structName >> value;
        ForwardList* list = findForwardList(structName.c_str());
        if (list) {
            if (list->deleteByValue(value)) {
                cout << "Удален элемент " << value << " из односвязного списка " << structName << endl;
            }
            else {
                cout << "Элемент " << value << " не найден в односвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "FPUSHAFTER") {
        iss >> structName >> targetValue >> value;
        ForwardList* list = findForwardList(structName.c_str());
        if (list) {
            Node* targetNode = list->findNodeByValue(targetValue);
            if (targetNode) {
                list->addNode(targetNode, value);  // Исправлено: addNode вместо addAfterNode
                cout << value << endl;
            }
            else {
                cout << "Элемент " << targetValue << " не найден в односвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "FPUSHBEFORE") {
        iss >> structName >> targetValue >> value;
        ForwardList* list = findForwardList(structName.c_str());
        if (list) {
            Node* targetNode = list->findNodeByValue(targetValue);
            if (targetNode) {
                list->addBeforeNode(targetNode, value);
                cout << value << endl;
            }
            else {
                cout << "Элемент " << targetValue << " не найден в односвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "FDELAFTER") {
        iss >> structName >> targetValue;
        ForwardList* list = findForwardList(structName.c_str());
        if (list) {
            Node* targetNode = list->findNodeByValue(targetValue);
            if (targetNode) {
                list->deleteAfterNode(targetNode);
                cout << "Удален элемент после " << targetValue << " в односвязном списке " << structName << endl;
            }
            else {
                cout << "Элемент " << targetValue << " не найден в односвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "FDELBEFORE") {
        iss >> structName >> targetValue;
        ForwardList* list = findForwardList(structName.c_str());
        if (list) {
            Node* targetNode = list->findNodeByValue(targetValue);
            if (targetNode) {
                list->deleteBeforeNode(targetNode);
                cout << "Удален элемент до " << targetValue << " в односвязном списке " << structName << endl;
            }
            else {
                cout << "Элемент " << targetValue << " не найден в односвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "FFIND") {
        iss >> structName >> value;
        ForwardList* list = findForwardList(structName.c_str());
        if (list) {
            Node* found = list->findNodeByValue(value);
            if (found) {
                cout << "TRUE" << endl;
            }
            else {
                cout << "FALSE" << endl;
            }
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "FGET") {
        iss >> structName;
        ForwardList* list = findForwardList(structName.c_str());
        if (list) {
            try {
                cout << list->getFirst() << endl;  // Исправлено: getFirst вместо get
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }  
    else if (cmd == "FDELHEAD") {
        iss >> structName;
        ForwardList* list = findForwardList(structName.c_str());
        if (list) {
            list->deleteHead();
            cout << "Удален первый элемент из односвязного списка " << structName << endl;
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "FDELTAIL") {
        iss >> structName;
        ForwardList* list = findForwardList(structName.c_str());
        if (list) {
            list->deleteTail();
            cout << "Удален последний элемент из односвязного списка " << structName << endl;
        }
        else {
            cout << "Односвязный список " << structName << " не найден" << endl;
        }
    }

    //----------------------------------двусвязный список----------------------------------
    else if (cmd == "LPUSHHEAD") {
        iss >> structName >> value;
        DoubleList* list = findDoubleList(structName.c_str());
        if (!list) {
            if (doubleListCount < MAX_STRUCTURES) {
                doubleLists[doubleListCount].setName(structName.c_str());
                doubleLists[doubleListCount].create(value);
                list = &doubleLists[doubleListCount];
                doubleListCount++;
                cout << "Создан новый двусвязный список: " << structName << endl;
            }
        } else {
            list->addToBeginning(value);
        }
        if (list) {
            cout << value << endl;
        }
        else {
            cout << "Не удалось создать двусвязный список " << structName << endl;
        }
    }
    else if (cmd == "LPUSHTAIL") {
        iss >> structName >> value;
        DoubleList* list = findDoubleList(structName.c_str());
        if (!list) {
            if (doubleListCount < MAX_STRUCTURES) {
                doubleLists[doubleListCount].setName(structName.c_str());
                doubleLists[doubleListCount].create(value);
                list = &doubleLists[doubleListCount];
                doubleListCount++;
                cout << "Создан новый двусвязный список: " << structName << endl;
            }
        } else {
            list->addToEnd(value);
        }
        if (list) {
            cout << value << endl;
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "LPUSHAFTER") {
        iss >> structName >> targetValue >> value;
        DoubleList* list = findDoubleList(structName.c_str());
        if (list) {
            DNode* targetNode = list->findNodeByValue(targetValue);
            if (targetNode) {
                list->addAfterNode(targetNode, value);
                cout << value << endl;
            }
            else {
                cout << "Элемент " << targetValue << " не найден в двусвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "LPUSHBEFORE") {
        iss >> structName >> targetValue >> value;
        DoubleList* list = findDoubleList(structName.c_str());
        if (list) {
            DNode* targetNode = list->findNodeByValue(targetValue);
            if (targetNode) {
                list->addBeforeNode(targetNode, value);
                cout << value << endl;
            }
            else {
                cout << "Элемент " << targetValue << " не найден в двусвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "LDELVALUE") {
        iss >> structName >> value;
        DoubleList* list = findDoubleList(structName.c_str());
        if (list) {
            if (list->deleteByValue(value)) {
                cout << "Удален элемент " << value << " из двусвязного списка " << structName << endl;
            }
            else {
                cout << "Элемент " << value << " не найден в двусвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "LDELAFTER") {
        iss >> structName >> targetValue;
        DoubleList* list = findDoubleList(structName.c_str());
        if (list) {
            DNode* targetNode = list->findNodeByValue(targetValue);
            if (targetNode) {
                list->deleteAfterNode(targetNode);
                cout << "Удален элемент после " << targetValue << " в двусвязном списке " << structName << endl;
            }
            else {
                cout << "Элемент " << targetValue << " не найден в двусвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "LDELBEFORE") {
        iss >> structName >> targetValue;
        DoubleList* list = findDoubleList(structName.c_str());
        if (list) {
            DNode* targetNode = list->findNodeByValue(targetValue);
            if (targetNode) {
                list->deleteBeforeNode(targetNode);
                cout << "Удален элемент до " << targetValue << " в двусвязном списке " << structName << endl;
            }
            else {
                cout << "Элемент " << targetValue << " не найден в двусвязном списке " << structName << endl;
            }
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "LDELHEAD") {
        iss >> structName;
        DoubleList* list = findDoubleList(structName.c_str());
        if (list) {
            list->deleteHead();
            cout << "Удален первый элемент из двусвязного списка " << structName << endl;
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "LDELTAIL") {
        iss >> structName;
        DoubleList* list = findDoubleList(structName.c_str());
        if (list) {
            list->deleteTail();
            cout << "Удален последний элемент из двусвязного списка " << structName << endl;
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "LFIND") {
        iss >> structName >> value;
        DoubleList* list = findDoubleList(structName.c_str());
        if (list) {
            DNode* found = list->findNodeByValue(value);
            if (found) {
                cout << "TRUE" << endl;
            }
            else {
                cout << "FALSE" << endl;
            }
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "LGET") {
        iss >> structName;
        DoubleList* list = findDoubleList(structName.c_str());
        if (list) {
            try {
                cout << list->getFirst() << endl;  // Исправлено: getFirst вместо get
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else {
            cout << "Двусвязный список " << structName << " не найден" << endl;
        }
    }

    //----------------------------------стек----------------------------------
    else if (cmd == "SPUSH") {
        iss >> structName >> value;
        Stack* stack = findStack(structName.c_str());
        if (!stack) {
            if (stackCount < MAX_STRUCTURES) {
                stacks[stackCount].setName(structName.c_str());
                stack = &stacks[stackCount];
                stackCount++;
                cout << "Создан новый стек: " << structName << endl;
            }
        }
        if (stack) {
            stack->push(value);
            cout << value << endl;
        }
        else {
            cout << "Не удалось создать стек " << structName << endl;
        }
    }
    else if (cmd == "SPOP") {
        iss >> structName;
        Stack* stack = findStack(structName.c_str());
        if (stack) {
            try {
                string popped = stack->pop();
                cout << popped << endl;
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else {
            cout << "Стек " << structName << " не найден" << endl;
        }
    }
    else if (cmd == "SGET") {
        iss >> structName;
        Stack* stack = findStack(structName.c_str());
        if (stack) {
            try {
                cout << stack->peek() << endl;  // Исправлено: peek вместо get
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else {
            cout << "Стек " << structName << " не найден" << endl;
        }
    }

    //----------------------------------очередь----------------------------------
    else if (cmd == "QPUSH") {
        iss >> structName >> value;
        Queue* queue = findQueue(structName.c_str());
        if (!queue) {
            if (queueCount < MAX_STRUCTURES) {
                queues[queueCount].setName(structName.c_str());
                queue = &queues[queueCount];
                queueCount++;
                cout << "Создана новая очередь: " << structName << endl;
            }
        }
        if (queue) {
            queue->enqueue(value);  // Исправлено: enqueue вместо push
            cout << value << endl;
        }
        else {
            cout << "Не удалось создать очередь " << structName << endl;
        }
    }
    else if (cmd == "QPOP") {
        iss >> structName;
        Queue* queue = findQueue(structName.c_str());
        if (queue) {
            try {
                string popped = queue->dequeue();  // Исправлено: dequeue вместо pop
                cout << popped << endl;
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else {
            cout << "Очередь " << structName << " не найдена" << endl;
        }
    }
    else if (cmd == "QGET") {
        iss >> structName;
        Queue* queue = findQueue(structName.c_str());
        if (queue) {
            try {
                string front = queue->peek();  // Исправлено: peek вместо get
                cout << front << endl;
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        else {
            cout << "Очередь " << structName << " не найдена" << endl;
        }
    }

    //----------------------------------красно-черное дерево----------------------------------
    else if (cmd == "TINSERT") {
        iss >> structName >> value;
        RBTree* tree = findTree(structName.c_str());
        if (!tree) {
            if (treeCount < MAX_STRUCTURES) {
                trees[treeCount].setName(structName.c_str());
                tree = &trees[treeCount];
                treeCount++;
                cout << "Создано новое красно-черное дерево: " << structName << endl;
            }
        }
        if (tree) {
            tree->insert(stoi(value));
            cout << value << endl;
        }
        else {
            cout << "Не удалось создать дерево " << structName << endl;
        }
    }
    else if (cmd == "TDELETE") {
        iss >> structName >> value;
        RBTree* tree = findTree(structName.c_str());
        if (tree) {
            if (tree->remove(stoi(value))) {
                cout << "Удален элемент " << value << " из дерева " << structName << endl;
            }
            else {
                cout << "Элемент " << value << " не найден в дереве " << structName << endl;
            }
        }
        else {
            cout << "Дерево " << structName << " не найдено" << endl;
        }
    }
    else if (cmd == "TSEARCH") {
        iss >> structName >> value;
        RBTree* tree = findTree(structName.c_str());
        if (tree) {
            if (tree->search(stoi(value))) {
                cout << "TRUE" << endl;
            }
            else {
                cout << "FALSE" << endl;
            }
        }
        else {
            cout << "Дерево " << structName << " не найдено" << endl;
        }
    }

    //----------------------------------хэш-таблица (метод цепочек)----------------------------------
    else if (cmd == "CHINSERT") {
        iss >> structName >> value;
        ChainHashTable* table = findChainTable(structName.c_str());
        if (!table) {
            if (chainTableCount < MAX_STRUCTURES) {
                chainTables[chainTableCount].setName(structName.c_str());
                table = &chainTables[chainTableCount];
                chainTableCount++;
                cout << "Создана новая хэш-таблица (метод цепочек): " << structName << endl;
            }
        }
        if (table) {
            table->insert(value.c_str());
            cout << value << endl;
        }
        else {
            cout << "Не удалось создать хэш-таблицу " << structName << endl;
        }
    }
    else if (cmd == "CHCONTAINS") {
        iss >> structName >> value;
        ChainHashTable* table = findChainTable(structName.c_str());
        if (table) {
            if (table->contains(value.c_str())) {
                cout << "TRUE" << endl;
            }
            else {
                cout << "FALSE" << endl;
            }
        }
        else {
            cout << "Хэш-таблица " << structName << " не найдена" << endl;
        }
    }
    else if (cmd == "CHREMOVE") {
        iss >> structName >> value;
        ChainHashTable* table = findChainTable(structName.c_str());
        if (table) {
            if (table->remove(value.c_str())) {
                cout << "Удален элемент " << value << " из хэш-таблицы " << structName << endl;
            }
            else {
                cout << "Элемент " << value << " не найден в хэш-таблице " << structName << endl;
            }
        }
        else {
            cout << "Хэш-таблица " << structName << " не найдена" << endl;
        }
    }
    else if (cmd == "CHPRINT") {
        iss >> structName;
        ChainHashTable* table = findChainTable(structName.c_str());
        if (table) {
            table->print();
        }
        else {
            cout << "Хэш-таблица " << structName << " не найдена" << endl;
        }
    }

    //----------------------------------хэш-таблица (открытая адресация)----------------------------------
    else if (cmd == "OHINSERT") {
        iss >> structName >> value;
        OpenHashTable* table = findOpenTable(structName.c_str());
        if (!table) {
            if (openTableCount < MAX_STRUCTURES) {
                openTables[openTableCount].setName(structName.c_str());
                table = &openTables[openTableCount];
                openTableCount++;
                cout << "Создана новая хэш-таблица (открытая адресация): " << structName << endl;
            }
        }
        if (table) {
            table->insert(value.c_str());
            cout << value << endl;
        }
        else {
            cout << "Не удалось создать хэш-таблицу " << structName << endl;
        }
    }
    else if (cmd == "OHCONTAINS") {
        iss >> structName >> value;
        OpenHashTable* table = findOpenTable(structName.c_str());
        if (table) {
            if (table->contains(value.c_str())) {
                cout << "TRUE" << endl;
            }
            else {
                cout << "FALSE" << endl;
            }
        }
        else {
            cout << "Хэш-таблица " << structName << " не найдена" << endl;
        }
    }
    else if (cmd == "OHREMOVE") {
        iss >> structName >> value;
        OpenHashTable* table = findOpenTable(structName.c_str());
        if (table) {
            if (table->remove(value.c_str())) {
                cout << "Удален элемент " << value << " из хэш-таблицы " << structName << endl;
            }
            else {
                cout << "Элемент " << value << " не найден в хэш-таблице " << structName << endl;
            }
        }
        else {
            cout << "Хэш-таблица " << structName << " не найдена" << endl;
        }
    }
    else if (cmd == "OHPRINT") {
        iss >> structName;
        OpenHashTable* table = findOpenTable(structName.c_str());
        if (table) {
            table->print();
        }
        else {
            cout << "Хэш-таблица " << structName << " не найдена" << endl;
        }
    }

    else if (cmd == "PRINT") {
        cout << "Все структуры" << endl;

        for (int i = 0; i < arrayCount; i++) {
            arrays[i].print();
        }

        for (int i = 0; i < forwardListCount; i++) {
            forwardLists[i].print();
        }

        for (int i = 0; i < doubleListCount; i++) {
            doubleLists[i].print();
        }

        for (int i = 0; i < stackCount; i++) {
            stacks[i].print();
        }

        for (int i = 0; i < queueCount; i++) {
            queues[i].print();
        }

        for (int i = 0; i < treeCount; i++) {
            trees[i].print();
        }

        for (int i = 0; i < chainTableCount; i++) {
            chainTables[i].print();
        }

        for (int i = 0; i < openTableCount; i++) {
            openTables[i].print();
        }
    }
    else {
        cout << "Неизвестная команда: " << cmd << endl;
    }
}
