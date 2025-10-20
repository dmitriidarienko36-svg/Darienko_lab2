#include "tools.h"

#include <iostream>
#include <string>

using namespace std;

string GetName()
{
    string name;
    while (true)
    {
        cin.ignore(1000, '\n');
        getline(cin, name);
        if (!name.empty())
        {
            return name;
        }
        else
        {
            cout << "Invalid input. Please input a valid name." << endl;
        }
    }
    return string();
}
