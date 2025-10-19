
#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <chrono>


using namespace std;

void menu(Pipe& t, CS& cs) {
    int option;
    while (true) {
        cout << "\nВыберите действие: \n1. Добавить трубу\n2. Добавить КС\n3. Просмотр всех объектов\n4. Редактировать трубу\n5. Редактировать КС\n6. Сохранить\n7. Загрузить\n9. Выход\n";
        cout << "Ваш выбор: ";
        option = CheckIntInput();

        switch (option) {
        case 1:
            AddPipe(t);
            break;
        case 2:
            AddCS(cs);
            break;
        case 3:
            ShowPipe(t);
            ShowCS(cs);
            break;
        case 4:
            EditPipeStatus(t);
            break;
        case 5:
            EditCSWorkshops(cs);
            break;
        case 6:
            SaveToFile(t, cs);
            break;
        case 7:
            LoadFromFile(t, cs);
            break;
        case 9:
            cout << "Выход из программы..." << endl;
            return;
        default:
            cout << "Неверный выбор! Попробуйте снова." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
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

    vector<Pipe> pipes;
    vector<KS> kss;
    menu(pipes, kss);
    return 0;
}