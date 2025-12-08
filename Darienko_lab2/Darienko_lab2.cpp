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
    cout << "10. Расчет максимального потока" << endl;
    cout << "11. Поиск кратчайшего пути" << endl;
    cout << "12. Сохранить все" << endl;
    cout << "13. Загрузить все" << endl;
    cout << "14. Выход" << endl;
    cout << "Ваш выбор: ";
}

int main() {
    setlocale(LC_ALL, "Russian");

    unordered_map<int, Pipe> pipes;
    unordered_map<int, CS> css;
    unordered_map<int, Connection> connections;
    int option;
    tools dekan;

    cout << "Логирование активно. Все входные данные записываются в program_log.txt" << endl;

    while (true) {
        menu();
        option = GetNumber(1, 14);

        switch (option) {
        case 1:
            AddPipe(pipes);
            break;
        case 2:
            AddCS(css);
            break;
        case 3:
            dekan.ShowAllObjects(pipes, css);
            break;
        case 4: {
            vector<int> foundPipeIds = SearchPipeMenu(pipes);
            if (!foundPipeIds.empty()) {
                dekan.EditFoundPipes(pipes, foundPipeIds, connections, css);
            }
            break;
        }
        case 5: {
            vector<int> foundCSIds = SearchCSMenu(css);
            if (!foundCSIds.empty()) {
                dekan.EditFoundCSWithConnections(css, foundCSIds, connections, pipes);
            }
            break;
        }
        case 6:
            dekan.CreateConnection(connections, css, pipes);
            break;
        case 7:
            dekan.ShowAllConnections(connections, css, pipes);
            break;
        case 8: {
            cout << "Введите ID соединения для удаления: ";
            int connId = GetNumber(1);
            dekan.DeleteConnection(connections, css, pipes, connId);
            break;
        }
        case 9:
            dekan.TopologicalSort(css, connections);
            break;
        case 10:
            dekan.CalculateMaxFlow(css, connections, pipes);
            break;
        case 11:
            dekan.FindShortestPath(css, connections, pipes);
            break;
        case 12:
            dekan.SaveAllObjects(pipes, css, connections);
            break;
        case 13:
            dekan.LoadAllObjects(pipes, css, connections);
            break;
        case 14:
            cout << "Выход из программы..." << endl;
            return 0;
        }
    }
}