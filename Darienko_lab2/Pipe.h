#pragma once
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <sstream>
using namespace std;

class Pipe {
private:
    static int nextId;
    int id;
    string name;
    double length;
    int diameter;
    bool inRepair;

public:
    Pipe();
    Pipe(int id, string name, double length, int diameter, bool inRepair);

    // Геттеры
    int getId() const { return id; }
    string getName() const { return name; }
    double getLength() const { return length; }
    int getDiameter() const { return diameter; }
    bool isInRepair() const { return inRepair; }

    // Сеттеры
    void setRepairStatus(bool status) { inRepair = status; }
    void toggleRepair() { inRepair = !inRepair; }

    // Статический метод для управления ID
    static void updateNextId(int newId) { if (newId > nextId) nextId = newId; }

    friend ostream& operator<<(ostream& out, const Pipe& pipe);
    friend istream& operator>>(istream& in, Pipe& pipe);
    friend ofstream& operator<<(ofstream& out, const Pipe& pipe);
    friend ifstream& operator>>(ifstream& in, Pipe& pipe);
};

// Функции для работы с контейнером труб
void AddPipe(unordered_map<int, Pipe>& pipes);
void ShowAllPipes(const unordered_map<int, Pipe>& pipes);
vector<int> SearchPipeMenu(const unordered_map<int, Pipe>& pipes);
void EditFoundPipes(unordered_map<int, Pipe>& pipes, const vector<int>& foundIds);
void SavePipesToFile(const unordered_map<int, Pipe>& pipes, const string& filename);
void LoadPipesFromFile(unordered_map<int, Pipe>& pipes, const string& filename);
vector<int> ParsePipeIds(const string& input, const vector<int>& availableIds);
vector<int> SelectPipeIds(const vector<int>& availableIds);