#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>
#include "Pipe.h"
#include "CS.h"
#include "Connection.h"
#include "tools.h"

using namespace std;

void menu() {
    cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << endl;
    cout << "1. Добавить трубу" << endl;
    cout << "2. Добавить КС" << endl;
    cout << "3. Просмотр всех объектов" << endl;
    cout << "4. Поиск труб" << endl;
    cout << "5. Поиск КС" << endl;
    cout << "6. Создать соединение" << endl;
    cout << "7. Просмотр всех соединений" << endl;
    cout << "8. Удалить соединение" << endl;
    cout << "9. Топологическая сортировка" << endl;
    cout << "10. Сохранить все" << endl;
    cout << "11. Загрузить все" << endl;
    cout << "12. Выход" << endl;
    cout << "Ваш выбор: ";
}

int main() {
    setlocale(LC_ALL, "Russian");

    unordered_map<int, Pipe> pipes;
    unordered_map<int, CS> css;
    unordered_map<int, Connection> connections;
    int option;

    cout << "Логирование активно. Все входные данные записываются в program_log.txt" << endl;

    while (true) {
        menu();
        option = GetNumber(1, 12);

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
                EditFoundPipes(pipes, foundPipeIds, connections, css);
            }
            break;
        }
        case 5: {
            vector<int> foundCSIds = SearchCSMenu(css);
            if (!foundCSIds.empty()) {
                EditFoundCSWithConnections(css, foundCSIds, connections, pipes);
            }
            break;
        }
        case 6:
            CreateConnection(connections, css, pipes);
            break;
        case 7:
            ShowAllConnections(connections, css, pipes);
            break;
        case 8: {
            cout << "Введите ID соединения для удаления: ";
            int connId = GetNumber(1);
            DeleteConnection(connections, css, pipes, connId);
            break;
        }
        case 9:
            TopologicalSort(css, connections);
            break;
        case 10:
            SaveAllObjects(pipes, css, connections);
            break;
        case 11:
            LoadAllObjects(pipes, css, connections);
            break;
        case 12:
            cout << "Выход из программы..." << endl;
            return 0;
        }
    }
}