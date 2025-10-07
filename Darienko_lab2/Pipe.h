#pragma once
#include <string>
#include <fstream>

class Pipe {
private:
    static int nextId;
    int id;
    std::string name;
    float length;
    int diameter;
    bool status;

public:
    Pipe();
    void create();
    void showInfo() const;
    void edit();
    void saveToFile(std::ofstream& file) const;
    void loadFromFile(std::ifstream& file);

    // Геттеры
    int getId() const { return id; }
    std::string getName() const { return name; }
    float getLength() const { return length; }
    int getDiameter() const { return diameter; }
    bool getStatus() const { return status; }

    // Статический метод для управления ID
    static void updateNextId(int newId) { if (newId > nextId) nextId = newId; }
};

#endif