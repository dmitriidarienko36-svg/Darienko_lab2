#include "CS.h"
#include <iostream>
using namespace std;

int CS::nextId = 1;

CS::CS() : id(nextId++), count(0), inwork(0) {}

void CS::create() {
    std::cout << "Введите название компрессорной станции: ";
    std::getline(std::cin, name);
    count = CheckInput<int>("Введите количество цехов: ");

    inwork = CheckInput<int>("Введите количество цехов в работе: ");
    while (inwork > count) {
        std::cout << "Количество работающих цехов не может превышать общее количество! Введите снова: ";
        inwork = CheckInput<int>("");
    }

    std::cout << "Введите класс станции: ";
    std::cin >> category;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Компрессорная станция создана с ID: " << id << std::endl;
}

void CS::showInfo() const {
    std::cout << "=== Компрессорная станция (ID: " << id << ") ===" << std::endl;
    std::cout << "Название: " << name << std::endl;
    std::cout << "Количество цехов: " << count << std::endl;
    std::cout << "Цехов в работе: " << inwork << std::endl;
    std::cout << "Класс станции: " << category << std::endl;
}

void CS::edit() {
    std::cout << "Текущее состояние: " << inwork << " из " << count << " цехов в работе" << std::endl;
    std::cout << "1. Запустить цех\n2. Остановить цех\n3. Отмена\nВыберите действие: ";
    int choice = CheckInput<int>("");

    switch (choice) {
    case 1:
        if (inwork < count) {
            inwork++;
            std::cout << "Цех запущен. Теперь " << inwork << " из " << count << " цехов в работе" << std::endl;
        }
        else {
            std::cout << "Все цехи уже работают!" << std::endl;
        }
        break;
    case 2:
        if (inwork > 0) {
            inwork--;
            std::cout << "Цех остановлен. Теперь " << inwork << " из " << count << " цехов в работе" << std::endl;
        }
        else {
            std::cout << "Нет работающих цехов!" << std::endl;
        }
        break;
    case 3:
        std::cout << "Отмена операции" << std::endl;
        break;
    default:
        std::cout << "Неверный выбор!" << std::endl;
    }
}

void CS::saveToFile(std::ofstream& file) const {
    file << "CS" << std::endl;
    file << id << std::endl;
    file << name << std::endl;
    file << count << std::endl;
    file << inwork << std::endl;
    file << category << std::endl;
}

void CS::loadFromFile(std::ifstream& file) {
    file >> id;
    file.ignore();
    std::getline(file, name);
    file >> count;
    file >> inwork;
    file >> category;
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    updateNextId(id);
}