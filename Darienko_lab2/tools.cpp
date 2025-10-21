#include "tools.h"
#include "Pipe.h"
#include "CS.h"

using namespace std;

// Функция логирования - перезаписывает файл при каждом запуске
void LogInput(const string& input) {
    static ofstream logFile("program_log.txt", ios::out);
    if (logFile.is_open()) {
        logFile << input << endl;
    }
}

string GetName() {
    string name;
    while (true) {
        getline(cin, name);
        if (!name.empty()) {
            LogInput(name);
            return name;
        }
        else {
            cout << "Неверный ввод. Пожалуйста, введите непустое название: ";
        }
    }
}

void WaitForAnyKey() {
    cout << "Нажмите Enter для продолжения..." << endl;
    cin.ignore();
    cin.get();
}

void ShowAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css) {
    cout << "\n=== ВСЕ ОБЪЕКТЫ ===" << endl;

    if (pipes.empty()) {
        cout << "Нет доступных труб!" << endl;
    }
    else {
        cout << "\n--- ТРУБЫ ---" << endl;
        for (const auto& pair : pipes) {
            cout << pair.second;
        }
        cout << "Всего труб: " << pipes.size() << endl;
    }

    if (css.empty()) {
        cout << "Нет доступных КС!" << endl;
    }
    else {
        cout << "\n--- КОМПРЕССОРНЫЕ СТАНЦИИ ---" << endl;
        for (const auto& pair : css) {
            cout << pair.second;
        }
        cout << "Всего КС: " << css.size() << endl;
    }
}

void SaveAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css) {
    string filename;

    cout << "Введите имя файла для сохранения (без расширения): ";
    filename = GetName();

    SavePipesToFile(pipes, filename + "_pipes.txt");
    SaveCSToFile(css, filename + "_cs.txt");

    cout << "Все объекты успешно сохранены!" << endl;
}

void LoadAllObjects(unordered_map<int, Pipe>& pipes, unordered_map<int, CS>& css) {
    string filename;

    cout << "Введите имя файла для загрузки (без расширения): ";
    filename = GetName();

    LoadPipesFromFile(pipes, filename + "_pipes.txt");
    LoadCSFromFile(css, filename + "_cs.txt");

    cout << "Все объекты успешно загружены!" << endl;
}