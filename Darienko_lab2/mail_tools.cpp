#include "mail_tools.h"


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

// Функция для получения диаметра трубы с проверкой допустимых значений
int GetPipeDiameter() {
    while (true) {
        cout << "Выберите диаметр трубы:" << endl;
        cout << "1. 500 мм" << endl;
        cout << "2. 700 мм" << endl;
        cout << "3. 1000 мм" << endl;
        cout << "4. 1400 мм" << endl;
        cout << "Введите номер варианта (1-4): ";

        int choice = GetNumber(1, 4);

        switch (choice) {
        case 1:
            return 500;
        case 2:
            return 700;
        case 3:
            return 1000;
        case 4:
            return 1400;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите вариант от 1 до 4." << endl;
        }
    }
}

void WaitForAnyKey() {
    cout << "Нажмите Enter для продолжения..." << endl;
    cin.ignore();
    cin.get();
}


// Функция для проверки допустимого диаметра (можно вообще удалить, но пусть будет для вида:))
bool IsValidDiameter(int diameter) {
    return diameter == 500 || diameter == 700 || diameter == 1000 || diameter == 1400;
}
