#define BOOST_TEST_MODULE AllDataStructuresTests
#include <boost/test/included/unit_test.hpp>
#include <fstream>
#include <sstream>
#include <cstring>

#include "array.h"
#include "ForwardList.h"
#include "DoubleList.h"
#include "stack.h"
#include "queue.h"
#include "tree.h"
#include "HashTable.h"

using namespace std;

//тест вывода
struct CoutRedirect {
    CoutRedirect() {//конст сохр старый буф и заменяем на новый
        old = cout.rdbuf(buffer.rdbuf());
    }
    
    ~CoutRedirect() {//восстанавливает ориг буфер
        cout.rdbuf(old);
    }
    
    string getOutput() const {//вывод перехватывает и в строку
        return buffer.str();
    }
    
    void clear() {
        buffer.str("");
    }
    
private:
    stringstream buffer;//хранение вывода
    streambuf* old;//ориг буфер
};

//масств
BOOST_AUTO_TEST_SUITE(DynamicArraySuite)//начало тестов

BOOST_AUTO_TEST_CASE(Array_BasicOperations) {
    DynamicArray arr(5);
    BOOST_CHECK_EQUAL(arr.getLength(), 0);//проверка что длина 0
    
    arr.addToEnd("first");
    arr.addToEnd("second");
    BOOST_CHECK_EQUAL(arr.getLength(), 2);//длина
    BOOST_CHECK_EQUAL(arr.getElement(0), "first");//значения
    BOOST_CHECK_EQUAL(arr.getElement(1), "second");
}

BOOST_AUTO_TEST_CASE(Array_AddAtIndex) {
    DynamicArray arr(3);
    arr.addToEnd("A");
    arr.addToEnd("C");
    arr.addAtIndex(1, "B");
    
    BOOST_CHECK_EQUAL(arr.getLength(), 3);
    BOOST_CHECK_EQUAL(arr.getElement(0), "A");
    BOOST_CHECK_EQUAL(arr.getElement(1), "B");
    BOOST_CHECK_EQUAL(arr.getElement(2), "C");
    
    arr.addAtIndex(0, "Z");
    BOOST_CHECK_EQUAL(arr.getElement(0), "Z");
    
    arr.addAtIndex(4, "D");
    BOOST_CHECK_EQUAL(arr.getElement(4), "D");
}

BOOST_AUTO_TEST_CASE(Array_RemoveAtIndex) {
    DynamicArray arr(3);
    arr.addToEnd("A");
    arr.addToEnd("B");
    arr.addToEnd("C");
    arr.removeAtIndex(1);
    BOOST_CHECK_EQUAL(arr.getLength(), 2);
    BOOST_CHECK_EQUAL(arr.getElement(0), "A");
    BOOST_CHECK_EQUAL(arr.getElement(1), "C");
    
    arr.removeAtIndex(0);
    BOOST_CHECK_EQUAL(arr.getLength(), 1);
    BOOST_CHECK_EQUAL(arr.getElement(0), "C");
    
    arr.removeAtIndex(0);
    BOOST_CHECK_EQUAL(arr.getLength(), 0);
}

BOOST_AUTO_TEST_CASE(Array_GetSetElement) {
    DynamicArray arr(3);
    arr.addToEnd("apple");
    arr.addToEnd("banana");
    
    BOOST_CHECK_EQUAL(arr.getElement(0), "apple");
    arr.setElement(0, "orange");
    BOOST_CHECK_EQUAL(arr.getElement(0), "orange");
    
    BOOST_CHECK_EQUAL(arr.getElement(1), "banana");
    arr.setElement(1, "grape");
    BOOST_CHECK_EQUAL(arr.getElement(1), "grape");
}

BOOST_AUTO_TEST_CASE(Array_OutOfBoundsExceptions) {//искл при выходе за границф
    DynamicArray arr(2);
    
    BOOST_CHECK_THROW(arr.getElement(0), out_of_range);
    BOOST_CHECK_THROW(arr.setElement(0, "test"), out_of_range);
    BOOST_CHECK_THROW(arr.removeAtIndex(0), out_of_range);
    BOOST_CHECK_THROW(arr.addAtIndex(1, "test"), out_of_range);
    
    arr.addToEnd("A");
    BOOST_CHECK_NO_THROW(arr.getElement(0));
    BOOST_CHECK_THROW(arr.getElement(1), out_of_range);
    BOOST_CHECK_THROW(arr.addAtIndex(2, "test"), out_of_range);
}

BOOST_AUTO_TEST_CASE(Array_NameOperations) {//имя
    DynamicArray arr(5);
    arr.setName("test_array");
    BOOST_CHECK_EQUAL(strcmp(arr.getName(), "test_array"), 0);
}

BOOST_AUTO_TEST_CASE(Array_Print) {//вфывод в консоль
    DynamicArray arr(2);
    arr.setName("test");
    arr.addToEnd("one");
    arr.addToEnd("two");
    
    CoutRedirect cr;//для перехвата вывода
    arr.print();
    string output = cr.getOutput();
    
    BOOST_CHECK(output.find("Массив test:") != string::npos);//наличие ожидаемой строки на выходе
    BOOST_CHECK(!output.empty());
}

BOOST_AUTO_TEST_CASE(Array_SaveLoad) {//сохранение и загрузка
    DynamicArray arr1(3);
    arr1.setName("array1");
    arr1.addToEnd("apple");
    arr1.addToEnd("banana");
    arr1.addToEnd("cherry");
    
    ofstream out("test_array.dat");//сохоанение
    arr1.save(out);
    out.close();
    
    DynamicArray arr2(1);//загрузка
    ifstream in("test_array.dat");
    arr2.load(in);
    in.close();
    
    BOOST_CHECK_EQUAL(arr2.getLength(), 3);
    BOOST_CHECK_EQUAL(arr2.getElement(0), "apple");
    BOOST_CHECK_EQUAL(arr2.getElement(1), "banana");
    BOOST_CHECK_EQUAL(arr2.getElement(2), "cherry");
    
    remove("test_array.dat");
}

BOOST_AUTO_TEST_CASE(Array_Resize) {
    DynamicArray arr(2);
    arr.addToEnd("1");
    arr.addToEnd("2");
    arr.addToEnd("3");
    
    BOOST_CHECK_EQUAL(arr.getLength(), 3);
    BOOST_CHECK_EQUAL(arr.getElement(2), "3");
}

BOOST_AUTO_TEST_SUITE_END()

//односвяз список
BOOST_AUTO_TEST_SUITE(ForwardListSuite)

BOOST_AUTO_TEST_CASE(ForwardList_CreateAndBasics) {
    ForwardList list;
    list.create("first");
    
    BOOST_CHECK_EQUAL(list.getFirst(), "first");
    BOOST_CHECK(list.findNodeByValue("first") != nullptr);
    BOOST_CHECK(list.findNodeByValue("nonexistent") == nullptr);
}

BOOST_AUTO_TEST_CASE(ForwardList_AddOperations) {
    ForwardList list;
    list.create("A");
    
    list.addToEnd("B");
    list.addToEnd("C");
    BOOST_CHECK(list.findNodeByValue("C") != nullptr);
    
    list.addToBeginning("Z");
    BOOST_CHECK_EQUAL(list.getFirst(), "Z");
}

BOOST_AUTO_TEST_CASE(ForwardList_AddBeforeAfter) {
    ForwardList list;
    list.create("A");
    list.addToEnd("C");
    
    Node* nodeA = list.findNodeByValue("A");
    BOOST_REQUIRE(nodeA != nullptr);
    
    list.addNode(nodeA, "B");
    BOOST_CHECK(list.findNodeByValue("B") != nullptr);
    
    list.addBeforeNode(nodeA, "Z");
    BOOST_CHECK_EQUAL(list.getFirst(), "Z");
}

BOOST_AUTO_TEST_CASE(ForwardList_DeleteOperations) {
    ForwardList list;
    list.create("A");
    list.addToEnd("B");
    list.addToEnd("C");
    list.addToEnd("D");
    
    list.deleteHead();
    BOOST_CHECK_EQUAL(list.getFirst(), "B");
    
    list.deleteTail();
    BOOST_CHECK(list.findNodeByValue("D") == nullptr);
    
    list.addToEnd("E");
    BOOST_CHECK(list.deleteByValue("C"));
    BOOST_CHECK(!list.deleteByValue("nonexistent"));
    
    Node* nodeB = list.findNodeByValue("B");
    BOOST_REQUIRE(nodeB != nullptr);
    list.addNode(nodeB, "X");
    list.deleteAfterNode(nodeB);
    BOOST_CHECK(list.findNodeByValue("X") == nullptr);
}

BOOST_AUTO_TEST_CASE(ForwardList_DeleteBefore) {
    ForwardList list;
    list.create("A");
    list.addToEnd("B");
    list.addToEnd("C");
    
    Node* nodeC = list.findNodeByValue("C");
    BOOST_REQUIRE(nodeC != nullptr);
    
    list.deleteBeforeNode(nodeC);
    BOOST_CHECK(list.findNodeByValue("B") == nullptr);
    
    Node* nodeA = list.findNodeByValue("A");
    list.deleteBeforeNode(nodeA);
    BOOST_CHECK(list.findNodeByValue("A") != nullptr);
}

BOOST_AUTO_TEST_CASE(ForwardList_NameAndPrint) {
    ForwardList list;
    list.setName("mylist");
    list.create("test");
    
    BOOST_CHECK_EQUAL(strcmp(list.getName(), "mylist"), 0);
    
    CoutRedirect cr;
    list.print();
    string output = cr.getOutput();
    
    BOOST_CHECK(output.find("Односвязный список") != string::npos);
    BOOST_CHECK(!output.empty());
}

BOOST_AUTO_TEST_CASE(ForwardList_SaveLoad) {
    ForwardList list1;
    list1.create("A");
    list1.addToEnd("B");
    list1.addToEnd("C");
    
    ofstream out("test_forwardlist.dat");
    list1.save(out);
    out.close();
    
    ForwardList list2;
    ifstream in("test_forwardlist.dat");
    list2.load(in);
    in.close();
    
    BOOST_CHECK(list2.findNodeByValue("A") != nullptr);
    BOOST_CHECK(list2.findNodeByValue("B") != nullptr);
    BOOST_CHECK(list2.findNodeByValue("C") != nullptr);
    
    remove("test_forwardlist.dat");
}

BOOST_AUTO_TEST_CASE(ForwardList_EmptyListOperations) {
    ForwardList list;
    
    BOOST_CHECK_THROW(list.getFirst(), runtime_error);
    list.deleteHead();
    list.deleteTail();
    BOOST_CHECK(!list.deleteByValue("anything"));
    
    CoutRedirect cr;
    list.print();
    string output = cr.getOutput();
    BOOST_CHECK(!output.empty());
}

BOOST_AUTO_TEST_SUITE_END()

//двусвяз список
BOOST_AUTO_TEST_SUITE(DoubleListSuite)

BOOST_AUTO_TEST_CASE(DoubleList_BasicOperations) {
    DoubleList list;
    list.create("first");
    
    BOOST_CHECK_EQUAL(list.getFirst(), "first");
    BOOST_CHECK(list.findNodeByValue("first") != nullptr);
}

BOOST_AUTO_TEST_CASE(DoubleList_AddToEndAndBeginning) {
    DoubleList list;
    list.create("A");
    
    list.addToEnd("B");
    list.addToEnd("C");
    BOOST_CHECK(list.findNodeByValue("C") != nullptr);
    
    list.addToBeginning("Z");
    BOOST_CHECK_EQUAL(list.getFirst(), "Z");
}

BOOST_AUTO_TEST_CASE(DoubleList_AddBeforeAfter) {
    DoubleList list;
    list.create("A");
    list.addToEnd("C");
    
    DNode* nodeA = list.findNodeByValue("A");
    DNode* nodeC = list.findNodeByValue("C");
    BOOST_REQUIRE(nodeA != nullptr);
    BOOST_REQUIRE(nodeC != nullptr);
    
    list.addBeforeNode(nodeC, "B");
    BOOST_CHECK(list.findNodeByValue("B") != nullptr);
    
    list.addAfterNode(nodeA, "X");
    BOOST_CHECK(list.findNodeByValue("X") != nullptr);
    
    list.addBeforeNode(list.findNodeByValue("Z"), "Y");
    list.addAfterNode(nullptr, "W");
}

BOOST_AUTO_TEST_CASE(DoubleList_DeleteOperations) {
    DoubleList list;
    list.create("A");
    list.addToEnd("B");
    list.addToEnd("C");
    list.addToEnd("D");
    
    list.deleteHead();
    BOOST_CHECK_EQUAL(list.getFirst(), "B");
    BOOST_CHECK(list.findNodeByValue("A") == nullptr);
    
    list.deleteTail();
    BOOST_CHECK(list.findNodeByValue("D") == nullptr);
    
    BOOST_CHECK(list.deleteByValue("C"));
    BOOST_CHECK(!list.deleteByValue("nonexistent"));
    
    list.addToEnd("E");
    list.addToEnd("F");
    DNode* nodeE = list.findNodeByValue("E");
    BOOST_REQUIRE(nodeE != nullptr);
    
    list.deleteBeforeNode(nodeE);
    BOOST_CHECK(list.findNodeByValue("B") == nullptr);
    
    list.deleteAfterNode(nodeE);
    BOOST_CHECK(list.findNodeByValue("F") == nullptr);
}

BOOST_AUTO_TEST_CASE(DoubleList_NameAndPrint) {
    DoubleList list;
    list.setName("doublelist");
    list.create("item1");
    list.addToEnd("item2");
    
    BOOST_CHECK_EQUAL(strcmp(list.getName(), "doublelist"), 0);
    
    CoutRedirect cr;
    list.print();
    string output = cr.getOutput();
    
    BOOST_CHECK(output.find("Двусвязный список") != string::npos);
    BOOST_CHECK(!output.empty());
}

BOOST_AUTO_TEST_CASE(DoubleList_SaveLoad) {
    DoubleList list1;
    list1.create("1");
    list1.addToEnd("2");
    list1.addToEnd("3");
    
    ofstream out("test_doublelist.dat");
    list1.save(out);
    out.close();
    
    DoubleList list2;
    ifstream in("test_doublelist.dat");
    list2.load(in);
    in.close();
    
    BOOST_CHECK(list2.findNodeByValue("1") != nullptr);
    BOOST_CHECK(list2.findNodeByValue("2") != nullptr);
    BOOST_CHECK(list2.findNodeByValue("3") != nullptr);
    
    remove("test_doublelist.dat");
}

BOOST_AUTO_TEST_CASE(DoubleList_EdgeCases) {
    DoubleList list;
    
    BOOST_CHECK_THROW(list.getFirst(), runtime_error);
    list.deleteHead();
    list.deleteTail();
    BOOST_CHECK(!list.deleteByValue("anything"));
    
    list.create("single");
    list.deleteHead();
    BOOST_CHECK_THROW(list.getFirst(), runtime_error);
}

BOOST_AUTO_TEST_SUITE_END()

//стек
BOOST_AUTO_TEST_SUITE(StackSuite)

BOOST_AUTO_TEST_CASE(Stack_BasicOperations) {//база стека
    Stack stack;
    stack.create();
    
    stack.push("first");
    stack.push("second");
    stack.push("third");
    
    BOOST_CHECK_EQUAL(stack.peek(), "third");
    BOOST_CHECK_EQUAL(stack.pop(), "third");
    BOOST_CHECK_EQUAL(stack.pop(), "second");
    BOOST_CHECK_EQUAL(stack.pop(), "first");
}

BOOST_AUTO_TEST_CASE(Stack_EmptyStackExceptions) {//искл
    Stack stack;
    stack.create();
    
    BOOST_CHECK_THROW(stack.pop(), runtime_error);
    BOOST_CHECK_THROW(stack.peek(), runtime_error);
    

    stack.push("test");
    stack.pop();
    BOOST_CHECK_THROW(stack.pop(), runtime_error);
}

BOOST_AUTO_TEST_CASE(Stack_NameAndPrint) {
    Stack stack;
    stack.setName("mystack");
    stack.create();
    
    BOOST_CHECK_EQUAL(strcmp(stack.getName(), "mystack"), 0);
    
    stack.push("A");
    stack.push("B");
    
    CoutRedirect cr;
    stack.print();
    string output = cr.getOutput();
    
    BOOST_CHECK(output.find("Стек") != string::npos);
    BOOST_CHECK(!output.empty());
}

BOOST_AUTO_TEST_CASE(Stack_SaveLoad) {
    Stack stack1;
    stack1.setName("stack1");
    stack1.create();
    stack1.push("first");
    stack1.push("second");
    stack1.push("third");
    
    ofstream out("test_stack.dat");
    stack1.save(out);
    out.close();
    
    Stack stack2;
    ifstream in("test_stack.dat");
    stack2.load(in);
    in.close();
    
    BOOST_CHECK_EQUAL(stack2.pop(), "third");
    BOOST_CHECK_EQUAL(stack2.pop(), "second");
    BOOST_CHECK_EQUAL(stack2.pop(), "first");
    
    remove("test_stack.dat");
}

BOOST_AUTO_TEST_CASE(Stack_Destruction) {
    Stack* stack = new Stack();
    stack->create();
    stack->push("test1");
    stack->push("test2");
    delete stack;//краш?
    BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()

//очередь
BOOST_AUTO_TEST_SUITE(QueueSuite)

BOOST_AUTO_TEST_CASE(Queue_BasicOperations) {
    Queue queue;
    queue.create();
    
    string s1 = "first";
    string s2 = "second";
    string s3 = "third";
    
    queue.enqueue(s1);
    queue.enqueue(s2);
    queue.enqueue(s3);
    
    BOOST_CHECK_EQUAL(queue.peek(), "first");
    BOOST_CHECK_EQUAL(queue.dequeue(), "first");
    BOOST_CHECK_EQUAL(queue.dequeue(), "second");
    BOOST_CHECK_EQUAL(queue.dequeue(), "third");
}

BOOST_AUTO_TEST_CASE(Queue_EmptyQueueExceptions) {
    Queue queue;
    queue.create();
    
    BOOST_CHECK_THROW(queue.dequeue(), runtime_error);
    BOOST_CHECK_THROW(queue.peek(), runtime_error);
}

BOOST_AUTO_TEST_CASE(Queue_NameAndPrint) {
    Queue queue;
    queue.setName("myqueue");
    queue.create();
    
    BOOST_CHECK_EQUAL(strcmp(queue.getName(), "myqueue"), 0);
    
    string s1 = "A";
    string s2 = "B";
    queue.enqueue(s1);
    queue.enqueue(s2);
    
    CoutRedirect cr;
    queue.print();
    string output = cr.getOutput();
    
    BOOST_CHECK(output.find("Очередь") != string::npos);
    BOOST_CHECK(!output.empty());
}

BOOST_AUTO_TEST_CASE(Queue_SaveLoad) {
    Queue queue1;
    queue1.setName("queue1");
    queue1.create();
    
    string s1 = "first";
    string s2 = "second";
    string s3 = "third";
    queue1.enqueue(s1);
    queue1.enqueue(s2);
    queue1.enqueue(s3);
    
    ofstream out("test_queue.dat");
    queue1.save(out);
    out.close();
    
    Queue queue2;
    ifstream in("test_queue.dat");
    queue2.load(in);
    in.close();
    
    BOOST_CHECK_EQUAL(queue2.dequeue(), "first");
    BOOST_CHECK_EQUAL(queue2.dequeue(), "second");
    BOOST_CHECK_EQUAL(queue2.dequeue(), "third");
    
    remove("test_queue.dat");
}

BOOST_AUTO_TEST_SUITE_END()

//кчд
BOOST_AUTO_TEST_SUITE(RBTreeSuite)

BOOST_AUTO_TEST_CASE(RBTree_CreateDestroy) {
    RBTree tree;
    tree.create();
    
    BOOST_CHECK(!tree.search(42));
    
    RBTree* pTree = new RBTree();
    pTree->create();
    pTree->insert(10);
    delete pTree;
    BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(RBTree_InsertSearch) {//обработка дубликатов
    RBTree tree;
    tree.create();
    
    tree.insert(10);
    tree.insert(20);
    tree.insert(5);
    tree.insert(15);
    tree.insert(25);
    
    BOOST_CHECK(tree.search(10));
    BOOST_CHECK(tree.search(20));
    BOOST_CHECK(tree.search(5));
    BOOST_CHECK(tree.search(15));
    BOOST_CHECK(tree.search(25));
    BOOST_CHECK(!tree.search(100));
    BOOST_CHECK(!tree.search(-5));
    
    tree.insert(10);
    BOOST_CHECK(tree.search(10));
}

BOOST_AUTO_TEST_CASE(RBTree_Remove) {
    RBTree tree;
    tree.create();
    
    tree.insert(10);
    tree.insert(20);
    tree.insert(5);
    tree.insert(15);
    tree.insert(25);
    
    BOOST_CHECK(tree.remove(15));
    BOOST_CHECK(!tree.search(15));
    BOOST_CHECK(tree.search(10));
    BOOST_CHECK(tree.search(20));
    
    BOOST_CHECK(tree.remove(10));
    BOOST_CHECK(!tree.search(10));
    
    BOOST_CHECK(!tree.remove(100));
   
    BOOST_CHECK(tree.remove(5));
    BOOST_CHECK(tree.remove(20));
    BOOST_CHECK(tree.remove(25));
    
    BOOST_CHECK_THROW(tree.getRoot(), runtime_error);
}

BOOST_AUTO_TEST_CASE(RBTree_GetRoot) {//корень
    RBTree tree;
    tree.create();
    
    BOOST_CHECK_THROW(tree.getRoot(), runtime_error);
    
    tree.insert(42);
    BOOST_CHECK_EQUAL(tree.getRoot(), 42);
    
    tree.insert(20);
    tree.insert(60);
    int root = tree.getRoot();
    BOOST_CHECK(root == 42 || root == 20 || root == 60);
}

BOOST_AUTO_TEST_CASE(RBTree_NameAndPrint) {
    RBTree tree;
    tree.setName("mytree");
    tree.create();
    
    BOOST_CHECK_EQUAL(strcmp(tree.getName(), "mytree"), 0);
    
    tree.insert(10);
    tree.insert(20);
    tree.insert(5);
    
    CoutRedirect cr;
    tree.print();
    string output = cr.getOutput();
    
    BOOST_CHECK(output.find("Красно-черное дерево") != string::npos);
    BOOST_CHECK(!output.empty());
    
    RBTree tree2;
    tree2.setName("empty");
    tree2.create();
    
    CoutRedirect cr2;
    tree2.print();
    output = cr2.getOutput();
    
    BOOST_CHECK(output.find("пустое") != string::npos);
}

BOOST_AUTO_TEST_CASE(RBTree_SaveLoad) {
    RBTree tree1;
    tree1.setName("tree1");
    tree1.create();
    
    tree1.insert(50);
    tree1.insert(30);
    tree1.insert(70);
    tree1.insert(20);
    tree1.insert(40);
    tree1.insert(60);
    tree1.insert(80);
    
    ofstream out("test_tree.dat");
    tree1.save(out);
    out.close();
    
    RBTree tree2;
    ifstream in("test_tree.dat");
    tree2.load(in);
    in.close();
    
    BOOST_CHECK(tree2.search(50));
    BOOST_CHECK(tree2.search(30));
    BOOST_CHECK(tree2.search(70));
    BOOST_CHECK(tree2.search(20));
    BOOST_CHECK(tree2.search(40));
    BOOST_CHECK(tree2.search(60));
    BOOST_CHECK(tree2.search(80));
    
    remove("test_tree.dat");
    
    RBTree tree3;
    tree3.create();
    tree3.insert(100);
    tree3.insert(200);
    
    ofstream out2("test_tree2.dat");
    tree3.save(out2);
    out2.close();
    
    RBTree tree4;
    ifstream in2("test_tree2.dat");
    tree4.load(in2);
    in2.close();
    
    BOOST_CHECK(tree4.search(100));
    BOOST_CHECK(tree4.search(200));
    
    remove("test_tree2.dat");
}

BOOST_AUTO_TEST_CASE(RBTree_ComplexOperations) {
    RBTree tree;
    tree.create();
    
    for (int i = 0; i < 100; i += 2) {//вставка 50 эл
        tree.insert(i);
    }
    
    for (int i = 0; i < 100; i += 2) {
        BOOST_CHECK(tree.search(i));
    }
    
    for (int i = 0; i < 50; i += 2) {
        BOOST_CHECK(tree.remove(i));
    }
   
    for (int i = 0; i < 50; i += 2) {
        BOOST_CHECK(!tree.search(i));
    }
    for (int i = 50; i < 100; i += 2) {
        BOOST_CHECK(tree.search(i));
    }
}

BOOST_AUTO_TEST_CASE(RBTree_DeleteFixupCases) {//баланс при удалении
    RBTree tree;
    tree.create();
    
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    tree.insert(10);
    tree.insert(25);
    tree.insert(35);
    tree.insert(45);
    tree.insert(55);
    tree.insert(65);
    tree.insert(75);
    tree.insert(85);
    
    BOOST_CHECK(tree.remove(10));
    BOOST_CHECK(tree.remove(85));
    BOOST_CHECK(tree.remove(20));
    BOOST_CHECK(tree.remove(30));
    BOOST_CHECK(tree.remove(40));
    
    BOOST_CHECK(!tree.search(10));
    BOOST_CHECK(!tree.search(85));
    BOOST_CHECK(!tree.search(20));
    BOOST_CHECK(!tree.search(30));
    BOOST_CHECK(!tree.search(40));
    
    BOOST_CHECK(tree.search(50));
    BOOST_CHECK(tree.search(25));
    BOOST_CHECK(tree.search(35));
    BOOST_CHECK(tree.search(45));
    BOOST_CHECK(tree.search(55));
    BOOST_CHECK(tree.search(60));
    BOOST_CHECK(tree.search(65));
    BOOST_CHECK(tree.search(70));
    BOOST_CHECK(tree.search(75));
    BOOST_CHECK(tree.search(80));
}

BOOST_AUTO_TEST_CASE(RBTree_InsertFixupCases) {//баланс при вставке
    RBTree tree;
    tree.create();
    
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(3);
   
    BOOST_CHECK(tree.search(3));
    BOOST_CHECK(tree.search(5));
    BOOST_CHECK(tree.search(10));
    BOOST_CHECK(tree.search(15));
   
    RBTree tree2;
    tree2.create();
    tree2.insert(10);
    tree2.insert(5);
    tree2.insert(15);
    tree2.insert(20);
    
    BOOST_CHECK(tree2.search(20));
    
    RBTree tree3;
    tree3.create();
    tree3.insert(10);
    tree3.insert(20);
    tree3.insert(15);
    
    BOOST_CHECK(tree3.search(15));
    
    RBTree tree4;
    tree4.create();
    tree4.insert(20);
    tree4.insert(10);
    tree4.insert(15);
    
    BOOST_CHECK(tree4.search(15));
}

BOOST_AUTO_TEST_CASE(RBTree_MinimumFunction) {
    RBTree tree;
    tree.create();
    
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    
    BOOST_CHECK(tree.remove(20));
    BOOST_CHECK(!tree.search(20));
    BOOST_CHECK(tree.search(30));
}

BOOST_AUTO_TEST_CASE(RBTree_LeftRightRotate) {
    RBTree tree;
    tree.create();
    
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    
    BOOST_CHECK(tree.search(10));
    BOOST_CHECK(tree.search(20));
    BOOST_CHECK(tree.search(30));
   
    RBTree tree2;
    tree2.create();
    tree2.insert(30);
    tree2.insert(20);
    tree2.insert(10);
    
    BOOST_CHECK(tree2.search(10));
    BOOST_CHECK(tree2.search(20));
    BOOST_CHECK(tree2.search(30));

    RBTree tree3;
    tree3.create();
    tree3.insert(10);
    tree3.insert(30);
    tree3.insert(20);    
    BOOST_CHECK(tree3.search(10));
    BOOST_CHECK(tree3.search(20));
    BOOST_CHECK(tree3.search(30));
    
    RBTree tree4;
    tree4.create();
    tree4.insert(30);
    tree4.insert(10);
    tree4.insert(20);
    
    BOOST_CHECK(tree4.search(10));
    BOOST_CHECK(tree4.search(20));
    BOOST_CHECK(tree4.search(30));
}

BOOST_AUTO_TEST_CASE(RBTree_EdgeCases) {
    RBTree tree;
    tree.create();
   
    tree.insert(42);
    BOOST_CHECK_EQUAL(tree.getRoot(), 42);
    BOOST_CHECK(tree.remove(42));
    BOOST_CHECK_THROW(tree.getRoot(), runtime_error);
    
    tree.insert(10);
    tree.insert(20);
    BOOST_CHECK(tree.search(10));
    BOOST_CHECK(tree.search(20));
    
    BOOST_CHECK(tree.remove(20));
    BOOST_CHECK(!tree.search(20));
    BOOST_CHECK(tree.search(10));
    
    tree.insert(5);
    BOOST_CHECK(tree.remove(10));
    BOOST_CHECK_EQUAL(tree.getRoot(), 5);
    
    tree.create();
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    
    BOOST_CHECK(tree.remove(50));
    BOOST_CHECK(!tree.search(50));
    
    int root = tree.getRoot();
    BOOST_CHECK(root == 60 || root == 30);
}

BOOST_AUTO_TEST_SUITE_END()

//хеш таблицы
BOOST_AUTO_TEST_SUITE(HashTableSuite)

BOOST_AUTO_TEST_CASE(ChainHashTable_BasicOperations) {
    ChainHashTable table;
    table.setName("chaintable");
    
    BOOST_CHECK_EQUAL(strcmp(table.getName(), "chaintable"), 0);
    
    table.insert("apple");
    table.insert("banana");
    table.insert("cherry");
    
    BOOST_CHECK(table.contains("apple"));
    BOOST_CHECK(table.contains("banana"));
    BOOST_CHECK(table.contains("cherry"));
    BOOST_CHECK(!table.contains("nonexistent"));
}

BOOST_AUTO_TEST_CASE(ChainHashTable_Remove) {
    ChainHashTable table;
    
    table.insert("one");
    table.insert("two");
    table.insert("three");
    
    BOOST_CHECK(table.remove("two"));
    BOOST_CHECK(!table.contains("two"));
    BOOST_CHECK(table.contains("one"));
    BOOST_CHECK(table.contains("three"));
    
    BOOST_CHECK(!table.remove("nonexistent"));
}

BOOST_AUTO_TEST_CASE(ChainHashTable_Duplicates) {
    ChainHashTable table;
    
    table.insert("test");
    table.insert("test");
    
    BOOST_CHECK(table.contains("test"));
}

BOOST_AUTO_TEST_CASE(ChainHashTable_SaveLoad) {
    ChainHashTable table1;
    table1.setName("table1");
    
    table1.insert("alpha");
    table1.insert("beta");
    table1.insert("gamma");
    
    ofstream out("test_chainhash.dat");
    table1.save(out);
    out.close();
    
    ChainHashTable table2;
    ifstream in("test_chainhash.dat");
    table2.load(in);
    in.close();
    
    BOOST_CHECK(table2.contains("alpha"));
    BOOST_CHECK(table2.contains("beta"));
    BOOST_CHECK(table2.contains("gamma"));
    
    remove("test_chainhash.dat");
}

BOOST_AUTO_TEST_CASE(OpenHashTable_BasicOperations) {
    OpenHashTable table(5);
    table.setName("opentable");
    
    BOOST_CHECK_EQUAL(strcmp(table.getName(), "opentable"), 0);
    
    table.insert("first");
    table.insert("second");
    table.insert("third");
    
    BOOST_CHECK(table.contains("first"));
    BOOST_CHECK(table.contains("second"));
    BOOST_CHECK(table.contains("third"));
    BOOST_CHECK(!table.contains("fourth"));
}

BOOST_AUTO_TEST_CASE(OpenHashTable_Remove) {
    OpenHashTable table(5);
    
    table.insert("item1");
    table.insert("item2");
    table.insert("item3");
    
    BOOST_CHECK(table.remove("item2"));
    BOOST_CHECK(!table.contains("item2"));
    BOOST_CHECK(table.contains("item1"));
    BOOST_CHECK(table.contains("item3"));
    
    BOOST_CHECK(!table.remove("nonexistent"));
}

BOOST_AUTO_TEST_CASE(OpenHashTable_SaveLoad) {
    OpenHashTable table1(5);
    table1.setName("open1");
    
    table1.insert("red");
    table1.insert("green");
    table1.insert("blue");
    
    ofstream out("test_openhash.dat");
    table1.save(out);
    out.close();
    
    OpenHashTable table2;
    ifstream in("test_openhash.dat");
    table2.load(in);
    in.close();
    
    BOOST_CHECK(table2.contains("red"));
    BOOST_CHECK(table2.contains("green"));
    BOOST_CHECK(table2.contains("blue"));
    
    remove("test_openhash.dat");
}

BOOST_AUTO_TEST_CASE(HashTable_Print) {
    ChainHashTable ctable;
    ctable.setName("chainprint");
    ctable.insert("test1");
    ctable.insert("test2");
    
    CoutRedirect cr1;
    ctable.print();
    string output1 = cr1.getOutput();
    
    BOOST_CHECK(output1.find("Хэш-таблица (метод цепочек)") != string::npos);
    
    OpenHashTable otable(3);
    otable.setName("openprint");
    otable.insert("data1");
    
    CoutRedirect cr2;
    otable.print();
    string output2 = cr2.getOutput();
    
    BOOST_CHECK(output2.find("Хэш-таблица (открытая адресация)") != string::npos);
}

BOOST_AUTO_TEST_CASE(HashTable_ConstructorSizes) {
    ChainHashTable table1(1);
    ChainHashTable table2(100);
    
    table1.insert("test");
    BOOST_CHECK(table1.contains("test"));
    
    table2.insert("test");
    BOOST_CHECK(table2.contains("test"));
    
    OpenHashTable table3;
    table3.insert("default");
    BOOST_CHECK(table3.contains("default"));
}

BOOST_AUTO_TEST_CASE(HashTable_HashFunctions) {
    const char* testStr = "test_string";
    
    unsigned int h1 = hash1(testStr);
    unsigned int h2 = hash2(testStr);
    unsigned int h3 = hash3(testStr);
    
    BOOST_CHECK(h1 != 0);
    BOOST_CHECK(h2 != 0);
    BOOST_CHECK(h3 != 0);
   
 
    BOOST_CHECK_EQUAL(hash1("test"), hash1("test"));
    BOOST_CHECK_EQUAL(hash2("test"), hash2("test"));
    BOOST_CHECK_EQUAL(hash3("test"), hash3("test"));
    
    BOOST_CHECK(hash1("test1") != hash1("test2"));
}

BOOST_AUTO_TEST_CASE(HashTable_TableFull) {//переполнение таблицы
    OpenHashTable table(2);
    
    table.insert("first");
    table.insert("second");
   
    CoutRedirect cr;
    table.insert("third");
    string output = cr.getOutput();
    
    BOOST_CHECK(table.contains("first"));
    BOOST_CHECK(table.contains("second"));
}

BOOST_AUTO_TEST_SUITE_END()

//интеграционные
BOOST_AUTO_TEST_SUITE(IntegrationSuite)

BOOST_AUTO_TEST_CASE(MultipleStructuresSaveLoad) {//сериализация нескольких структур в 1 файл
    ofstream out("test_integration.dat");
    
    DynamicArray arr(3);
    arr.setName("testarr");
    arr.addToEnd("a1");
    arr.addToEnd("a2");
    arr.save(out);
    
    ForwardList flist;
    flist.setName("testflist");
    flist.create("f1");
    flist.addToEnd("f2");
    flist.save(out);
    
    out.close();
    
    ifstream in("test_integration.dat");
    
    DynamicArray arr2(1);
    arr2.load(in);
    BOOST_CHECK_EQUAL(arr2.getLength(), 2);
    
    ForwardList flist2;
    flist2.load(in);
    BOOST_CHECK(flist2.findNodeByValue("f1") != nullptr);
    
    in.close();
    remove("test_integration.dat");
}

BOOST_AUTO_TEST_CASE(StressTestStructures) {//нагрузочное тестировани
    DoubleList dlist;
    dlist.create("start");
    
    for (int i = 0; i < 100; i++) {
        dlist.addToEnd("item" + to_string(i));
    }
    
    BOOST_CHECK(dlist.findNodeByValue("item50") != nullptr);
    
    for (int i = 0; i < 50; i++) {
        dlist.deleteByValue("item" + to_string(i));
    }
    
    BOOST_CHECK(dlist.findNodeByValue("item0") == nullptr);
    BOOST_CHECK(dlist.findNodeByValue("item99") != nullptr);
}

BOOST_AUTO_TEST_CASE(CrossStructureOperations) {//переност стека в очередь
    Stack stack;
    stack.create();
    stack.push("data1");
    stack.push("data2");
    stack.push("data3");
    
    Queue queue;
    queue.create();
   
    string data = stack.pop();
    queue.enqueue(data);
    data = stack.pop();
    queue.enqueue(data);
    data = stack.pop();
    queue.enqueue(data);
    
    BOOST_CHECK_EQUAL(queue.dequeue(), "data3");
    BOOST_CHECK_EQUAL(queue.dequeue(), "data2");
    BOOST_CHECK_EQUAL(queue.dequeue(), "data1");
}

BOOST_AUTO_TEST_CASE(DataPersistence) {//сохранение данных
    DoubleList dlist;
    dlist.setName("persist");
    dlist.create("base");
    dlist.addToEnd("extra1");
    dlist.addToEnd("extra2");
    
    Stack stack;
    stack.setName("mystack");
    stack.create();
    stack.push("stack1");
    stack.push("stack2");
    
    RBTree tree;
    tree.setName("mytree");
    tree.create();
    tree.insert(100);
    tree.insert(50);
    tree.insert(150);
    
    ofstream out("test_persist.dat");
    dlist.save(out);
    stack.save(out);
    tree.save(out);
    out.close();
    
    DoubleList dlist2;
    Stack stack2;
    RBTree tree2;
    
    ifstream in("test_persist.dat");
    dlist2.load(in);
    stack2.load(in);
    tree2.load(in);
    in.close();
   
    BOOST_CHECK(dlist2.findNodeByValue("base") != nullptr);
    BOOST_CHECK_EQUAL(stack2.pop(), "stack2");
    BOOST_CHECK(tree2.search(100));
    
    remove("test_persist.dat");
}

BOOST_AUTO_TEST_SUITE_END()
