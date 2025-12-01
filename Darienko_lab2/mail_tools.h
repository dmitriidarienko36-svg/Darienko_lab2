#pragma once
#include <iostream>
#include <string>
using namespace std;


    // Функция логирования
    void LogInput(const string& input);

    // Шаблонная функция для получения числа
    template <typename N>
    N GetNumber(const N left_border = 0, const N right_border = 100000) {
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
                LogInput(to_string(value));
                return value;
            }
        }
    }

    // Функция для получения имени
    string GetName();

    // Функция для получения диаметра трубы
    int GetPipeDiameter();

    bool IsValidDiameter(int diameter);
    void WaitForAnyKey();

