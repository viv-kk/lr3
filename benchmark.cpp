#include <iostream>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iomanip>

#include "array.h"
#include "ForwardList.h"
#include "DoubleList.h"
#include "stack.h"
#include "queue.h"
#include "tree.h"
#include "HashTable.h"

using namespace std;
using namespace chrono;

const int ARRAY_OPS = 2500;
const int LIST_OPS = 1500;
const int STACK_OPS = 7500;
const int QUEUE_OPS = 7500;
const int TREE_OPS = 1500;
const int HASH_OPS = 2000;


template<typename Func>
long long measureTime(Func func, const string& operationName = "") {
    auto start = high_resolution_clock::now();
    func();
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}

void benchmarkArray() {
    DynamicArray arr;
    arr.setName("test_array");
    
    auto insertFunc = [&]() {
        for (int i = 0; i < ARRAY_OPS; i++) {
            arr.addToEnd("value" + to_string(i));
        }
    };
    
    auto accessFunc = [&]() {
        for (int i = 0; i < ARRAY_OPS / 2; i++) {
            if (i < arr.getLength()) {
                arr.getElement(i % arr.getLength());
            }
        }
    };
    
    long long insertTime = measureTime(insertFunc);
    long long accessTime = measureTime(accessFunc);
    
    cout << "| ARRAY    | " << setw(10) << (insertTime + accessTime) 
         << " | " << setw(9) << ARRAY_OPS << " |" << endl;
}

void benchmarkForwardList() {
    ForwardList list;
    list.setName("test_fnode");
    
    auto insertFunc = [&]() {
        for (int i = 0; i < LIST_OPS; i++) {
            if (i == 0) {
                list.create("value0");
            } else {
                list.addToEnd("value" + to_string(i));
            }
        }
    };
    
    auto findFunc = [&]() {
        for (int i = 0; i < LIST_OPS / 10; i++) {
            list.findNodeByValue("value" + to_string(i % LIST_OPS));
        }
    };
    
    long long insertTime = measureTime(insertFunc);
    long long findTime = measureTime(findFunc);
    
    cout << "| FNODE    | " << setw(10) << (insertTime + findTime) 
         << " | " << setw(9) << LIST_OPS << " |" << endl;
}

void benchmarkDoubleList() {
    DoubleList list;
    list.setName("test_lnode");
    
    auto insertFunc = [&]() {
        for (int i = 0; i < LIST_OPS; i++) {
            if (i == 0) {
                list.create("value0");
            } else {
                list.addToEnd("value" + to_string(i));
            }
        }
    };
    
    auto findFunc = [&]() {
        for (int i = 0; i < LIST_OPS / 10; i++) {
            list.findNodeByValue("value" + to_string(i % LIST_OPS));
        }
    };
    
    long long insertTime = measureTime(insertFunc);
    long long findTime = measureTime(findFunc);
    
    cout << "| LNODE    | " << setw(10) << (insertTime + findTime) 
         << " | " << setw(9) << LIST_OPS << " |" << endl;
}

void benchmarkStack() {
    Stack stack;
    stack.setName("test_stack");
    
    auto pushFunc = [&]() {
        for (int i = 0; i < STACK_OPS; i++) {
            stack.push("value" + to_string(i));
        }
    };
    
    auto popFunc = [&]() {
        for (int i = 0; i < STACK_OPS / 2; i++) {
            try {
                stack.pop();
            } catch (...) {

            }
        }
    };
    
    long long pushTime = measureTime(pushFunc);
    long long popTime = measureTime(popFunc);
    
    cout << "| STACK    | " << setw(10) << (pushTime + popTime) 
         << " | " << setw(9) << STACK_OPS << " |" << endl;
}

void benchmarkQueue() {
    Queue queue;
    queue.setName("test_queue");

    auto enqueueFunc = [&]() {
        for (int i = 0; i < QUEUE_OPS; i++) {
            string val = "value" + to_string(i);
            queue.enqueue(val);
        }
    };

    auto dequeueFunc = [&]() {
        for (int i = 0; i < QUEUE_OPS / 2; i++) {
            try {
                queue.dequeue();
            } catch (...) {

            }
        }
    };

    long long enqueueTime = measureTime(enqueueFunc);
    long long dequeueTime = measureTime(dequeueFunc);

    cout << "| QUEUE    | " << setw(10) << (enqueueTime + dequeueTime) 
         << " | " << setw(9) << QUEUE_OPS << " |" << endl;
}

void benchmarkTree() {
    RBTree tree;
    tree.setName("test_tree");

    auto insertFunc = [&]() {
        for (int i = 0; i < TREE_OPS; i++) {
            tree.insert(i);
        }
    };

    auto searchFunc = [&]() {
        for (int i = 0; i < TREE_OPS / 10; i++) {
            tree.search(i % TREE_OPS);
        }
    };

    long long insertTime = measureTime(insertFunc);
    long long searchTime = measureTime(searchFunc);

    cout << "| TREE     | " << setw(10) << (insertTime + searchTime) 
         << " | " << setw(9) << TREE_OPS << " |" << endl;
}

int main() {
    cout << "Запуск бенчмарков..." << endl;
    cout << endl;
    cout << "| Структура| Время (µs) | Операции  |" << endl;
    cout << "|----------|------------|-----------|" << endl;

    srand(time(nullptr));

    benchmarkForwardList();
    benchmarkDoubleList();
    benchmarkStack();
    benchmarkQueue();
    benchmarkTree();
    benchmarkArray();

    cout << endl;
    cout << "Все тесты завершены" << endl;

    return 0;
}
