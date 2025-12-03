#include "serializer.h"
#include "database.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <sstream>

using namespace std;

void Serializer::writeStringBinary(const string& str, ostream& os) {
    size_t length = str.length();
    os.write(reinterpret_cast<const char*>(&length), sizeof(length));
    os.write(str.c_str(), length);
}

string Serializer::readStringBinary(istream& is) {//чтение строки из бинарного потока
    size_t length;
    is.read(reinterpret_cast<char*>(&length), sizeof(length));
    if (length > 0 && length < 1000000) {
        string str(length, ' ');
        is.read(&str[0], length);
        return str;
    }
    return "";
}

void Serializer::writeIntBinary(int value, ostream& os) {
    os.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

int Serializer::readIntBinary(istream& is) {
    int value;
    is.read(reinterpret_cast<char*>(&value), sizeof(value));
    return value;
}

string Serializer::escapeString(const string& str) {
    string result;
    for (char c : str) {
	        if (c == '\\') result += "\\\\";
        else if (c == '"') result += "\\\"";
        else if (c == '\n') result += "\\n";
        else if (c == '\t') result += "\\t";
        else if (c == '\r') result += "\\r";
        else result += c;
    }
    return result;
}

string Serializer::unescapeString(const string& str) {
    string result;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] == '\\' && i + 1 < str.length()) {
            switch (str[i + 1]) {
                case '\\': result += '\\'; break;
                case '"': result += '"'; break;
                case 'n': result += '\n'; break;
                case 't': result += '\t'; break;
                case 'r': result += '\r'; break;
                default: result += str[i + 1]; break;
            }
            i++;
        } else {
            result += str[i];
        }
    }
    return result;
}


bool Serializer::serializeArray(const DynamicArray* arr, ostream& os, SerializationFormat format) {
    if (!arr) return false;
    
    if (format == SerializationFormat::TEXT) {
        //текст
        os << "ARRAY " << arr->getName() << " " << arr->getLength();
        for (int i = 0; i < arr->getLength(); i++) {
            os << " " << escapeString(arr->getElement(i));
        }
        os << "\n";
    } else {
        //бин
        writeStringBinary("ARRAY", os);
        writeStringBinary(arr->getName(), os);
        writeIntBinary(arr->getLength(), os);
        for (int i = 0; i < arr->getLength(); i++) {
            writeStringBinary(arr->getElement(i), os);
        }
    }
    return true;
}
//чтение из потока
bool Serializer::deserializeArray(DynamicArray* arr, istream& is, SerializationFormat format) {
    if (!arr) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(is, line);
        istringstream iss(line);
        string type, name;
        int size;
        iss >> type >> name >> size;
        
        if (type != "ARRAY") return false;
        
        arr->setName(name.c_str());
        
        for (int i = arr->getLength() - 1; i >= 0; i--) {
            arr->removeAtIndex(i);
        }//очищаем сущ и заполням новые данные
        
        for (int i = 0; i < size; i++) {
            string value;
            iss >> value;
            arr->addToEnd(unescapeString(value));
        }
    } else {
        //бин
        string type = readStringBinary(is);
        if (type != "ARRAY") return false;
        
        string name = readStringBinary(is);
        arr->setName(name.c_str());
        
        int size = readIntBinary(is);
        
        for (int i = arr->getLength() - 1; i >= 0; i--) {
            arr->removeAtIndex(i);
        }
        
        for (int i = 0; i < size; i++) {
            string value = readStringBinary(is);
            arr->addToEnd(value);
        }
    }
    return true;
}

bool Serializer::serializeForwardList(const ForwardList* list, ostream& os, SerializationFormat format) {
    if (!list) return false;
    
    ofstream tempFile("temp_serialize.txt");
    if (tempFile.is_open()) {
        list->save(tempFile);
        tempFile.close();
    }
    
    ifstream tempRead("temp_serialize.txt");
    if (!tempRead.is_open()) return false;
    
    int count;
    tempRead >> count;
    
    if (format == SerializationFormat::TEXT) {
        os << "FORWARD_LIST " << list->getName() << " " << count;
        for (int i = 0; i < count; i++) {
            string value;
            tempRead >> value;
            os << " " << escapeString(value);
        }
        os << "\n";
    } else {
        writeStringBinary("FORWARD_LIST", os);
        writeStringBinary(list->getName(), os);
        writeIntBinary(count, os);
        
        tempRead.seekg(0);
        tempRead >> count;
        for (int i = 0; i < count; i++) {
            string value;
            tempRead >> value;
            writeStringBinary(value, os);
        }
    }
    
    tempRead.close();
    remove("temp_serialize.txt");
    return true;
}

bool Serializer::deserializeForwardList(ForwardList* list, istream& is, SerializationFormat format) {
    if (!list) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(is, line);
        istringstream iss(line);
        string type, name;
        int count;
        iss >> type >> name >> count;
        
        if (type != "FORWARD_LIST") return false;
        
        list->setName(name.c_str());
      
        while (true) {//очистка
            try {
                list->getFirst();
                list->deleteHead();
            } catch (...) {
                break;
            }
        }
        
        if (count > 0) {
            string firstValue;
            iss >> firstValue;
            list->create(unescapeString(firstValue));
            
            for (int i = 1; i < count; i++) {
                string value;
                iss >> value;
                list->addToEnd(unescapeString(value));
            }
        }
    } else {
        string type = readStringBinary(is);
        if (type != "FORWARD_LIST") return false;
        
        string name = readStringBinary(is);
        list->setName(name.c_str());
        
        int count = readIntBinary(is);
        
        while (true) {
            try {
                list->getFirst();
                list->deleteHead();
            } catch (...) {
                break;
            }
        }
        
        if (count > 0) {
            string firstValue = readStringBinary(is);
            list->create(firstValue);
            
            for (int i = 1; i < count; i++) {
                string value = readStringBinary(is);
                list->addToEnd(value);
            }
        }
    }
    return true;
}

//двусвяз список
bool Serializer::serializeDoubleList(const DoubleList* list, ostream& os, SerializationFormat format) {
    if (!list) return false;

    ofstream tempFile("temp_serialize.txt");
    if (tempFile.is_open()) {
        list->save(tempFile);
        tempFile.close();
    }
    
    ifstream tempRead("temp_serialize.txt");
    if (!tempRead.is_open()) return false;
    
    int count;
    tempRead >> count;
    
    if (format == SerializationFormat::TEXT) {
        os << "DOUBLE_LIST " << list->getName() << " " << count;
        for (int i = 0; i < count; i++) {
            string value;
            tempRead >> value;
            os << " " << escapeString(value);
        }
        os << "\n";
    } else {
        writeStringBinary("DOUBLE_LIST", os);
        writeStringBinary(list->getName(), os);
        writeIntBinary(count, os);
        
        tempRead.seekg(0);
        tempRead >> count;
        for (int i = 0; i < count; i++) {
            string value;
            tempRead >> value;
            writeStringBinary(value, os);
        }
    }
    
    tempRead.close();
    remove("temp_serialize.txt");
    return true;
}

bool Serializer::deserializeDoubleList(DoubleList* list, istream& is, SerializationFormat format) {
    if (!list) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(is, line);
        istringstream iss(line);
        string type, name;
        int count;
        iss >> type >> name >> count;
        
        if (type != "DOUBLE_LIST") return false;
        
        list->setName(name.c_str());
        
        while (true) {
            try {
                list->getFirst();
                list->deleteHead();
            } catch (...) {
                break;
            }
        }
        
        if (count > 0) {
            string firstValue;
            iss >> firstValue;
            list->create(unescapeString(firstValue));
            
            for (int i = 1; i < count; i++) {
                string value;
                iss >> value;
                list->addToEnd(unescapeString(value));
            }
        }
    } else {
        string type = readStringBinary(is);
        if (type != "DOUBLE_LIST") return false;
        
        string name = readStringBinary(is);
        list->setName(name.c_str());
        
        int count = readIntBinary(is);
        
        while (true) {
            try {
                list->getFirst();
                list->deleteHead();
            } catch (...) {
                break;
            }
        }
        
        if (count > 0) {
            string firstValue = readStringBinary(is);
            list->create(firstValue);
            
            for (int i = 1; i < count; i++) {
                string value = readStringBinary(is);
                list->addToEnd(value);
            }
        }
    }
    return true;
}

//стек
bool Serializer::serializeStack(const Stack* stack, ostream& os, SerializationFormat format) {
    if (!stack) return false;
    ofstream tempFile("temp_serialize.txt");
    if (tempFile.is_open()) {
        stack->save(tempFile);
        tempFile.close();
    }
    
    ifstream tempRead("temp_serialize.txt");
    if (!tempRead.is_open()) return false;
    
    int count;
    tempRead >> count;
    
    vector<string> elements;
    for (int i = 0; i < count; i++) {
        string value;
        tempRead >> value;
        elements.push_back(value);
    }
    
    if (format == SerializationFormat::TEXT) {
        os << "STACK " << stack->getName() << " " << count;
        for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
            os << " " << escapeString(*it);
        }
        os << "\n";
    } else {
        writeStringBinary("STACK", os);
        writeStringBinary(stack->getName(), os);
        writeIntBinary(count, os);
        
        for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
            writeStringBinary(*it, os);
        }
    }
    
    tempRead.close();
    remove("temp_serialize.txt");
    return true;
}

bool Serializer::deserializeStack(Stack* stack, istream& is, SerializationFormat format) {
    if (!stack) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(is, line);
        istringstream iss(line);
        string type, name;
        int count;
        iss >> type >> name >> count;
        
        if (type != "STACK") return false;
        
        stack->setName(name.c_str());
        
        while (true) {
            try {
                stack->pop();
            } catch (...) {
                break;
            }
        }
        
        vector<string> elements;
        for (int i = 0; i < count; i++) {
            string value;
            iss >> value;
            elements.push_back(unescapeString(value));
        }
        
        for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
            stack->push(*it);
        }
    } else {
        string type = readStringBinary(is);
        if (type != "STACK") return false;
        
        string name = readStringBinary(is);
        stack->setName(name.c_str());
        
        int count = readIntBinary(is);
        
        while (true) {
            try {
                stack->pop();
            } catch (...) {
                break;
            }
        }
        
        vector<string> elements;
        for (int i = 0; i < count; i++) {
            elements.push_back(readStringBinary(is));
        }
        
        for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
            stack->push(*it);
        }
    }
    return true;
}

//очередб
bool Serializer::serializeQueue(const Queue* queue, ostream& os, SerializationFormat format) {
    if (!queue) return false;
    
    ofstream tempFile("temp_serialize.txt");
    if (tempFile.is_open()) {
        queue->save(tempFile);
        tempFile.close();
    }
    
    ifstream tempRead("temp_serialize.txt");
    if (!tempRead.is_open()) return false;
    
    int count;
    tempRead >> count;
    
    if (format == SerializationFormat::TEXT) {
        os << "QUEUE " << queue->getName() << " " << count;
        for (int i = 0; i < count; i++) {
            string value;
            tempRead >> value;
            os << " " << escapeString(value);
        }
        os << "\n";
    } else {
        writeStringBinary("QUEUE", os);
        writeStringBinary(queue->getName(), os);
        writeIntBinary(count, os);
        
        tempRead.seekg(0);
        tempRead >> count;
        for (int i = 0; i < count; i++) {
            string value;
            tempRead >> value;
            writeStringBinary(value, os);
        }
    }
    
    tempRead.close();
    remove("temp_serialize.txt");
    return true;
}

bool Serializer::deserializeQueue(Queue* queue, istream& is, SerializationFormat format) {
    if (!queue) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(is, line);
        istringstream iss(line);
        string type, name;
        int count;
        iss >> type >> name >> count;
        
        if (type != "QUEUE") return false;
        
        queue->setName(name.c_str());
        
        while (true) {
            try {
                queue->dequeue();
            } catch (...) {
                break;
            }
        }
        
        for (int i = 0; i < count; i++) {
            string value;
            iss >> value;
            queue->enqueue(const_cast<string&>(value));
        }
    } else {
        string type = readStringBinary(is);
        if (type != "QUEUE") return false;
        
        string name = readStringBinary(is);
        queue->setName(name.c_str());
        
        int count = readIntBinary(is);
        
        while (true) {
            try {
                queue->dequeue();
            } catch (...) {
                break;
            }
        }
        
        for (int i = 0; i < count; i++) {
            string value = readStringBinary(is);
            queue->enqueue(const_cast<string&>(value));
        }
    }
    return true;
}

//кчд
bool Serializer::serializeTree(const RBTree* tree, ostream& os, SerializationFormat format) {
    if (!tree) return false;
    
    ofstream tempFile("temp_serialize.txt");
    if (tempFile.is_open()) {
        tree->save(tempFile);
        tempFile.close();
    }
    
    ifstream tempRead("temp_serialize.txt");
    if (!tempRead.is_open()) return false;
    
    int count;
    tempRead >> count;
    
    if (format == SerializationFormat::TEXT) {
        os << "TREE " << tree->getName() << " " << count;
        for (int i = 0; i < count; i++) {
            int value;
            tempRead >> value;
            os << " " << value;
        }
        os << "\n";
    } else {
        writeStringBinary("TREE", os);
        writeStringBinary(tree->getName(), os);
        writeIntBinary(count, os);
        
        tempRead.seekg(0);
        tempRead >> count;
        for (int i = 0; i < count; i++) {
            int value;
            tempRead >> value;
            writeIntBinary(value, os);
        }
    }
    
    tempRead.close();
    remove("temp_serialize.txt");
    return true;
}

bool Serializer::deserializeTree(RBTree* tree, istream& is, SerializationFormat format) {
    if (!tree) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(is, line);
        istringstream iss(line);
        string type, name;
        int count;
        iss >> type >> name >> count;
        
        if (type != "TREE") return false;
        
        tree->setName(name.c_str());
        
        tree->destroy();
        tree->create();
        
        for (int i = 0; i < count; i++) {
            int value;
            iss >> value;
            tree->insert(value);
        }
    } else {
        string type = readStringBinary(is);
        if (type != "TREE") return false;
        
        string name = readStringBinary(is);
        tree->setName(name.c_str());
        
        int count = readIntBinary(is);
        
        tree->destroy();
        tree->create();
        
        for (int i = 0; i < count; i++) {
            int value = readIntBinary(is);
            tree->insert(value);
        }
    }
    return true;
}

//хеш таблица
bool Serializer::serializeChainHashTable(const ChainHashTable* table, ostream& os, SerializationFormat format) {
    if (!table) return false;
    
    ofstream tempFile("temp_serialize.txt");
    if (tempFile.is_open()) {
        table->save(tempFile);
        tempFile.close();
    }
    
    ifstream tempRead("temp_serialize.txt");
    if (!tempRead.is_open()) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(tempRead, line);
        os << "CHAIN_HASH " << table->getName() << " " << line << "\n";
    } else {
        int tableSize, elementCount;
        tempRead >> tableSize >> elementCount;
        
        writeStringBinary("CHAIN_HASH", os);
        writeStringBinary(table->getName(), os);
        writeIntBinary(tableSize, os);
        writeIntBinary(elementCount, os);
        
        for (int i = 0; i < tableSize; i++) {
            int chainLength;
            tempRead >> chainLength;
            writeIntBinary(chainLength, os);
            
            for (int j = 0; j < chainLength; j++) {
                string key;
                tempRead >> key;
                writeStringBinary(key, os);
            }
        }
    }
    
    tempRead.close();
    remove("temp_serialize.txt");
    return true;
}

bool Serializer::deserializeChainHashTable(ChainHashTable* table, istream& is, SerializationFormat format) {
    if (!table) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(is, line);
        istringstream iss(line);
        string type, name;
        iss >> type >> name;
        
        if (type != "CHAIN_HASH") return false;
        
        table->setName(name.c_str());
        
        string restOfLine;
        getline(iss, restOfLine);
        
        ofstream tempFile("temp_deserialize.txt");
        if (tempFile.is_open()) {
            tempFile << restOfLine;
            tempFile.close();
        }
        
        ifstream tempRead("temp_deserialize.txt");
        if (tempRead.is_open()) {
            table->load(tempRead);
            tempRead.close();
            remove("temp_deserialize.txt");
        }
    } else {
        string type = readStringBinary(is);
        if (type != "CHAIN_HASH") return false;
        
        string name = readStringBinary(is);
        table->setName(name.c_str());
        
        int tableSize = readIntBinary(is);
        int elementCount = readIntBinary(is);
        
        ChainHashTable tempTable(tableSize);
        
        for (int i = 0; i < tableSize; i++) {
            int chainLength = readIntBinary(is);
            for (int j = 0; j < chainLength; j++) {
                string key = readStringBinary(is);
                tempTable.insert(key.c_str());
            }
        }
        
        ofstream tempFile("temp_deserialize.bin");
        if (tempFile.is_open()) {
            tempTable.save(tempFile);
            tempFile.close();
        }
        
        ifstream tempRead("temp_deserialize.bin", ios::binary);
        if (tempRead.is_open()) {
            table->load(tempRead);
            tempRead.close();
            remove("temp_deserialize.bin");
        }
    }
    return true;
}

//открытая адресацмя
bool Serializer::serializeOpenHashTable(const OpenHashTable* table, ostream& os, SerializationFormat format) {
    if (!table) return false;
    ofstream tempFile("temp_serialize.txt");
    if (tempFile.is_open()) {
        table->save(tempFile);
        tempFile.close();
    }
    
    ifstream tempRead("temp_serialize.txt");
    if (!tempRead.is_open()) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(tempRead, line);
        os << "OPEN_HASH " << table->getName() << " " << line << "\n";
    } else {
        int tableSize, elementCount;
        tempRead >> tableSize >> elementCount;
        
        writeStringBinary("OPEN_HASH", os);
        writeStringBinary(table->getName(), os);
        writeIntBinary(tableSize, os);
        writeIntBinary(elementCount, os);
        
        for (int i = 0; i < tableSize; i++) {
            int hasValue;
            tempRead >> hasValue;
            writeIntBinary(hasValue, os);
            
            if (hasValue == 1) {
                string key;
                tempRead >> key;
                writeStringBinary(key, os);
            }
        }
    }
    
    tempRead.close();
    remove("temp_serialize.txt");
    return true;
}

bool Serializer::deserializeOpenHashTable(OpenHashTable* table, istream& is, SerializationFormat format) {
    if (!table) return false;
    
    if (format == SerializationFormat::TEXT) {
        string line;
        getline(is, line);
        istringstream iss(line);
        string type, name;
        iss >> type >> name;
        
        if (type != "OPEN_HASH") return false;
        
        table->setName(name.c_str());
        
        string restOfLine;
        getline(iss, restOfLine);
        
        ofstream tempFile("temp_deserialize.txt");
        if (tempFile.is_open()) {
            tempFile << restOfLine;
            tempFile.close();
        }
        
        ifstream tempRead("temp_deserialize.txt");
        if (tempRead.is_open()) {
            table->load(tempRead);
            tempRead.close();
            remove("temp_deserialize.txt");
        }
    } else {
        string type = readStringBinary(is);
        if (type != "OPEN_HASH") return false;
        
        string name = readStringBinary(is);
        table->setName(name.c_str());
        
        int tableSize = readIntBinary(is);
        int elementCount = readIntBinary(is);
        
        OpenHashTable tempTable(tableSize);
        
        for (int i = 0; i < tableSize; i++) {
            int hasValue = readIntBinary(is);
            if (hasValue == 1) {
                string key = readStringBinary(is);
                tempTable.insert(key.c_str());
            }
        }
        
        ofstream tempFile("temp_deserialize.bin");//сохраняем временную в файл и загружаем в целевую
        if (tempFile.is_open()) {
            tempTable.save(tempFile);
            tempFile.close();
        }
        
        ifstream tempRead("temp_deserialize.bin", ios::binary);
        if (tempRead.is_open()) {
            table->load(tempRead);
            tempRead.close();
            remove("temp_deserialize.bin");
        }
    }
    return true;
}







//вся бд
bool Serializer::serializeDatabase(const Database* db, const string& filename, SerializationFormat format) {
    ofstream file;
    
    if (format == SerializationFormat::BINARY) {
        file.open(filename, ios::binary);
    } else {
        file.open(filename);
    }
    
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла для записи: " << filename << endl;
        return false;
    }
    
    if (format == SerializationFormat::TEXT) {
        file << "DATABASE_START\n";
        file << "ARRAYS " << db->arrayCount << "\n";
        file << "FORWARD_LISTS " << db->forwardListCount << "\n";
        file << "DOUBLE_LISTS " << db->doubleListCount << "\n";
        file << "STACKS " << db->stackCount << "\n";
        file << "QUEUES " << db->queueCount << "\n";
        file << "TREES " << db->treeCount << "\n";
        file << "CHAIN_TABLES " << db->chainTableCount << "\n";
        file << "OPEN_TABLES " << db->openTableCount << "\n";
        file << "DATA_START\n";
    } else {
        writeStringBinary("DATABASE_BINARY", file);
        writeIntBinary(db->arrayCount, file);
        writeIntBinary(db->forwardListCount, file);
        writeIntBinary(db->doubleListCount, file);
        writeIntBinary(db->stackCount, file);
        writeIntBinary(db->queueCount, file);
        writeIntBinary(db->treeCount, file);
        writeIntBinary(db->chainTableCount, file);
        writeIntBinary(db->openTableCount, file);
    }
    
    for (int i = 0; i < db->arrayCount; i++) {
        serializeArray(&db->arrays[i], file, format);
    }
    
    for (int i = 0; i < db->forwardListCount; i++) {
        serializeForwardList(&db->forwardLists[i], file, format);
    }
    
    for (int i = 0; i < db->doubleListCount; i++) {
        serializeDoubleList(&db->doubleLists[i], file, format);
    }
    
    for (int i = 0; i < db->stackCount; i++) {
        serializeStack(&db->stacks[i], file, format);
    }
    
    for (int i = 0; i < db->queueCount; i++) {
        serializeQueue(&db->queues[i], file, format);
    }
    
    for (int i = 0; i < db->treeCount; i++) {
        serializeTree(&db->trees[i], file, format);
    }
    
    for (int i = 0; i < db->chainTableCount; i++) {
        serializeChainHashTable(&db->chainTables[i], file, format);
    }
    
    for (int i = 0; i < db->openTableCount; i++) {
        serializeOpenHashTable(&db->openTables[i], file, format);
    }
    
    if (format == SerializationFormat::TEXT) {
        file << "DATABASE_END\n";
    }
    
    file.close();
    return true;
}

bool Serializer::deserializeDatabase(Database* db, const string& filename, SerializationFormat format) {
    ifstream file;
    
    if (format == SerializationFormat::BINARY) {
        file.open(filename, ios::binary);
    } else {
        file.open(filename);
    }
    
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла для чтения: " << filename << endl;
        return false;
    }

    db->destroy();
    db->init();
    
    if (format == SerializationFormat::TEXT) {
        string line;
        
        getline(file, line);
        if (line != "DATABASE_START") {
            cerr << "Неверный формат файла" << endl;
            return false;
        }
        
        int arraysCount = 0, forwardListsCount = 0, doubleListsCount = 0;
        int stacksCount = 0, queuesCount = 0, treesCount = 0;
        int chainTablesCount = 0, openTablesCount = 0;
        
        while (getline(file, line) && line != "DATA_START") {
            istringstream iss(line);
            string type;
            int count;
            iss >> type >> count;
            
            if (type == "ARRAYS") arraysCount = count;
            else if (type == "FORWARD_LISTS") forwardListsCount = count;
            else if (type == "DOUBLE_LISTS") doubleListsCount = count;
            else if (type == "STACKS") stacksCount = count;
            else if (type == "QUEUES") queuesCount = count;
            else if (type == "TREES") treesCount = count;
            else if (type == "CHAIN_TABLES") chainTablesCount = count;
            else if (type == "OPEN_TABLES") openTablesCount = count;
        }
        
        for (int i = 0; i < arraysCount; i++) {//десереализация
            if (db->arrayCount < MAX_STRUCTURES) {
                deserializeArray(&db->arrays[db->arrayCount], file, format);
                db->arrayCount++;
            }
        }
        for (int i = 0; i < forwardListsCount; i++) {
            if (db->forwardListCount < MAX_STRUCTURES) {
                deserializeForwardList(&db->forwardLists[db->forwardListCount], file, format);
                db->forwardListCount++;
            }
        }
        for (int i = 0; i < doubleListsCount; i++) {
            if (db->doubleListCount < MAX_STRUCTURES) {
                deserializeDoubleList(&db->doubleLists[db->doubleListCount], file, format);
                db->doubleListCount++;
            }
        }
        for (int i = 0; i < stacksCount; i++) {
            if (db->stackCount < MAX_STRUCTURES) {
                deserializeStack(&db->stacks[db->stackCount], file, format);
                db->stackCount++;
            }
        }
        for (int i = 0; i < queuesCount; i++) {
            if (db->queueCount < MAX_STRUCTURES) {
                deserializeQueue(&db->queues[db->queueCount], file, format);
                db->queueCount++;
            }
        }
        for (int i = 0; i < treesCount; i++) {
            if (db->treeCount < MAX_STRUCTURES) {
                deserializeTree(&db->trees[db->treeCount], file, format);
                db->treeCount++;
            }
        }
        for (int i = 0; i < chainTablesCount; i++) {
            if (db->chainTableCount < MAX_STRUCTURES) {
                deserializeChainHashTable(&db->chainTables[db->chainTableCount], file, format);
                db->chainTableCount++;
            }
        }
        for (int i = 0; i < openTablesCount; i++) {
            if (db->openTableCount < MAX_STRUCTURES) {
                deserializeOpenHashTable(&db->openTables[db->openTableCount], file, format);
                db->openTableCount++;
            }
        }
        
    } else {
        //бин
        string header = readStringBinary(file);
        if (header != "DATABASE_BINARY") {
            cerr << "Неверный бинарный формат файла" << endl;
            return false;
        }
        
        db->arrayCount = readIntBinary(file);
        db->forwardListCount = readIntBinary(file);
        db->doubleListCount = readIntBinary(file);
        db->stackCount = readIntBinary(file);
        db->queueCount = readIntBinary(file);
        db->treeCount = readIntBinary(file);
        db->chainTableCount = readIntBinary(file);
        db->openTableCount = readIntBinary(file);
        
        //десериализ
        for (int i = 0; i < db->arrayCount; i++) {
            deserializeArray(&db->arrays[i], file, format);
        }
        
        for (int i = 0; i < db->forwardListCount; i++) {
            deserializeForwardList(&db->forwardLists[i], file, format);
        }
        
        for (int i = 0; i < db->doubleListCount; i++) {
            deserializeDoubleList(&db->doubleLists[i], file, format);
        }
        
        for (int i = 0; i < db->stackCount; i++) {
            deserializeStack(&db->stacks[i], file, format);
        }
        
        for (int i = 0; i < db->queueCount; i++) {
            deserializeQueue(&db->queues[i], file, format);
        }
        
        for (int i = 0; i < db->treeCount; i++) {
            deserializeTree(&db->trees[i], file, format);
        }
        
        for (int i = 0; i < db->chainTableCount; i++) {
            deserializeChainHashTable(&db->chainTables[i], file, format);
        }
        
        for (int i = 0; i < db->openTableCount; i++) {
            deserializeOpenHashTable(&db->openTables[i], file, format);
        }
    }
    
    file.close();
    return true;
}
