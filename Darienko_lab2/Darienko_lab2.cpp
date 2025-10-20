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
    cout << "4. Поиск КС" << endl;
    cout << "5. Сохранить" << endl;
    cout << "6. Загрузить" << endl;
    cout << "7. Выход" << endl;
    cout << "Ваш выбор: ";
}

int main() {
    setlocale(LC_ALL, "Russian");

    unordered_map<int, Pipe> pipes;
    unordered_map<int, CS> css;
    int option;

    while (true) {
        menu();
        option = GetNumber(1, 7);

        switch (option) {
        case 1:
            // AddPipe(pipes); - будет реализовано позже
            cout << "Добавление трубы (в разработке)" << endl;
            break;
        case 2:
            AddCS(css);
            break;
        case 3:
            ShowAllCS(css);
            // ShowAllPipes(pipes); - будет реализовано позже
            break;
        case 4: {
            vector<int> foundIds = SearchCSMenu(css);
            if (!foundIds.empty()) {
                EditFoundCS(css, foundIds);
            }
            break;
        }
        case 5:
            SaveCSToFile(css, "cs_data.txt");
            // SavePipesToFile(pipes, "pipes_data.txt"); - будет реализовано позже
            break;
        case 6:
            LoadCSFromFile(css, "cs_data.txt");
            // LoadPipesFromFile(pipes, "pipes_data.txt"); - будет реализовано позже
            break;
        case 7:
            cout << "Выход из программы..." << endl;
            return 0;
        }
    }
}