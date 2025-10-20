
#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <chrono>
#include <unordered_map>
#include <format>
#include "logging.h"
#include "Pipe.h"
#include "CS.h"

using namespace std;


void menu() {
        cout << "1. Добавить трубу" << endl;
        cout << "2. Добавить КС" << endl;
        cout << "3. Просмотр всех объектов" << endl;
        cout << "4. Редактировать трубу" << endl;
        cout << "5. Редактировать КС" << endl;
        cout << "6. Пакетное редактирование труб" << endl;
        cout << "7. Сохранить" << endl;
        cout << "8. Загрузить" << endl;
        cout << "9. Выход" << endl;
        cout << "Ваш выбор: ";
}

int main()
{
    setlocale(LC_ALL, "Russian");

    logging cer_out(cerr);
    string time = format("{:%d_%m_%Y %H_%M_%OS}", chrono::system_clock::now());
    ofstream logfile("log_" + time);
    if (logfile)
    {
        cer_out.redirect(logfile)
    }

    unordered_map<int,Pipe> pipes;
    unordered_map<int,CS> css;
    int option;
    while (true) {
        menu();
        option = GetNumber(1,9);

        switch (option) {
        case 1:
            //AddPipe(t);
            break;
        case 2:
            //AddCS(cs);
            break;
        case 3:
            //ShowPipe(t);
            //ShowCS(cs);
            break;
        case 4:
            //EditPipeStatus(t);
            break;
        case 5:
            //EditCSWorkshops(cs);
            break;
        case 6:
            //EditGroup(t, cs);
            break;
        case 7:
            //SaveToFile(t, cs);
            break;
        case 8:
            //LoadFromFile(t, cs);
            break;
        case 9:
            cout << "Выход из программы..." << endl;
            return;
        }
    }
}