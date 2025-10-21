#include "Pipe.h"
#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <sstream>
#include "tools.h"
using namespace std;

int Pipe::nextId = 1;

Pipe::Pipe() : id(nextId++), length(0.0), diameter(0), inRepair(false) {}

Pipe::Pipe(int id, string name, double length, int diameter, bool inRepair)
    : id(id), name(name), length(length), diameter(diameter), inRepair(inRepair) {
    updateNextId(id + 1);
}

ostream& operator<<(ostream& out, const Pipe& pipe) {
    out << "\n--------------" << endl;
    out << "ID: " << pipe.id << endl;
    out << "Название: " << pipe.name << endl;
    out << "Длина: " << pipe.length << endl;
    out << "Диаметр: " << pipe.diameter << endl;
    out << "В ремонте: " << (pipe.inRepair ? "Да" : "Нет") << endl;
    return out;
}

ofstream& operator<<(ofstream& out, const Pipe& pipe) {
    out << pipe.id << endl
        << pipe.name << endl
        << pipe.length << endl
        << pipe.diameter << endl
        << pipe.inRepair << endl;
    return out;
}

istream& operator>>(istream& in, Pipe& pipe) {
    cout << "ID трубы: " << pipe.id << endl;
    cout << "Введите название трубы:" << endl;
    pipe.name = GetName();
    cout << "Введите длину трубы:" << endl;
    pipe.length = GetNumber(0.01);
    cout << "Введите диаметр трубы:" << endl;
    pipe.diameter = GetNumber(1);
    cout << "Труба в ремонте? (1 - да, 0 - нет):" << endl;
    pipe.inRepair = GetNumber(0, 1);
    return in;
}

ifstream& operator>>(ifstream& in, Pipe& pipe) {
    in >> pipe.id;
    in.ignore();
    getline(in, pipe.name);
    in >> pipe.length;
    in >> pipe.diameter;
    in >> pipe.inRepair;
    return in;
}

// Функция добавления трубы
void AddPipe(unordered_map<int, Pipe>& pipes) {
    Pipe newPipe;
    cin >> newPipe;
    pipes.insert({ newPipe.getId(), newPipe });
    cout << "Труба успешно добавлена!" << endl;
}

// Функция показа всех труб
void ShowAllPipes(const unordered_map<int, Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет доступных труб!" << endl;
        return;
    }

    cout << "\n=== ВСЕ ТРУБЫ ===" << endl;
    for (const auto& pair : pipes) {
        cout << pair.second;
    }
    cout << "Всего труб: " << pipes.size() << endl;
}

// Поиск труб по названию
vector<int> SearchPipesByName(const unordered_map<int, Pipe>& pipes) {
    vector<int> foundIds;

    cout << "Введите название трубы для поиска: ";
    string searchName = GetName();

    for (const auto& pair : pipes) {
        const Pipe& pipe = pair.second;
        string pipeNameLower = pipe.getName();
        string searchNameLower = searchName;
        transform(pipeNameLower.begin(), pipeNameLower.end(), pipeNameLower.begin(), ::tolower);
        transform(searchNameLower.begin(), searchNameLower.end(), searchNameLower.begin(), ::tolower);

        if (pipeNameLower.find(searchNameLower) != string::npos) {
            foundIds.push_back(pipe.getId());
        }
    }

    return foundIds;
}

// Поиск труб по статусу ремонта
vector<int> SearchPipesByRepairStatus(const unordered_map<int, Pipe>& pipes) {
    vector<int> foundIds;

    cout << "Искать трубы в ремонте? (1 - да, 0 - нет): ";
    bool searchInRepair = GetNumber(0, 1);

    for (const auto& pair : pipes) {
        const Pipe& pipe = pair.second;
        if (pipe.isInRepair() == searchInRepair) {
            foundIds.push_back(pipe.getId());
        }
    }

    return foundIds;
}

// Меню поиска труб
vector<int> SearchPipeMenu(const unordered_map<int, Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет доступных труб для поиска!" << endl;
        return {};
    }

    int searchChoice;
    vector<int> foundIds;

    do {
        cout << "\n=== МЕНЮ ПОИСКА ТРУБ ===" << endl;
        cout << "1. Поиск по названию" << endl;
        cout << "2. Поиск по статусу ремонта" << endl;
        cout << "3. Вернуться в главное меню" << endl;
        cout << "Введите выбор: ";

        searchChoice = GetNumber(1, 3);

        switch (searchChoice) {
        case 1:
            foundIds = SearchPipesByName(pipes);
            break;
        case 2:
            foundIds = SearchPipesByRepairStatus(pipes);
            break;
        case 3:
            cout << "Возврат в главное меню..." << endl;
            return {};
        }

        // Показ результатов поиска
        if (!foundIds.empty()) {
            cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===" << endl;
            for (int id : foundIds) {
                auto it = pipes.find(id);
                if (it != pipes.end()) {
                    cout << it->second;
                }
            }
            cout << "Найдено труб: " << foundIds.size() << endl;

            // Предложение редактирования
            cout << "\nВыберите действие:" << endl;
            cout << "1. Редактировать найденные трубы" << endl;
            cout << "2. Вернуться в меню поиска" << endl;
            cout << "3. Вернуться в главное меню" << endl;
            cout << "Введите выбор: ";

            int actionChoice = GetNumber(1, 3);

            if (actionChoice == 1) {
                return foundIds;
            }
            else if (actionChoice == 3) {
                return {};
            }
        }
        else {
            cout << "Трубы по заданным критериям не найдены!" << endl;
        }

    } while (searchChoice != 3);

    return {};
}
void EditFoundPipes(unordered_map<int, Pipe>& pipes, const vector<int>& foundIds) {
    if (foundIds.empty()) {
        cout << "Нет труб для редактирования!" << endl;
        return;
    }

    cout << "\n=== НАЙДЕННЫЕ ТРУБЫ ДЛЯ РЕДАКТИРОВАНИЯ ===" << endl;
    for (int id : foundIds) {
        auto it = pipes.find(id);
        if (it != pipes.end()) {
            cout << it->second;
        }
    }

    cout << "\nВыберите действие:" << endl;
    cout << "1. Редактировать все найденные трубы" << endl;
    cout << "2. Выбрать конкретные трубы для редактирования" << endl;
    cout << "3. Вернуться в главное меню" << endl;
    cout << "Введите выбор: ";

    int choice = GetNumber(1, 3);

    switch (choice) {
    case 1: {
        // Пакетное редактирование всех найденных труб
        cout << "Изменить статус ремонта для всех найденных труб? (1 - да, 0 - нет): ";
        int changeAll = GetNumber(0, 1);

        if (changeAll) {
            cout << "Установить статус 'в ремонте'? (1 - да, 0 - нет): ";
            bool newStatus = GetNumber(0, 1);

            int changedCount = 0;
            for (int id : foundIds) {
                auto it = pipes.find(id);
                if (it != pipes.end()) {
                    it->second.setRepairStatus(newStatus);
                    changedCount++;
                }
            }
            cout << "Статус ремонта изменен для " << changedCount << " труб." << endl;
        }
        break;
    }
    case 2: {
        // Редактирование выбранных пользователем труб
        vector<int> selectedIds = SelectPipeIds(foundIds);

        if (!selectedIds.empty()) {
            cout << "Изменить статус ремонта для выбранных труб? (1 - да, 0 - нет): ";
            int changeSelected = GetNumber(0, 1);

            if (changeSelected) {
                cout << "Установить статус 'в ремонте'? (1 - да, 0 - нет): ";
                bool newStatus = GetNumber(0, 1);

                int changedCount = 0;
                for (int id : selectedIds) {
                    auto it = pipes.find(id);
                    if (it != pipes.end()) {
                        it->second.setRepairStatus(newStatus);
                        changedCount++;
                    }
                }
                cout << "Статус ремонта изменен для " << changedCount << " труб." << endl;
            }
        }
        break;
    }
    case 3:
        cout << "Возврат в главное меню..." << endl;
        break;
    }
}
// Функция для парсинга ID труб из ввода пользователя
vector<int> ParsePipeIds(const string& input, const vector<int>& availableIds) {
    vector<int> result;

    // Используем istringstream для чтения из строки
    istringstream ss(input);
    string token;

    while (ss >> token) {
        try {
            int id = stoi(token);
            // Проверяем, что ID существует в доступных ID и еще не добавлен
            if (find(availableIds.begin(), availableIds.end(), id) != availableIds.end() &&
                find(result.begin(), result.end(), id) == result.end()) {
                result.push_back(id);
            }
        }
        catch (const exception& e) {
            // Игнорируем некорректный ввод
        }
    }

    return result;
}

vector<int> SelectPipeIds(const vector<int>& availableIds) {
    vector<int> selectedIds;

    cout << "\nДоступные ID труб: ";
    for (int id : availableIds) {
        cout << id << " ";
    }
    cout << endl;

    cout << "Вводите ID труб по одному (0 - завершить выбор):" << endl;

    while (true) {
        cout << "Введите ID: ";
        int id = GetNumber(0); // 0 для завершения

        if (id == 0) {
            break;
        }

        // Проверяем, что ID существует в доступных
        if (find(availableIds.begin(), availableIds.end(), id) == availableIds.end()) {
            cout << "Труба с ID " << id << " не найдена в результатах поиска!" << endl;
            continue;
        }

        // Проверяем, что ID еще не добавлен
        if (find(selectedIds.begin(), selectedIds.end(), id) != selectedIds.end()) {
            cout << "Труба с ID " << id << " уже выбрана!" << endl;
            continue;
        }

        selectedIds.push_back(id);
        cout << "Труба " << id << " добавлена к выбору." << endl;
    }

    // Выводим выбранные ID
    if (!selectedIds.empty()) {
        cout << "\nВыбранные ID труб: ";
        for (int id : selectedIds) {
            cout << id << " ";
        }
        cout << endl;
        cout << "Всего выбрано труб: " << selectedIds.size() << endl;
    }
    else {
        cout << "Не выбрано ни одной трубы!" << endl;
    }

    return selectedIds;
}
// Функция сохранения труб в файл
void SavePipesToFile(const unordered_map<int, Pipe>& pipes, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    file << pipes.size() << endl;
    for (const auto& pair : pipes) {
        file << pair.second;
    }

    file.close();
    cout << "Трубы успешно сохранены в файл: " << filename << endl;
}

// Функция загрузки труб из файла
void LoadPipesFromFile(unordered_map<int, Pipe>& pipes, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }

    int count;
    if (!(file >> count) || count < 0) {
        cout << "Файл поврежден!" << endl;
        return;
    }

    unordered_map<int, Pipe> tempPipes;
    for (int i = 0; i < count; i++) {
        Pipe pipe;
        if (!(file >> pipe)) {
            cout << "Ошибка чтения данных трубы!" << endl;
            return;
        }
        Pipe::updateNextId(pipe.getId() + 1);
        tempPipes.insert({ pipe.getId(), pipe });
    }

    pipes = tempPipes;
    file.close();
    cout << "Трубы успешно загружены из файла: " << filename << endl;
}