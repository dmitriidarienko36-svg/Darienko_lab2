#include "Pipe.h"
#include <iostream>

int Pipe::nextId = 1;

Pipe::Pipe() : id(nextId++), length(0), diameter(0), status(true) {}

void Pipe::create() {
    std::cout << "Введите название трубы: ";
    std::getline(std::cin, name);
    length = CheckInput<float>("Введите длину трубы: ");
    diameter = CheckInput<int>("Введите диаметр трубы: ");
    status = true;
    std::cout << "Труба создана с ID: " << id << std::endl;
}

void Pipe::showInfo() const {
    std::cout << "=== Труба (ID: " << id << ") ===" << std::endl;
    std::cout << "Название: " << name << std::endl;
    std::cout << "Длина: " << length << std::endl;
    std::cout << "Диаметр: " << diameter << std::endl;
    std::cout << "В ремонте: " << (status ? "Да" : "Нет") << std::endl;
}

void Pipe::edit() {
    std::cout << "Текущий статус ремонта: " << (status ? "В ремонте" : "Не в ремонте") << std::endl;
    std::cout << "Изменить статус? (1 - да, 0 - нет): ";
    int choice;
    std::cin >> choice;
    if (choice == 1) {
        status = !status;
        std::cout << "Статус изменен на: " << (status ? "В ремонте" : "Не в ремонте") << std::endl;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void Pipe::saveToFile(std::ofstream& file) const {
    file << "PIPE" << std::endl;
    file << id << std::endl;
    file << name << std::endl;
    file << length << std::endl;
    file << diameter << std::endl;
    file << status << std::endl;
}

void Pipe::loadFromFile(std::ifstream& file) {
    file >> id;
    file.ignore();
    std::getline(file, name);
    file >> length;
    file >> diameter;
    file >> status;
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    updateNextId(id);
}