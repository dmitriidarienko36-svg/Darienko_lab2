#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>
#include "Pipe.h"
#include "CS.h"
#include "tools.h"

using namespace std;

void menu() {
    cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << endl;
    cout << "1. Добавить трубу" << endl;
    cout << "2. Добавить КС" << endl;
    cout << "3. Просмотр всех объектов" << endl;
    cout << "4. Поиск труб" << endl;
    cout << "5. Поиск КС" << endl;
    cout << "6. Сохранить все" << endl;
    cout << "7. Загрузить все" << endl;
    cout << "8. Выход" << endl;
    cout << "Ваш выбор: ";
}

int main() {
    setlocale(LC_ALL, "Russian");

    unordered_map<int, Pipe> pipes;
    unordered_map<int, CS> css;
    int option;

    cout << "Логирование активно. Все входные данные записываются в program_log.txt" << endl;

    while (true) {
        menu();
        option = GetNumber(1, 8);

        switch (option) {
        case 1:
            AddPipe(pipes);
            break;
        case 2:
            AddCS(css);
            break;
        case 3:
            ShowAllObjects(pipes, css);
            break;
        case 4: {
            vector<int> foundPipeIds = SearchPipeMenu(pipes);
            if (!foundPipeIds.empty()) {
                EditFoundPipes(pipes, foundPipeIds);
            }
            break;
        }
        case 5: {
            vector<int> foundCSIds = SearchCSMenu(css);
            if (!foundCSIds.empty()) {
                EditFoundCS(css, foundCSIds);
            }
            break;
        }
        case 6:
            SaveAllObjects(pipes, css);
            break;
        case 7:
            LoadAllObjects(pipes, css);
            break;
        case 8:
            cout << "Выход из программы..." << endl;
            return 0;
        }
    }
}