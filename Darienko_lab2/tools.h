#pragma once
#include <iostream>
#include <string>
#include <unordered_map>
#include <fstream>
#include "Pipe.h"
#include "CS.h"
#include "Connection.h"
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;


class tools {
public:
    // Функции для работы с объектами
    void ShowAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css);
    void SaveAllObjects(const unordered_map<int, Pipe>& pipes,
        const unordered_map<int, CS>& css,
        const unordered_map<int, Connection>& connections);
    void LoadAllObjects(unordered_map<int, Pipe>& pipes,
        unordered_map<int, CS>& css,
        unordered_map<int, Connection>& connections);

    // Функции для работы с соединениями
    void CreateConnection(unordered_map<int, Connection>& connections,
        unordered_map<int, CS>& css,
        unordered_map<int, Pipe>& pipes);
    void DeleteConnection(unordered_map<int, Connection>& connections,
        unordered_map<int, CS>& css,
        unordered_map<int, Pipe>& pipes,
        int connId);
    void ShowAllConnections(const unordered_map<int, Connection>& connections,
        const unordered_map<int, CS>& css,
        const unordered_map<int, Pipe>& pipes);
    void DeleteConnectionsByCS(unordered_map<int, Connection>& connections,
        unordered_map<int, CS>& css,
        unordered_map<int, Pipe>& pipes,
        int csId);
    void DeleteConnectionsByPipe(unordered_map<int, Connection>& connections,
        unordered_map<int, CS>& css,
        unordered_map<int, Pipe>& pipes,
        int pipeId);

    // Функции для удаления с учетом соединений
    void DeleteCSWithConnections(unordered_map<int, CS>& css,
        unordered_map<int, Connection>& connections,
        unordered_map<int, Pipe>& pipes,
        int csId);
    void DeletePipesWithConnections(unordered_map<int, Pipe>& pipes,
        const vector<int>& pipeIds,
        unordered_map<int, Connection>& connections,
        unordered_map<int, CS>& css);

    // Функции редактирования с учетом соединений
    void EditFoundCSWithConnections(unordered_map<int, CS>& css,
        const vector<int>& foundIds,
        unordered_map<int, Connection>& connections,
        unordered_map<int, Pipe>& pipes);
    void ProcessPipeActionWithConnections(unordered_map<int, Pipe>& pipes,
        const vector<int>& selectedIds,
        unordered_map<int, Connection>& connections,
        unordered_map<int, CS>& css);
    bool ConnectionExists(const unordered_map<int, Connection>& connections, int cs1Id, int cs2Id);
    void EditFoundPipesWithConnections(unordered_map<int, Pipe>& pipes,
        const vector<int>& foundIds,
        unordered_map<int, Connection>& connections,
        unordered_map<int, CS>& css);
    void EditFoundPipes(unordered_map<int, Pipe>& pipes,
        const vector<int>& foundIds,
        unordered_map<int, Connection>& connections,
        unordered_map<int, CS>& css);

    void ProcessPipeSelectionWithConnections(unordered_map<int, Pipe>& pipes,
        const vector<int>& foundIds,
        unordered_map<int, Connection>& connections,
        unordered_map<int, CS>& css);
    vector<int> SelectPipeIds(const vector<int>& availableIds);

    // Функции для топологической сортировки
    void TopologicalSort(const unordered_map<int, CS>& css,
        const unordered_map<int, Connection>& connections);
    vector<int> KahnTopologicalSort(const vector<vector<int>>& graph,
        const vector<int>& inDegree,
        const unordered_map<int, int>& csIdToIndex,
        const unordered_map<int, int>& indexToCsId);
    void BuildAdjacencyMatrix(const unordered_map<int, CS>& css,
        const unordered_map<int, Connection>& connections,
        vector<vector<int>>& graph,
        vector<int>& inDegree,
        unordered_map<int, int>& csIdToIndex,
        unordered_map<int, int>& indexToCsId);
    void ChangeCSInWork(unordered_map<int, CS>& css, int csId);
    void ChangePipeRepairStatus(unordered_map<int, Pipe>& pipes, const vector<int>& pipeIds);
}