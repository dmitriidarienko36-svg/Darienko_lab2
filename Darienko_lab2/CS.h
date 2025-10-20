#pragma once
#include <string>
#include <fstream>
using namespace std;

class CS {
private:
    static int nextId;
    int id;
    string name;
    int count;
    int inwork;
    string category;

public:
    CS();

    // Основные методы
    void create();
    void showInfo() const;
    void edit();
    void saveToFile(std::ofstream& file) const;
    void loadFromFile(std::ifstream& file);

    // Геттеры
    int getId() const { return id; }
    std::string getName() const { return name; }
    int getCount() const { return count; }
    int getInwork() const { return inwork; }
    std::string getCategory() const { return category; }

    // Статический метод для управления ID
    static void updateNextId(int newId) { if (newId > nextId) nextId = newId; }

    friend ostream& operator<<(ostream& out, const CS& cs);
    friend istream& operator>>(istream& in, CS& cs);
    friend ofstream& operator<<(ofstream& out, const CS& cs);
    friend ifstream& operator>>(ifstream& in, unordered_map<int, CS>& css);
};
