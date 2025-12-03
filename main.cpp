#include <iostream>
#include <stdexcept>
#include <locale>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <functional>
using namespace std;
#include "serializer.h"
#include "database.h"

void printHelp() {
    cout << "Использование:" << endl;
    cout << endl;
    cout << "Доступные команды:" << endl;
    cout << "Массив: MPUSHTOEND, MPUSHTOINDEX, MGET, MDEL, MSET, MLENGTH" << endl;
    cout << "Односвязный список: FPUSHHEAD, FPUSHTAIL, FPUSHAFTER, FPUSHBEFORE, FDELVALUE, FDELAFTER, FDELBEFORE, FDELHEAD, FDELTAIL, FFIND, FGET" << endl;
    cout << "Двусвязный список: LPUSHHEAD, LPUSHTAIL, LPUSHAFTER, LPUSHBEFORE, LDELVALUE, LDELAFTER, LDELBEFORE, LDELHEAD, LDELTAIL, LFIND, LGET" << endl;
    cout << "Стек: SPUSH, SPOP, SGET" << endl;
    cout << "Очередь: QPUSH, QPOP, QGET" << endl;
    cout << "Красно-черное дерево: TINSERT, TDELETE, TSEARCH" << endl;
    cout << "Хэш-таблица (цепочки): CHINSERT, CHCONTAINS, CHREMOVE, CHPRINT" << endl;
    cout << "Хэш-таблица (открытая адресация): OHINSERT, OHCONTAINS, OHREMOVE, OHPRINT" << endl;
    cout << "Общие: PRINT" << endl;
    cout << "Сериализация/десериализация" << endl;
    cout << "SAVE_TEXT <файл> - сохранить в текстовый файл" << endl;
    cout << "LOAD_TEXT <файл> - загрузить из текстового файла" << endl;
    cout << "SAVE_BINARY <файл> - сохранить в бинарный файл" << endl;
    cout << "LOAD_BINARY <файл> - загрузить из бинарного файла" << endl;
    cout << endl;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");

    Database db;
    db.init();
    string currentFilename = "database.data";
    SerializationFormat currentFormat = SerializationFormat::TEXT;

    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            string arg = argv[i];
            if (arg == "--file" && i + 1 < argc) {
                currentFilename = argv[++i];
                
                // Определяем формат по расширению
                if (currentFilename.find(".bin") != string::npos) {
                    currentFormat = SerializationFormat::BINARY;
                    Serializer::deserializeDatabase(&db, currentFilename, currentFormat);
                } else {
                    currentFormat = SerializationFormat::TEXT;
                    db.loadFromFile(currentFilename);
                }
            }
            else if (arg == "--format" && i + 1 < argc) {
                string format = argv[++i];
                if (format == "binary" || format == "bin") {
                    currentFormat = SerializationFormat::BINARY;
                } else {
                    currentFormat = SerializationFormat::TEXT;
                }
            }
            else if (arg == "--query" && i + 1 < argc) {
                string query = argv[++i];
                if (query.length() >= 2 && query[0] == '\'' && query[query.length()-1] == '\'') {
                    query = query.substr(1, query.length()-2);
                }
                db.processCommand(query);
                
                // Сохраняем в нужном формате
                if (currentFormat == SerializationFormat::BINARY) {
                    Serializer::serializeDatabase(&db, currentFilename, currentFormat);
                } else {
                    db.saveToFile(currentFilename);
                }
                return 0;
            }
            else if (arg == "--help" || arg == "-h") {
                printHelp();
                return 0;
            }
        }
    }
    
    cout << "Файл данных: " << currentFilename << endl;
    cout << "Формат: " << (currentFormat == SerializationFormat::BINARY ? "бинарный" : "текстовый") << endl;
    
    // Автозагрузка при старте
    if (currentFormat == SerializationFormat::BINARY) {
        Serializer::deserializeDatabase(&db, currentFilename, currentFormat);
    } else {
        db.loadFromFile(currentFilename);
    }
    
    cout << "Введите команду или 'help' для справки, 'exit' для выхода:" << endl;

    string command;
    while (true) {
        cout << "> ";
        getline(cin, command);

        if (command == "exit") {
            break;
        }
        else if (command == "help") {
            printHelp();
        }
        else if (command.substr(0, 10) == "SAVE_TEXT ") {
            string filename = command.substr(10);
            db.saveToFile(filename);
            cout << "Данные сохранены в текстовый файл: " << filename << endl;
        }
        else if (command.substr(0, 10) == "LOAD_TEXT ") {
            string filename = command.substr(10);
            db.loadFromFile(filename);
            cout << "Данные загружены из текстового файла: " << filename << endl;
        }
        else if (command.substr(0, 12) == "SAVE_BINARY ") {
            string filename = command.substr(12);
            Serializer::serializeDatabase(&db, filename, SerializationFormat::BINARY);
            cout << "Данные сохранены в бинарный файл: " << filename << endl;
        }
        else if (command.substr(0, 12) == "LOAD_BINARY ") {
            string filename = command.substr(12);
            Serializer::deserializeDatabase(&db, filename, SerializationFormat::BINARY);
            cout << "Данные загружены из бинарного файла: " << filename << endl;
        }
        else if (!command.empty()) {
            try {
                db.processCommand(command);
                
                // Автосохранение после каждой команды
                if (currentFormat == SerializationFormat::BINARY) {
                    Serializer::serializeDatabase(&db, currentFilename, currentFormat);
                } else {
                    db.saveToFile(currentFilename);
                }
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
    }

    // Финальное сохранение при выходе
    if (currentFormat == SerializationFormat::BINARY) {
        Serializer::serializeDatabase(&db, currentFilename, currentFormat);
    } else {
        db.saveToFile(currentFilename);
    }
    
    db.destroy();

    cout << "Программа завершена" << endl;
    return 0;
}
