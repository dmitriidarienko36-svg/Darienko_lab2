#include "CS.h"
#include <iostream>
#include <unordered_map>
#include <algorithm>
#include "tools.cpp"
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

ifstream& operator>>(ifstream& in, CS& cs) {
    in >> cs.id;
    in.ignore();
    getline(in, cs.name);
    in >> cs.count;
    in >> cs.inwork;
    in.ignore();
    getline(in, cs.category);
    return in;
}

// Функция добавления КС
void AddCS(unordered_map<int, CS>& css) {
    CS newCS;
    cin >> newCS;
    css.insert({ newCS.getId(), newCS });
    cout << "КС успешно добавлена!" << endl;
}

// Функция показа всех КС
void ShowAllCS(const unordered_map<int, CS>& css) {
    if (css.empty()) {
        cout << "Нет доступных КС!" << endl;
        return;
    }

    cout << "\n=== ВСЕ КОМПРЕССОРНЫЕ СТАНЦИИ ===" << endl;
    for (const auto& pair : css) {
        cout << pair.second;
    }
    cout << "Всего КС: " << css.size() << endl;
}

// Поиск КС по названию
vector<int> SearchCSByName(const unordered_map<int, CS>& css) {
    vector<int> foundIds;

    cout << "Введите название КС для поиска: ";
    string searchName = GetName();

    for (const auto& pair : css) {
        const CS& cs = pair.second;
        // Поиск по частичному совпадению (без учета регистра)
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

// Поиск КС по проценту незадействованных цехов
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

// Меню поиска КС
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
            cout << "Возврат в главное меню..." << endl;
            return {};
        }

        // Показ результатов поиска
        if (!foundIds.empty()) {
            cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===" << endl;
            for (int id : foundIds) {
                auto it = css.find(id);
                if (it != css.end()) {
                    cout << it->second;
                }
            }
            cout << "Найдено КС: " << foundIds.size() << endl;

            // Предложение редактирования
            cout << "\nВыберите действие:" << endl;
            cout << "1. Редактировать найденные КС" << endl;
            cout << "2. Вернуться в меню поиска" << endl;
            cout << "3. Вернуться в главное меню" << endl;
            cout << "Введите выбор: ";

            int actionChoice = GetNumber(1, 3);

            if (actionChoice == 1) {
                return foundIds; // Возвращаем найденные ID для редактирования
            }
            else if (actionChoice == 3) {
                return {};
            }
        }
        else {
            cout << "КС по заданным критериям не найдены!" << endl;
        }

    } while (searchChoice != 3);

    return {};
}

// Редактирование найденных КС
void EditFoundCS(unordered_map<int, CS>& css, const vector<int>& foundIds) {
    if (foundIds.empty()) {
        cout << "Нет КС для редактирования!" << endl;
        return;
    }

    // Показываем найденные КС еще раз
    cout << "\n=== НАЙДЕННЫЕ КС ДЛЯ РЕДАКТИРОВАНИЯ ===" << endl;
    for (int id : foundIds) {
        auto it = css.find(id);
        if (it != css.end()) {
            cout << it->second;
        }
    }

    cout << "Введите ID КС для редактирования: ";
    int editId = GetNumber(1);

    // Проверяем, что ID есть в найденных
    if (find(foundIds.begin(), foundIds.end(), editId) == foundIds.end()) {
        cout << "КС с ID " << editId << " не найдена в результатах поиска!" << endl;
        return;
    }

    auto it = css.find(editId);
    if (it == css.end()) {
        cout << "КС с ID " << editId << " не существует!" << endl;
        return;
    }

    CS& cs = it->second;
    int choice;

    do {
        cout << "\n=== РЕДАКТИРОВАНИЕ КС ===" << endl;
        cout << cs;
        cout << "\nВыберите действие:" << endl;
        cout << "1. Удалить КС" << endl;
        cout << "2. Изменить количество рабочих цехов" << endl;
        cout << "3. Вернуться в главное меню" << endl;
        cout << "Введите выбор: ";

        choice = GetNumber(1, 3);

        switch (choice) {
        case 1: {
            cout << "Вы уверены, что хотите удалить КС '" << cs.getName() << "'? (1 - да, 0 - нет): ";
            int confirm = GetNumber(0, 1);
            if (confirm == 1) {
                css.erase(it);
                cout << "КС удалена!" << endl;
                return;
            }
            break;
        }
        case 2: {
            cout << "Текущее количество рабочих цехов: " << cs.getInwork() << endl;
            cout << "Максимально возможное: " << cs.getCount() << endl;
            cout << "Введите новое количество рабочих цехов: ";
            int newInwork = GetNumber(0, cs.getCount());
            cs.setInwork(newInwork);
            cout << "Количество рабочих цехов обновлено!" << endl;
            break;
        }
        case 3:
            cout << "Возврат в главное меню..." << endl;
            break;
        }
    } while (choice != 3);
}

// Функция сохранения КС в файл
void SaveCSToFile(const unordered_map<int, CS>& css, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    file << css.size() << endl;
    for (const auto& pair : css) {
        file << pair.second;
    }

    file.close();
    cout << "КС успешно сохранены в файл: " << filename << endl;
}

// Функция загрузки КС из файла
void LoadCSFromFile(unordered_map<int, CS>& css, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }

    int count;
    if (((file >> count).fail()) || (file.peek() != '\n') || (count < 0)) {
        file.clear();
        file.ignore(100000, '\n');
        cout << "Файл поврежден!" << endl;
        return;
    }

    unordered_map<int, CS> tempCSS;
    for (int i = 0; i < count; i++) {
        CS cs;
        if (!(file >> cs)) {
            cout << "Ошибка чтения данных КС!" << endl;
            return;
        }
        CS::updateNextId(cs.getId() + 1);
        tempCSS.insert({ cs.getId(), cs });
    }

    css = tempCSS;
    file.close();
    cout << "КС успешно загружены из файла: " << filename << endl;
}