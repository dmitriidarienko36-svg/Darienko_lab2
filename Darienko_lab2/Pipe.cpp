#include "Pipe.h"
#include <iostream>
#include <unordered_map>
#include "tools.h"
#include "tools.cpp"
using namespace std;

int Pipe::nextId = 1;

Pipe::Pipe() : id(nextId++), length(0), diameter(0), status(true) {}

void Pipe::edit() {
    cout << "Текущий статус ремонта: " << (status ? "В ремонте" : "Не в ремонте") << endl;
    cout << "Изменить статус? (1 - да, 0 - нет): ";
    int choice;
    choice=GetNumber(0,1);
    if (choice == 1) {
        status = !status;
        cout << "Статус изменен на: " << (status ? "В ремонте" : "Не в ремонте") << endl;
    }
    cin.ignore(100000, '\n');
}


ostream& operator<<(ostream& out, const Pipe& truba)
{
    cout << endl;
    cout << "--------------" << endl;
    cout << "Id: " << truba.id << std::endl;
    cout << "Pipe: " << truba.name << std::endl;
    cout << "Pipe length: " << truba.length << std::endl;
    cout << "Pipe diameter: " << truba.diameter << std::endl;
    cout << "Pipe status: " << (truba.status ? "Да" : "Нет") << std::endl;
    return out;
}

ofstream& operator<<(ofstream& out, const Pipe& truba)
{
    out << truba.id << endl
        << truba.name << endl
        << truba.length << endl
        << truba.diameter << endl
        << truba.status << endl;
    return out;
}

istream& operator>>(istream& in, Pipe& truba)
{
    cout << "ID of the pipe: " << truba.id << endl;
    cout << "Input pipe's name:" << endl;
    truba.name = GetName();
    cout << "Input pipe's length:" << endl;
    truba.length = GetNumber(0.01);
    cout << "Input pipe's diameter:" << endl;
    truba.diameter = GetNumber(1);
    cout << "Input pipe's maintenance status (1 - in maintenance, 0 - not in maintenance):" << endl;
    truba.status = GetNumber(0, 1);
    return in;
}

ifstream& operator>>(ifstream& in, unordered_map<int, Pipe>& pipes)
{
    int count;
    if (((in >> count).fail()) || (in.peek() != '\n') || (count < 0))
    {
        in.clear();
        in.ignore(100000, '\n');
        cout << "File is invalid!" << endl;
        return in;
    }
    for (int i = 0; i < count; i++) {
        Pipe truba;
        if (((in >> truba.id).fail()) || (in.peek() != '\n') || (truba.id < 0))
        {
            in.clear();
            in.ignore(100000, '\n');
            cout << "File is invalid!" << endl;
            return in;
        }
        in.ignore(100000, '\n');
        getline(in, truba.name);
        if (((in >> truba.length).fail()) || (in.peek() != '\n') || (truba.length < 0))
        {
            in.clear();
            in.ignore(100000, '\n');
            cout << "File is invalid!" << endl;
            return in;
        }
        if (((in >> truba.diameter).fail()) || (in.peek() != '\n') || (truba.diameter < 0))
        {
            in.clear();
            in.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "File is invalid!" << endl;
            return in;
        }
        if (((in >> truba.status).fail()) || (in.peek() != '\n') || ((truba.status != 0) && (truba.status != 1)))
        {
            in.clear();
            in.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "File is invalid!" << endl;
            return in;
        }
        pipes.insert({ truba.id, truba });
    }
    return in;
}