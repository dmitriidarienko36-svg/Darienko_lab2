#include "tools.h"
#include "Pipe.h"
#include "CS.h"

using namespace std;

string GetName() {
    string name;
    while (true) {
        getline(cin, name);
        if (!name.empty()) {
            return name;
        }
        else {
            cout << "Неверный ввод. Пожалуйста, введите непустое название: ";
        }
    }
}

// Реализация шаблонной функции
template <typename N>
N GetNumber(const N left_border, const N right_border) {
    N value;
    while (true) {
        cin >> value;
        if (cin.fail() || (value < left_border) || (value > right_border) || (cin.peek() != '\n')) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Неверное значение! Попробуйте ещё раз:" << endl;
        }
        else {
            cin.ignore(10000, '\n');
            return value;
        }
    }
}

// Явные инстанциации для используемых типов
template int GetNumber<int>(int, int);
template double GetNumber<double>(double, double);
template float GetNumber<float>(float, float);

// Функция показа всех объектов
void ShowAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css) {
    cout << "\n=== ВСЕ ОБЪЕКТЫ ===" << endl;

    // Показываем трубы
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

    // Показываем КС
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

// Функция сохранения всех объектов
void SaveAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css) {
    string filename;

    cout << "Введите имя файла для сохранения (без расширения): ";
    filename = GetName();

    SavePipesToFile(pipes, filename + "_pipes.txt");
    SaveCSToFile(css, filename + "_cs.txt");

    cout << "Все объекты успешно сохранены!" << endl;
}

// Функция загрузки всех объектов
void LoadAllObjects(unordered_map<int, Pipe>& pipes, unordered_map<int, CS>& css) {
    string filename;

    cout << "Введите имя файла для загрузки (без расширения): ";
    filename = GetName();

    LoadPipesFromFile(pipes, filename + "_pipes.txt");
    LoadCSFromFile(css, filename + "_cs.txt");

    cout << "Все объекты успешно загружены!" << endl;
}