#include "CS.h"
#include <iostream>
#include <unordered_map>
#include <algorithm>
#include "tools.h"
using namespace std;

int CS::nextId = 1;

CS::CS() : id(nextId++), count(0), inwork(0) {}

CS::CS(int id, string name, int count, int inwork, string category)
    : id(id), name(name), count(count), inwork(inwork), category(category) {
    updateNextId(id + 1);
}

ostream& operator<<(ostream& out, const CS& cs) {
    cout << endl;
    cout << "--------------" << endl;
    cout << "Id: " << cs.id << endl;
    cout << "Название КС: " << cs.name << endl;
    cout << "Количество цехов: " << cs.count << endl;
    cout << "Цехов в работе: " << cs.inwork << endl;
    cout << "Незадействовано цехов: " << (cs.count - cs.inwork) << endl;
    cout << "Процент незадействованных: " << cs.getUnusedPercentage() << "%" << endl;
    cout << "Категория: " << cs.category << endl;
    cout << "Соединений: " << cs.connectionIds.size() << endl;
    return out;
}

ofstream& operator<<(ofstream& out, const CS& cs) {
    out << cs.id << endl
        << cs.name << endl
        << cs.count << endl
        << cs.inwork << endl
        << cs.category << endl
        << cs.connectionIds.size() << endl;
    for (int connId : cs.connectionIds) {
        out << connId << endl;
    }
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
    cs.connectionIds.clear(); // Новая КС не имеет соединений
    return in;
}

ifstream& operator>>(ifstream& in, CS& cs) {
    in >> cs.id;
    in.ignore();
    getline(in, cs.name);
    in >> cs.count;
    in >> cs.inwork;
    in.ignore();
    getline(in, cs.category);

    int connCount;
    in >> connCount;
    cs.connectionIds.clear();
    for (int i = 0; i < connCount; i++) {
        int connId;
        in >> connId;
        cs.connectionIds.push_back(connId);
    }
    return in;
}

void AddCS(unordered_map<int, CS>& css) {
    CS newCS;
    cin >> newCS;
    css.insert({ newCS.getId(), newCS });
    cout << "КС успешно добавлена!" << endl;
}

vector<int> SearchCSByName(const unordered_map<int, CS>& css) {
    vector<int> foundIds;
    cout << "Введите название КС для поиска: ";
    string searchName = GetName();

    for (const auto& pair : css) {
        const CS& cs = pair.second;
        string csNameLower = cs.getName();
        string searchNameLower = searchName;
        transform(csNameLower.begin(), csNameLower.end(), csNameLower.begin(), ::tolower);
        transform(searchNameLower.begin(), searchNameLower.end(), searchNameLower.begin(), ::tolower);

        if (csNameLower.find(searchNameLower) != string::npos) {
            foundIds.push_back(cs.getId());
        }
    }
    return foundIds;
}

vector<int> SearchCSByUnusedPercentage(const unordered_map<int, CS>& css) {
    vector<int> foundIds;
    cout << "Введите минимальный процент незадействованных цехов: ";
    double minPercent = GetNumber(0.0, 100.0);
    cout << "Введите максимальный процент незадействованных цехов: ";
    double maxPercent = GetNumber(minPercent, 100.0);

    for (const auto& pair : css) {
        const CS& cs = pair.second;
        double unusedPercent = cs.getUnusedPercentage();
        if (unusedPercent >= minPercent && unusedPercent <= maxPercent) {
            foundIds.push_back(cs.getId());
        }
    }
    return foundIds;
}

vector<int> SearchCSMenu(const unordered_map<int, CS>& css) {
    if (css.empty()) {
        cout << "Нет доступных КС для поиска!" << endl;
        return {};
    }

    int searchChoice;
    vector<int> foundIds;

    do {
        cout << "\n=== МЕНЮ ПОИСКА КС ===" << endl;
        cout << "1. Поиск по названию" << endl;
        cout << "2. Поиск по проценту незадействованных цехов" << endl;
        cout << "3. Вернуться в главное меню" << endl;
        cout << "Введите выбор: ";

        searchChoice = GetNumber(1, 3);

        switch (searchChoice) {
        case 1:
            foundIds = SearchCSByName(css);
            break;
        case 2:
            foundIds = SearchCSByUnusedPercentage(css);
            break;
        case 3:
            return {};
        }

        if (!foundIds.empty()) {
            cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===" << endl;
            for (int id : foundIds) {
                auto it = css.find(id);
                if (it != css.end()) {
                    cout << it->second;
                }
            }
            cout << "Найдено КС: " << foundIds.size() << endl;

            cout << "\nВыберите действие:" << endl;
            cout << "1. Редактировать найденные КС" << endl;
            cout << "2. Вернуться в меню поиска" << endl;
            cout << "3. Вернуться в главное меню" << endl;

            int actionChoice = GetNumber(1, 3);
            if (actionChoice == 1) return foundIds;
            if (actionChoice == 3) return {};
        }
        else {
            cout << "КС по заданным критериям не найдены!" << endl;
        }
    } while (searchChoice != 3);

    return {};
}

void ChangeCSInWork(unordered_map<int, CS>& css, int csId) {
    auto it = css.find(csId);
    if (it == css.end()) {
        cout << "КС с ID " << csId << " не существует!" << endl;
        return;
    }

    CS& cs = it->second;
    cout << "Текущее количество рабочих цехов: " << cs.getInwork() << endl;
    cout << "Максимально возможное: " << cs.getCount() << endl;
    cout << "Введите новое количество рабочих цехов: ";
    int newInwork = GetNumber(0, cs.getCount());
    cs.setInwork(newInwork);
    cout << "Количество рабочих цехов обновлено!" << endl;
}