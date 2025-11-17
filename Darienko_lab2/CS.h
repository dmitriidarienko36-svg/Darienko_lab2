#pragma once
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>
using namespace std;

class CS {
    static int nextId;
    int id;
    string name;
    int count;
    int inwork;
    string category;
    vector<int> connectionIds; // ID соединений, в которых участвует КС

public:
    CS();
    CS(int id, string name, int count, int inwork, string category);

    // Геттеры
    int getId() const { return id; }
    string getName() const { return name; }
    int getCount() const { return count; }
    int getInwork() const { return inwork; }
    string getCategory() const { return category; }
    const vector<int>& getConnectionIds() const { return connectionIds; }
    bool isConnected() const { return !connectionIds.empty(); }

    // Сеттеры
    void setInwork(int newInwork) {
        if (newInwork >= 0 && newInwork <= count)
            inwork = newInwork;
    }
    void addConnection(int connId) { connectionIds.push_back(connId); }
    void removeConnection(int connId) {
        connectionIds.erase(remove(connectionIds.begin(), connectionIds.end(), connId), connectionIds.end());
    }
    void clearConnections() { connectionIds.clear(); }

    // Расчет процента незадействованных цехов
    double getUnusedPercentage() const {
        if (count == 0) return 0.0;
        return ((count - inwork) * 100.0) / count;
    }

    // Статический метод для управления ID
    static void updateNextId(int newId) { if (newId > nextId) nextId = newId; }

    friend ostream& operator<<(ostream& out, const CS& cs);
    friend istream& operator>>(istream& in, CS& cs);
    friend ofstream& operator<<(ofstream& out, const CS& cs);
    friend ifstream& operator>>(ifstream& in, CS& cs);
};

// Функции для работы с контейнером КС
void AddCS(unordered_map<int, CS>& css);
vector<int> SearchCSMenu(const unordered_map<int, CS>& css);
vector<int> SearchCSByName(const unordered_map<int, CS>& css);
vector<int> SearchCSByUnusedPercentage(const unordered_map<int, CS>& css);
void ChangeCSInWork(unordered_map<int, CS>& css, int csId);