#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <fstream>
#include <string>
#include <sstream>
#include <vector>

enum class SerializationFormat {
    TEXT,
    BINARY
};

class Serializer {
public:
    static void writeStringBinary(const std::string& str, std::ostream& os);
    static std::string readStringBinary(std::istream& is);
    
    static void writeIntBinary(int value, std::ostream& os);
    static int readIntBinary(std::istream& is);
    
    static std::string escapeString(const std::string& str);
    static std::string unescapeString(const std::string& str);

    static bool serializeArray(const class DynamicArray* arr, std::ostream& os, SerializationFormat format);
    static bool deserializeArray(class DynamicArray* arr, std::istream& is, SerializationFormat format);
    static bool serializeForwardList(const class ForwardList* list, std::ostream& os, SerializationFormat format);
    static bool deserializeForwardList(class ForwardList* list, std::istream& is, SerializationFormat format);
    static bool serializeDoubleList(const class DoubleList* list, std::ostream& os, SerializationFormat format);
    static bool deserializeDoubleList(class DoubleList* list, std::istream& is, SerializationFormat format);
    static bool serializeStack(const class Stack* stack, std::ostream& os, SerializationFormat format);
    static bool deserializeStack(class Stack* stack, std::istream& is, SerializationFormat format);
    static bool serializeQueue(const class Queue* queue, std::ostream& os, SerializationFormat format);
    static bool deserializeQueue(class Queue* queue, std::istream& is, SerializationFormat format);
    static bool serializeTree(const class RBTree* tree, std::ostream& os, SerializationFormat format);
    static bool deserializeTree(class RBTree* tree, std::istream& is, SerializationFormat format);
    static bool serializeChainHashTable(const class ChainHashTable* table, std::ostream& os, SerializationFormat format);
    static bool deserializeChainHashTable(class ChainHashTable* table, std::istream& is, SerializationFormat format);
    static bool serializeOpenHashTable(const class OpenHashTable* table, std::ostream& os, SerializationFormat format);
    static bool deserializeOpenHashTable(class OpenHashTable* table, std::istream& is, SerializationFormat format);

    static bool serializeDatabase(const class Database* db, const std::string& filename, SerializationFormat format);
    static bool deserializeDatabase(class Database* db, const std::string& filename, SerializationFormat format);
};

#endif
