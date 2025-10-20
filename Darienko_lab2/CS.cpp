#include "CS.h"
#include <iostream>
#include <unordered_map>
#include "tools.cpp"
using namespace std;

int CS::nextId = 1;

CS::CS() : id(nextId++), count(0), inwork(0) {}


ostream& operator<<(ostream& out, const CS& cs) {
    cout << endl;
    cout << "--------------" << endl;
    cout << "Id: " << cs.id << endl;
    cout << "Название КС: " << cs.name << endl;
    cout << "Количество цехов: " << cs.count << endl;
    cout << "Цехов в работе: " << cs.inwork << endl;
    cout << "Категория: " << cs.category << endl;
    return out;
}

ofstream& operator<<(ofstream& out, const CS& cs) {
    out << cs.id << endl
        << cs.name << endl
        << cs.count << endl
        << cs.inwork << endl
        << cs.category << endl;
    return out;
}

istream& operator>>(istream& in, CS& cs) {
    cout << "ID компрессорной станции: " << cs.id << endl;
    cout << "Введите название КС:" << endl;
    cs.name = GetName();
    cout << "Введите количество цехов:" << endl;
    cs.count = GetNumber(1);
    cout << "Введите количество цехов в работе:" << endl;
    cs.inwork = GetNumber(0, cs.count);
    cout << "Введите категорию КС:" << endl;
    cs.category = GetName();
    return in;
}

ifstream& operator>>(ifstream& in, unordered_map<int, CS>& css) {
    int count;
    if (((in >> count).fail()) || (in.peek() != '\n') || (count < 0)) {
        in.clear();
        in.ignore(100000, '\n');
        cout << "Файл поврежден!" << endl;
        return in;
    }

    for (int i = 0; i < count; i++) {
        CS cs;

        // Чтение ID
        if (((in >> cs.id).fail()) || (in.peek() != '\n') || (cs.id < 0)) {
            in.clear();
            in.ignore(100000, '\n');
            cout << "Файл поврежден!" << endl;
            return in;
        }
        in.ignore(100000, '\n');

        // Чтение названия
        getline(in, cs.name);
        if (((in >> cs.count).fail()) || (in.peek() != '\n') || (cs.count < 0)) {
            in.clear();
            in.ignore(100000, '\n');
            cout << "Файл поврежден!" << endl;
            return in;
        }

        // Чтение цехов в работе
        if (((in >> cs.inwork).fail()) || (in.peek() != '\n') || (cs.inwork < 0) || (cs.inwork > cs.count)) {
            in.clear();
            in.ignore(100000, '\n');
            cout << "Файл поврежден!" << endl;
            return in;
        }

        in.ignore(100000, '\n');

        // Чтение категории
        getline(in, cs.category);

        // Обновление nextId
        CS::updateNextId(cs.id + 1);
        css.insert({ cs.id, cs });
    }

    return in;
}