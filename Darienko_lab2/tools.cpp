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

    ofstream file(filename + ".txt");
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    // Сначала записываем количество труб
    file << pipes.size() << endl;
    // Затем все трубы
    for (const auto& pair : pipes) {
        file << pair.second;
    }

    // Затем количество КС
    file << css.size() << endl;
    // Затем все КС
    for (const auto& pair : css) {
        file << pair.second;
    }

    file.close();
    cout << "Все объекты успешно сохранены в файл: " << filename + ".txt" << endl;
}

void LoadAllObjects(unordered_map<int, Pipe>& pipes, unordered_map<int, CS>& css) {
    string filename;

    cout << "Введите имя файла для загрузки (без расширения): ";
    filename = GetName();

    ifstream file(filename + ".txt");
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }

    // Читаем количество труб
    int pipeCount;
    if (!(file >> pipeCount) || pipeCount < 0) {
        cout << "Файл поврежден! Ошибка чтения количества труб." << endl;
        return;
    }

    unordered_map<int, Pipe> tempPipes;
    for (int i = 0; i < pipeCount; i++) {
        Pipe pipe;
        if (!(file >> pipe)) {
            cout << "Ошибка чтения данных трубы!" << endl;
            return;
        }
        Pipe::updateNextId(pipe.getId() + 1);
        tempPipes.insert({ pipe.getId(), pipe });
    }

    // Читаем количество КС
    int csCount;
    if (!(file >> csCount) || csCount < 0) {
        cout << "Файл поврежден! Ошибка чтения количества КС." << endl;
        return;
    }

    unordered_map<int, CS> tempCSS;
    for (int i = 0; i < csCount; i++) {
        CS cs;
        if (!(file >> cs)) {
            cout << "Ошибка чтения данных КС!" << endl;
            return;
        }
        CS::updateNextId(cs.getId() + 1);
        tempCSS.insert({ cs.getId(), cs });
    }

    pipes = tempPipes;
    css = tempCSS;
    file.close();
    cout << "Все объекты успешно загружены из файла: " << filename + ".txt" << endl;
}