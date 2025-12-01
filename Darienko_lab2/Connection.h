#pragma once
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>
using namespace std;

class Connection {
    static int nextId;
    int id;
    int csInId;    // ID КС входа
    int csOutId;   // ID КС выхода
    int pipeId;    // ID трубы

public:
    Connection();
    Connection(int id, int csInId, int csOutId, int pipeId);

    // Геттеры
    int getId() const { return id; }
    int getCsInId() const { return csInId; }
    int getCsOutId() const { return csOutId; }
    int getPipeId() const { return pipeId; }

    // Статический метод для управления ID
    static void updateNextId(int newId) { if (newId > nextId) nextId = newId; }

    friend ostream& operator<<(ostream& out, const Connection& conn);
    friend ofstream& operator<<(ofstream& out, const Connection& conn);
    friend ifstream& operator>>(ifstream& in, Connection& conn);
};