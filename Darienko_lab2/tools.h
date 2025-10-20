#pragma once

#include <iostream>
#include <string>

using namespace std;

class tools
{
};

template <typename N>
N GetNumber(const N left_border = 0, const N right_border = 100000)
{
    N value;
    while (true)
    {
        cin >> value;
        if (cin.fail() || (x < left_border) || (x > right_border) || (cin.peek() != '\n')) {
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