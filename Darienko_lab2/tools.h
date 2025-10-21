#pragma once
#include <iostream>
#include <string>
#include <unordered_map>

// Forward declarations чтобы избежать циклических включений
class Pipe;
class CS;

using namespace std;

// ќбъ€влени€ шаблонных функций
template <typename N>
N GetNumber(const N left_border = 0, const N right_border = 100000);

// ќбъ€влени€ функций
string GetName();
void ShowAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css);
void SaveAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css);
void LoadAllObjects(unordered_map<int, Pipe>& pipes, unordered_map<int, CS>& css);