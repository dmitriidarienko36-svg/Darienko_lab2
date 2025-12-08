#include "tools.h"
#include <iostream>
#include <algorithm>
#include <queue>
#include <limits>
#include <set>
#include <stack>
using namespace std;

// Константы для производительности труб (миллионов м³/сутки)
const unordered_map<int, double> PIPE_AVERAGE_CAPACITIES = {
    {530, 5.0},
    {720, 12.0},
    {1020, 30.0},
    {1220, 55.0},
    {1420, 95.0}
};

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

// Функция для проверки допустимого диаметра
bool IsValidDiameter(int diameter) {
    return PIPE_AVERAGE_CAPACITIES.find(diameter) != PIPE_AVERAGE_CAPACITIES.end();
}

// Функция для получения диаметра трубы с проверкой допустимых значений
int GetPipeDiameter() {
    while (true) {
        cout << "Выберите диаметр трубы:" << endl;
        int option = 1;

        // Динамически генерируем меню из доступных диаметров
        for (const auto& diameter : PIPE_AVERAGE_CAPACITIES) {
            cout << option << ". " << diameter.first << " мм ("
                << diameter.second << " млн м^3/сут)" << endl;
            option++;
        }

        cout << "Введите номер варианта (1-" << PIPE_AVERAGE_CAPACITIES.size() << "): ";

        int choice = GetNumber(1, (int)PIPE_AVERAGE_CAPACITIES.size());

        // Преобразуем выбор в диаметр
        auto it = PIPE_AVERAGE_CAPACITIES.begin(); //получаем иттератор на начало
        advance(it, choice - 1); // Переходим к выбранному элементу сдвигая итератор
        return it->first; // возвращаем диаметр выбранного элемента
    }
}

void WaitForAnyKey() {
    cout << "Нажмите Enter для продолжения..." << endl;
    cin.ignore();
    cin.get();
}

void tools::ShowAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css) {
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


// Функция для проверки существования соединения между двумя КС
bool tools::ConnectionExists(const unordered_map<int, Connection>& connections, int cs1Id, int cs2Id) {
    for (const auto& pair : connections) {
        const Connection& conn = pair.second;
        // Проверяем в обоих направлениях (cs1->cs2 и cs2->cs1)
        if ((conn.getCsInId() == cs1Id && conn.getCsOutId() == cs2Id) ||
            (conn.getCsInId() == cs2Id && conn.getCsOutId() == cs1Id)) {
            return true;
        }
    }
    return false;
}

// Функция для создания соединения с проверками
void tools::CreateConnection(unordered_map<int, Connection>& connections,
    unordered_map<int, CS>& css,
    unordered_map<int, Pipe>& pipes) {

    cout << "\n=== СОЗДАНИЕ СОЕДИНЕНИЯ ===" << endl;

    // Проверяем, есть ли доступные КС
    if (css.empty() || css.size() < 2) {
        cout << "Для создания соединения необходимо как минимум 2 КС!" << endl;
        return;
    }

    // Выбор КС входа
    cout << "Доступные КС:" << endl;
    for (const auto& pair : css) {
        cout << "ID: " << pair.first << " - " << pair.second.getName() << endl;
    }

    cout << "Введите ID КС входа: ";
    int csInId = GetNumber(1);
    if (css.find(csInId) == css.end()) {
        cout << "КС с ID " << csInId << " не существует!" << endl;
        return;
    }

    // Выбор КС выхода
    cout << "Введите ID КС выхода: ";
    int csOutId = GetNumber(1);
    if (css.find(csOutId) == css.end()) {
        cout << "КС с ID " << csOutId << " не существует!" << endl;
        return;
    }

    // Проверка на петлю (соединение КС с самой собой)
    if (csInId == csOutId) {
        cout << "Ошибка: Нельзя создавать петли! КС не может быть соединена сама с собой." << endl;
        return;
    }

    // Проверка на существующее соединение между этими КС
    if (ConnectionExists(connections, csInId, csOutId)) {
        cout << "Ошибка: Соединение между КС " << csInId << " и КС " << csOutId << " уже существует!" << endl;
        cout << "Между двумя КС может быть только одно соединение." << endl;
        return;
    }

    // Выбор диаметра трубы с помощью новой функции
    int diameter = GetPipeDiameter();

    // Поиск свободной трубы подходящего диаметра
    int selectedPipeId = -1;

    // Ищем свободную трубу
    for (const auto& pair : pipes) {
        const Pipe& pipe = pair.second;
        if (pipe.getDiameter() == diameter && !pipe.isConnected() && !pipe.isInRepair()) {
            selectedPipeId = pipe.getId();
            break;
        }
    }

    if (selectedPipeId != -1) {
        cout << "Найдена свободная труба подходящего диаметра:" << endl;
        auto pipeIt = pipes.find(selectedPipeId);
        if (pipeIt != pipes.end()) {
            cout << "ID: " << selectedPipeId << " - " << pipeIt->second.getName()
                << " (длина: " << pipeIt->second.getLength() << ")" << endl;
        }

        cout << "Использовать существующую трубу? (1 - да, 0 - создать новую): ";
        int useExisting = GetNumber(0, 1);

        if (useExisting != 1) {
            selectedPipeId = -1;
        }
    }
    else {
        // Если не найдено подходящих труб, предлагаем создать новую
        cout << "Свободных труб диаметром " << diameter << " мм не найдено." << endl;
        cout << "Создать новую трубу? (1 - да, 0 - нет): ";
        int createNew = GetNumber(0, 1);

        if (createNew != 1) {
            cout << "Создание соединения отменено." << endl;
            return;
        }
    }

    // Если не выбрана существующая труба, создаем новую
    if (selectedPipeId == -1) {
        cout << "Создание новой трубы..." << endl;

        // Создаем новую трубу через конструктор и устанавливаем параметры
        Pipe newPipe;

        // Устанавливаем параметры через отдельные запросы
        cout << "ID новой трубы: " << newPipe.getId() << endl;
        cout << "Введите название трубы:" << endl;
        string name = GetName();

        cout << "Введите длину трубы:" << endl;
        double length = GetNumber(0.01);

        cout << "Труба в ремонте? (1 - да, 0 - нет):" << endl;
        bool inRepair = GetNumber(0, 1);

        // Создаем трубу с нужными параметрами через конструктор
        Pipe customPipe(newPipe.getId(), name, length, diameter, inRepair);
        customPipe.setConnectionId(-1); // Гарантируем, что не соединена

        selectedPipeId = customPipe.getId();
        pipes.insert({ selectedPipeId, customPipe });
        cout << "Новая труба создана с ID: " << selectedPipeId << " (диаметр: " << diameter << " мм)" << endl;
    }

    // Повторная проверка трубы перед созданием соединения
    auto pipeIt = pipes.find(selectedPipeId);
    if (pipeIt == pipes.end()) {
        cout << "Ошибка: труба не найдена!" << endl;
        return;
    }

    // Проверяем, что диаметр трубы соответствует требуемому
    if (pipeIt->second.getDiameter() != diameter) {
        cout << "Ошибка: диаметр трубы (" << pipeIt->second.getDiameter()
            << " мм) не соответствует требуемому (" << diameter << " мм)!" << endl;
        return;
    }

    // Проверяем, не участвует ли труба уже в соединении
    if (pipeIt->second.isConnected()) {
        cout << "Ошибка: труба уже участвует в соединении!" << endl;
        return;
    }

    // Проверяем, не в ремонте ли труба
    if (pipeIt->second.isInRepair()) {
        cout << "Труба в ремонте и не может быть использована!" << endl;
        return;
    }

    // Создаем соединение
    Connection newConn;
    newConn = Connection(newConn.getId(), csInId, csOutId, selectedPipeId);

    // Обновляем связи
    connections.insert({ newConn.getId(), newConn });

    // Обновляем трубу
    pipeIt->second.setConnectionId(newConn.getId());

    // Обновляем КС
    css[csInId].addConnection(newConn.getId());
    css[csOutId].addConnection(newConn.getId());

    cout << "Соединение успешно создано! ID соединения: " << newConn.getId() << endl;
    cout << "КС входа: " << csInId << ", КС выхода: " << csOutId
        << ", Труба: " << selectedPipeId << " (диаметр: " << diameter << " мм)" << endl;
}

// Функция для удаления соединения
void tools::DeleteConnection(unordered_map<int, Connection>& connections,
    unordered_map<int, CS>& css,
    unordered_map<int, Pipe>& pipes,
    int connId) {

    auto connIt = connections.find(connId);
    if (connIt == connections.end()) {
        cout << "Соединение с ID " << connId << " не существует!" << endl;
        return;
    }

    Connection& conn = connIt->second;

    cout << "Вы уверены, что хотите удалить соединение ID " << connId << "? (1 - да, 0 - нет): ";
    int confirm = GetNumber(0, 1);
    if (confirm != 1) {
        return;
    }

    // Освобождаем трубу
    auto pipeIt = pipes.find(conn.getPipeId());
    if (pipeIt != pipes.end()) {
        pipeIt->second.disconnect();
    }

    // Удаляем соединения из КС
    auto csInIt = css.find(conn.getCsInId());
    if (csInIt != css.end()) {
        csInIt->second.removeConnection(connId);
    }

    auto csOutIt = css.find(conn.getCsOutId());
    if (csOutIt != css.end()) {
        csOutIt->second.removeConnection(connId);
    }

    // Удаляем соединение
    connections.erase(connIt);
    cout << "Соединение удалено!" << endl;
}

// Функция для удаления всех соединений, связанных с КС
void tools::DeleteConnectionsByCS(unordered_map<int, Connection>& connections,
    unordered_map<int, CS>& css,
    unordered_map<int, Pipe>& pipes,
    int csId) {

    vector<int> connectionsToDelete;

    // Находим все соединения, связанные с этой КС
    for (const auto& pair : connections) {
        const Connection& conn = pair.second;
        if (conn.getCsInId() == csId || conn.getCsOutId() == csId) {
            connectionsToDelete.push_back(conn.getId());
        }
    }

    // Удаляем найденные соединения
    for (int connId : connectionsToDelete) {
        DeleteConnection(connections, css, pipes, connId);
    }
}

// Функция для удаления всех соединений, связанных с трубой
void tools::DeleteConnectionsByPipe(unordered_map<int, Connection>& connections,
    unordered_map<int, CS>& css,
    unordered_map<int, Pipe>& pipes,
    int pipeId) {

    vector<int> connectionsToDelete;

    // Находим все соединения, связанные с этой трубой
    for (const auto& pair : connections) {
        const Connection& conn = pair.second;
        if (conn.getPipeId() == pipeId) {
            connectionsToDelete.push_back(conn.getId());
        }
    }

    // Удаляем найденные соединения
    for (int connId : connectionsToDelete) {
        DeleteConnection(connections, css, pipes, connId);
    }
}

// Функция для отображения всех соединений
void tools::ShowAllConnections(const unordered_map<int, Connection>& connections,
    const unordered_map<int, CS>& css,
    const unordered_map<int, Pipe>& pipes) {

    cout << "\n=== ВСЕ СОЕДИНЕНИЯ ===" << endl;

    if (connections.empty()) {
        cout << "Нет созданных соединений." << endl;
        return;
    }

    for (const auto& pair : connections) {
        const Connection& conn = pair.second;
        cout << conn;

        // Дополнительная информация о связанных объектах
        auto csInIt = css.find(conn.getCsInId());
        auto csOutIt = css.find(conn.getCsOutId());
        auto pipeIt = pipes.find(conn.getPipeId());

        if (csInIt != css.end()) {
            cout << "  КС входа: " << csInIt->second.getName() << " (ID: " << conn.getCsInId() << ")" << endl;
        }
        if (csOutIt != css.end()) {
            cout << "  КС выхода: " << csOutIt->second.getName() << " (ID: " << conn.getCsOutId() << ")" << endl;
        }
        if (pipeIt != pipes.end()) {
            cout << "  Труба: " << pipeIt->second.getName() << " (ID: " << conn.getPipeId()
                << ", диаметр: " << pipeIt->second.getDiameter() << ")" << endl;
        }
        cout << endl;
    }

    cout << "Всего соединений: " << connections.size() << endl;
}

// Функция для удаления КС с учетом соединений
void tools::DeleteCSWithConnections(unordered_map<int, CS>& css,
    unordered_map<int, Connection>& connections,
    unordered_map<int, Pipe>& pipes,
    int csId) {

    auto it = css.find(csId);
    if (it == css.end()) {
        cout << "КС с ID " << csId << " не существует!" << endl;
        return;
    }

    const CS& cs = it->second;

    if (cs.isConnected()) {
        cout << "Предупреждение! КС участвует в " << cs.getConnectionIds().size()
            << " соединениях. Удаление приведет к разрыву всех соединений." << endl;

        cout << "Продолжить удаление? (1 - да, 0 - нет): ";
        int confirm = GetNumber(0, 1);
        if (confirm != 1) {
            cout << "Удаление отменено." << endl;
            return;
        }

        // Удаляем все соединения, связанные с этой КС
        DeleteConnectionsByCS(connections, css, pipes, csId);
    }

    cout << "Вы уверены, что хотите удалить КС '" << cs.getName() << "'? (1 - да, 0 - нет): ";
    int finalConfirm = GetNumber(0, 1);
    if (finalConfirm == 1) {
        css.erase(it);
        cout << "КС удалена!" << endl;
    }
}

// Функция для удаления труб с учетом соединений
void tools::DeletePipesWithConnections(unordered_map<int, Pipe>& pipes,
    const vector<int>& pipeIds,
    unordered_map<int, Connection>& connections,
    unordered_map<int, CS>& css) {

    if (pipeIds.empty()) return;

    // Проверяем, есть ли соединенные трубы
    vector<int> connectedPipes;
    for (int id : pipeIds) {
        auto it = pipes.find(id);
        if (it != pipes.end() && it->second.isConnected()) {
            connectedPipes.push_back(id);
        }
    }

    if (!connectedPipes.empty()) {
        cout << "Предупреждение! Следующие трубы участвуют в соединениях: ";
        for (int id : connectedPipes) cout << id << " ";
        cout << "\nУдаление приведет к разрыву соединений. Продолжить? (1 - да, 0 - нет): ";
        int confirm = GetNumber(0, 1);
        if (confirm != 1) {
            cout << "Удаление отменено." << endl;
            return;
        }

        // Удаляем соединения, связанные с этими трубами
        for (int pipeId : connectedPipes) {
            DeleteConnectionsByPipe(connections, css, pipes, pipeId);
        }
    }

    cout << "Вы уверены, что хотите удалить выбранные трубы? (1 - да, 0 - нет): ";
    int confirm = GetNumber(0, 1);

    if (confirm == 1) {
        int deletedCount = 0;
        for (int id : pipeIds) {
            auto it = pipes.find(id);
            if (it != pipes.end()) {
                pipes.erase(it);
                deletedCount++;
            }
        }
        cout << "Удалено труб: " << deletedCount << endl;

        // Показываем обновленное состояние
        cout << "\nОставшееся количество труб: " << pipes.size() << endl;
        cout << "Оставшееся количество соединений: " << connections.size() << endl;
    }
}

vector<int> tools::SelectPipeIds(const vector<int>& availableIds) {
    vector<int> selectedIds;
    cout << "\nДоступные ID труб: ";
    for (int id : availableIds) cout << id << " ";
    cout << endl;

    cout << "Вводите ID труб по одному (0 - завершить выбор):" << endl;
    while (true) {
        cout << "Введите ID: ";
        int id = GetNumber(0);
        if (id == 0) break;

        if (find(availableIds.begin(), availableIds.end(), id) == availableIds.end()) {
            cout << "Труба с ID " << id << " не найдена!" << endl;
            continue;
        }

        if (find(selectedIds.begin(), selectedIds.end(), id) != selectedIds.end()) {
            cout << "Труба с ID " << id << " уже выбрана!" << endl;
            continue;
        }

        selectedIds.push_back(id);
        cout << "Труба " << id << " добавлена к выбору." << endl;
    }

    if (!selectedIds.empty()) {
        cout << "\nВыбранные ID труб: ";
        for (int id : selectedIds) cout << id << " ";
        cout << endl << "Всего выбрано труб: " << selectedIds.size() << endl;
    }
    else {
        cout << "Не выбрано ни одной трубы!" << endl;
    }
    return selectedIds;
}

// Функция редактирования труб с учетом соединений
void tools::EditFoundPipesWithConnections(unordered_map<int, Pipe>& pipes,
    const vector<int>& foundIds,
    unordered_map<int, Connection>& connections,
    unordered_map<int, CS>& css) {

    if (foundIds.empty()) {
        cout << "Нет труб для редактирования!" << endl;
        return;
    }

    cout << "\n=== НАЙДЕННЫЕ ТРУБЫ ===" << endl;
    for (int id : foundIds) {
        auto it = pipes.find(id);
        if (it != pipes.end()) {
            cout << it->second;
        }
    }

    // Используем улучшенную функцию обработки
    ProcessPipeActionWithConnections(pipes, foundIds, connections, css);
}

// Функция редактирования КС с учетом соединений
void tools::EditFoundCSWithConnections(unordered_map<int, CS>& css,
    const vector<int>& foundIds,
    unordered_map<int, Connection>& connections,
    unordered_map<int, Pipe>& pipes) {

    if (foundIds.empty()) {
        cout << "Нет КС для редактирования!" << endl;
        return;
    }

    // Показываем найденные КС
    cout << "\n=== НАЙДЕННЫЕ КС ===" << endl;
    for (int id : foundIds) {
        auto it = css.find(id);
        if (it != css.end()) {
            cout << it->second;
        }
    }

    // Выбор конкретной КС для редактирования
    cout << "\nВведите ID КС для редактирования: ";
    int editId = GetNumber(1);

    // Проверяем, что ID есть в найденных
    if (find(foundIds.begin(), foundIds.end(), editId) == foundIds.end()) {
        cout << "КС с ID " << editId << " не найдена в результатах поиска!" << endl;
        return;
    }

    // Меню действий для выбранной КС
    int choice;
    do {
        auto it = css.find(editId);
        if (it == css.end()) {
            cout << "КС с ID " << editId << " не существует!" << endl;
            return;
        }

        CS& cs = it->second;

        cout << "\n=== РЕДАКТИРОВАНИЕ КС ===" << endl;
        cout << cs;
        cout << "\nВыберите действие:" << endl;
        cout << "1. Изменить количество рабочих цехов" << endl;
        cout << "2. Удалить КС" << endl;
        cout << "3. Вернуться в главное меню" << endl;
        cout << "Введите выбор: ";

        choice = GetNumber(1, 3);

        switch (choice) {
        case 1:
            ChangeCSInWork(css, editId);
            break;
        case 2:
            DeleteCSWithConnections(css, connections, pipes, editId);
            // После удаления выходим из меню
            return;
        case 3:
            cout << "Возврат в главное меню..." << endl;
            break;
        }
    } while (choice != 3);
}

// Функция обработки действий с трубами с учетом соединений
void tools::ProcessPipeActionWithConnections(unordered_map<int, Pipe>& pipes,
    const vector<int>& selectedIds,
    unordered_map<int, Connection>& connections,
    unordered_map<int, CS>& css) {
    if (selectedIds.empty()) {
        cout << "Не выбрано ни одной трубы!" << endl;
        return;
    }

    cout << "\nВыбрано труб: " << selectedIds.size() << endl;
    cout << "Выберите действие:" << endl;
    cout << "1. Изменить статус ремонта" << endl;
    cout << "2. Удалить выбранные трубы" << endl;
    cout << "3. Отмена" << endl;
    cout << "Введите выбор: ";

    int action = GetNumber(1, 3);

    switch (action) {
    case 1:
        ChangePipeRepairStatus(pipes, selectedIds);
        break;
    case 2:
        DeletePipesWithConnections(pipes, selectedIds, connections, css);
        break;
    case 3:
        cout << "Отмена действия..." << endl;
        break;
    }
}
void tools::ProcessPipeSelectionWithConnections(unordered_map<int, Pipe>& pipes,
    const vector<int>& foundIds,
    unordered_map<int, Connection>& connections,
    unordered_map<int, CS>& css) {

    if (foundIds.empty()) return;

    cout << "\nНайдено труб: " << foundIds.size() << endl;
    cout << "Выберите способ редактирования:" << endl;
    cout << "1. Редактировать все найденные трубы" << endl;
    cout << "2. Выбрать конкретные трубы" << endl;
    cout << "3. Вернуться в меню поиска" << endl;
    cout << "Введите выбор: ";

    int choice = GetNumber(1, 3);

    vector<int> selectedIds;

    switch (choice) {
    case 1:
        selectedIds = foundIds;
        break;
    case 2:
        selectedIds = SelectPipeIds(foundIds);
        break;
    case 3:
        cout << "Возврат в меню поиска..." << endl;
        return;
    }

    if (!selectedIds.empty()) {
        ProcessPipeActionWithConnections(pipes, selectedIds, connections, css);
    }
}

void tools::EditFoundPipes(unordered_map<int, Pipe>& pipes,
    const vector<int>& foundIds,
    unordered_map<int, Connection>& connections,
    unordered_map<int, CS>& css) {

    if (foundIds.empty()) {
        cout << "Нет труб для редактирования!" << endl;
        return;
    }

    cout << "\n=== НАЙДЕННЫЕ ТРУБЫ ===" << endl;
    for (int id : foundIds) {
        auto it = pipes.find(id);
        if (it != pipes.end()) {
            cout << it->second;
        }
    }

    ProcessPipeSelectionWithConnections(pipes, foundIds, connections, css);
}

void tools::SaveAllObjects(const unordered_map<int, Pipe>& pipes,
    const unordered_map<int, CS>& css,
    const unordered_map<int, Connection>& connections) {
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

    // Затем количество соединений
    file << connections.size() << endl;
    // Затем все соединения
    for (const auto& pair : connections) {
        file << pair.second;
    }

    file.close();
    cout << "Все объекты успешно сохранены в файл: " << filename + ".txt" << endl;
}

void tools::LoadAllObjects(unordered_map<int, Pipe>& pipes,
    unordered_map<int, CS>& css,
    unordered_map<int, Connection>& connections) {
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

    // Читаем количество соединений
    int connCount;
    if (!(file >> connCount) || connCount < 0) {
        cout << "Файл поврежден! Ошибка чтения количества соединений." << endl;
        return;
    }

    unordered_map<int, Connection> tempConnections;
    for (int i = 0; i < connCount; i++) {
        Connection conn;
        if (!(file >> conn)) {
            cout << "Ошибка чтения данных соединения!" << endl;
            return;
        }
        Connection::updateNextId(conn.getId() + 1);
        tempConnections.insert({ conn.getId(), conn });
    }

    pipes = tempPipes;
    css = tempCSS;
    connections = tempConnections;
    file.close();
    cout << "Все объекты успешно загружены из файла: " << filename + ".txt" << endl;
}

// Функция для построения матрицы смежности и вычисления полустепеней захода
void tools::BuildAdjacencyMatrix(const unordered_map<int, CS>& css,
    const unordered_map<int, Connection>& connections,
    vector<vector<int>>& graph,
    vector<int>& inDegree,
    unordered_map<int, int>& csIdToIndex,
    unordered_map<int, int>& indexToCsId) {

    // Шаг 1: Создаем mapping между ID КС и индексами от 0 до n-1
    int index = 0;
    for (const auto& pair : css) {
        int csId = pair.first;
        csIdToIndex[csId] = index;
        indexToCsId[index] = csId;
        index++;
    }

    int n =(int) css.size();

    // Инициализируем матрицу смежности и вектор полустепеней захода
    graph.assign(n, vector<int>());
    inDegree.assign(n, 0);

    // Шаг 2: Заполняем матрицу смежности на основе соединений
    for (const auto& pair : connections) {
        const Connection& conn = pair.second;
        int fromIndex = csIdToIndex[conn.getCsInId()];
        int toIndex = csIdToIndex[conn.getCsOutId()];

        // Добавляем ребро в граф
        graph[fromIndex].push_back(toIndex);

        // Увеличиваем полустепень захода для конечной вершины
        inDegree[toIndex]++;
    }
}

// Алгоритм Кана для топологической сортировки
vector<int> tools::KahnTopologicalSort(const vector<vector<int>>& graph,
    const vector<int>& inDegree,
    const unordered_map<int, int>& csIdToIndex,
    const unordered_map<int, int>& indexToCsId) {

    int n = (int )graph.size();
    vector<int> result;
    vector<int> tempInDegree = inDegree; // Рабочая копия

    // Очередь вершин с нулевой полустепенью захода
    queue<int> zeroInDegree;

    // Находим все вершины с нулевой полустепенью захода
    for (int i = 0; i < n; i++) {
        if (tempInDegree[i] == 0) {
            zeroInDegree.push(i);
        }
    }

    // Основной цикл алгоритма
    while (!zeroInDegree.empty()) {
        int current = zeroInDegree.front();
        zeroInDegree.pop();
        result.push_back(current);

        // Уменьшаем полустепени захода для всех соседей
        for (int neighbor : graph[current]) {
            tempInDegree[neighbor]--;
            if (tempInDegree[neighbor] == 0) {
                zeroInDegree.push(neighbor);
            }
        }
    }

    // Проверяем, есть ли циклы в графе
    if (result.size() != n) {
        // Если не все вершины попали в результат, значит есть цикл
        cout << "Обнаружен цикл в графе! Топологическая сортировка невозможна." << endl;
        return {};
    }

    return result;
}

// Основная функция топологической сортировки
void tools::TopologicalSort(const unordered_map<int, CS>& css,
    const unordered_map<int, Connection>& connections) {

    cout << "\n=== ТОПОЛОГИЧЕСКАЯ СОРТИРОВКА ===" << endl;

    // Проверяем, есть ли КС и соединения
    if (css.empty()) {
        cout << "Нет компрессорных станций для сортировки!" << endl;
        return;
    }

    if (connections.empty()) {
        cout << "Нет соединений! Граф пустой." << endl;
        return;
    }

    // Структуры для построения графа
    vector<vector<int>> graph;
    vector<int> inDegree;
    unordered_map<int, int> csIdToIndex;  // ID КС -> индекс (0..n-1)
    unordered_map<int, int> indexToCsId;  // индекс -> ID КС

    // Строим матрицу смежности
    BuildAdjacencyMatrix(css, connections, graph, inDegree, csIdToIndex, indexToCsId);

    // Выполняем топологическую сортировку
    vector<int> sortedIndices = KahnTopologicalSort(graph, inDegree, csIdToIndex, indexToCsId);

    if (sortedIndices.empty()) {
        cout << "Топологическая сортировка не выполнена из-за наличия циклов." << endl;
        return;
    }

    // Выводим результат
    cout << "\nРезультат топологической сортировки:" << endl;
    cout << "=====================================" << endl;

    for (size_t i = 0; i < sortedIndices.size(); i++) {
        int csId = indexToCsId[sortedIndices[i]];
        auto it = css.find(csId);
        if (it != css.end()) {
            cout << (i + 1) << ". КС ID " << csId << " - " << it->second.getName() << endl;
        }
    }

    // Дополнительная информация о графе
    cout << "\nИнформация о графе:" << endl;
    cout << "Количество вершин (КС): " << css.size() << endl;
    cout << "Количество рёбер (соединений): " << connections.size() << endl;

    // Подсчитываем источники и стоки
    int sources = 0, sinks = 0;
    for (int i = 0; i < inDegree.size(); i++) {
        if (inDegree[i] == 0) sources++;
        if (graph[i].empty()) sinks++;
    }

    cout << "Источники (вершины без входящих рёбер): " << sources << endl;
    cout << "Стоки (вершины без исходящих рёбер): " << sinks << endl;
}

double tools::GetPipeCapacity(const Pipe& pipe) {
    if (pipe.isInRepair()) {
        return 0.0; // Если труба в ремонте, производительность = 0
    }

    auto it = PIPE_AVERAGE_CAPACITIES.find(pipe.getDiameter());
    if (it != PIPE_AVERAGE_CAPACITIES.end()) {
        return it->second;
    }
    return 0.0; // Для неизвестных диаметров
}

// Функция для получения веса трубы (для кратчайшего пути)
double tools::GetPipeWeight(const Pipe& pipe) {
    if (pipe.isInRepair()) {
        return numeric_limits<double>::infinity(); // Труба в ремонте - бесконечный вес
    }
    return pipe.getLength(); // Вес = длина трубы
}

// Функция для получения допустимых диаметров
void ShowAvailableDiameters() {
    cout << "Доступные диаметры труб и их производительность:" << endl;
    cout << "================================================" << endl;
    for (const auto& diameter : PIPE_AVERAGE_CAPACITIES) {
        cout << "- " << diameter.first << " мм: "
            << diameter.second << " млн м^3/сут" << endl;
    }
    cout << endl;
}

// Функция для расчета максимального потока (алгоритм Эдмондса-Карпа)
void tools::CalculateMaxFlow(const unordered_map<int, CS>& css,
    const unordered_map<int, Connection>& connections,
    const unordered_map<int, Pipe>& pipes) {

    cout << "\n=== РАСЧЕТ МАКСИМАЛЬНОГО ПОТОКА ===" << endl;

    // Проверка наличия КС и соединений
    if (css.size() < 2) {
        cout << "Для расчета потока нужно минимум 2 КС!" << endl;
        return;
    }

    if (connections.empty()) {
        cout << "Нет соединений для расчета потока!" << endl;
        return;
    }

    // Показываем все доступные КС
    cout << "Доступные КС:" << endl;
    for (const auto& pair : css) {
        cout << "ID: " << pair.first << " - " << pair.second.getName() << endl;
    }

    // Выбор источника (начальной КС)
    cout << "\nВведите ID КС-источника: ";
    int sourceId = GetNumber(1);
    if (css.find(sourceId) == css.end()) {
        cout << "КС с ID " << sourceId << " не существует!" << endl;
        return;
    }

    // Выбор стока (конечной КС)
    cout << "Введите ID КС-стока: ";
    int sinkId = GetNumber(1);
    if (css.find(sinkId) == css.end()) {
        cout << "КС с ID " << sinkId << " не существует!" << endl;
        return;
    }

    if (sourceId == sinkId) {
        cout << "Источник и сток не могут быть одинаковыми!" << endl;
        return;
    }

    // Построение графа
    unordered_map<int, int> csIdToIndex;
    unordered_map<int, int> indexToCsId;
    vector<vector<double>> capacity;
    vector<vector<double>> flow;

    // Сопоставляем ID КС индексам
    int index = 0;
    for (const auto& pair : css) {
        csIdToIndex[pair.first] = index;
        indexToCsId[index] = pair.first;
        index++;
    }

    int n = (int)css.size();
    capacity.assign(n, vector<double>(n, 0.0));
    flow.assign(n, vector<double>(n, 0.0));

    // Заполняем матрицу пропускных способностей
    for (const auto& pair : connections) {
        const Connection& conn = pair.second;
        int fromIndex = csIdToIndex[conn.getCsInId()];
        int toIndex = csIdToIndex[conn.getCsOutId()];

        // Находим трубу для этого соединения
        auto pipeIt = pipes.find(conn.getPipeId());
        if (pipeIt != pipes.end()) {
            double pipeCapacity = GetPipeCapacity(pipeIt->second);
            capacity[fromIndex][toIndex] = pipeCapacity;
        }
    }

    // Алгоритм Эдмондса-Карпа для поиска максимального потока
    double maxFlow = 0.0;
    int sourceIndex = csIdToIndex[sourceId];
    int sinkIndex = csIdToIndex[sinkId];

    while (true) {
        // Поиск увеличивающего пути через BFS
        vector<int> parent(n, -1);
        queue<int> q;
        q.push(sourceIndex);
        parent[sourceIndex] = sourceIndex;

        while (!q.empty() && parent[sinkIndex] == -1) {
            int u = q.front();
            q.pop();

            for (int v = 0; v < n; v++) {
                if (parent[v] == -1 && capacity[u][v] - flow[u][v] > 0.001) {
                    parent[v] = u;
                    q.push(v);
                }
            }
        }

        // Если путь не найден, выходим
        if (parent[sinkIndex] == -1) break;

        // Находим минимальную остаточную пропускную способность
        double pathFlow = numeric_limits<double>::infinity();
        for (int v = sinkIndex; v != sourceIndex; v = parent[v]) {
            int u = parent[v];
            pathFlow = min(pathFlow, capacity[u][v] - flow[u][v]);
        }

        // Обновляем поток вдоль пути
        for (int v = sinkIndex; v != sourceIndex; v = parent[v]) {
            int u = parent[v];
            flow[u][v] += pathFlow;
            flow[v][u] -= pathFlow; // Для обратных ребер
        }

        maxFlow += pathFlow;
    }

    // Вывод результатов
    cout << "\n=== РЕЗУЛЬТАТЫ РАСЧЕТА ===" << endl;
    cout << "Источник: КС ID " << sourceId << " (" << css.find(sourceId)->second.getName() << ")" << endl;
    cout << "Сток: КС ID " << sinkId << " (" << css.find(sinkId)->second.getName() << ")" << endl;
    cout << "Максимальный поток: " << maxFlow << " млн м^3/сут" << endl;
}

// Функция для нахождения кратчайшего пути (алгоритм Дейкстры)
void tools::FindShortestPath(const unordered_map<int, CS>& css,
    const unordered_map<int, Connection>& connections,
    const unordered_map<int, Pipe>& pipes) {

    cout << "\n=== ПОИСК КРАТЧАЙШЕГО ПУТИ ===" << endl;

    // Проверка наличия КС и соединений
    if (css.size() < 2) {
        cout << "Для поиска пути нужно минимум 2 КС!" << endl;
        return;
    }

    if (connections.empty()) {
        cout << "Нет соединений для поиска пути!" << endl;
        return;
    }

    // Показываем все доступные КС
    cout << "Доступные КС:" << endl;
    for (const auto& pair : css) {
        cout << "ID: " << pair.first << " - " << pair.second.getName() << endl;
    }

    // Выбор начальной КС
    cout << "\nВведите ID начальной КС: ";
    int startId = GetNumber(1);
    if (css.find(startId) == css.end()) {
        cout << "КС с ID " << startId << " не существует!" << endl;
        return;
    }

    // Выбор конечной КС
    cout << "Введите ID конечной КС: ";
    int endId = GetNumber(1);
    if (css.find(endId) == css.end()) {
        cout << "КС с ID " << endId << " не существует!" << endl;
        return;
    }

    if (startId == endId) {
        cout << "Начальная и конечная КС не могут быть одинаковыми!" << endl;
        return;
    }

    // Построение графа
    unordered_map<int, int> csIdToIndex;
    unordered_map<int, int> indexToCsId;
    vector<vector<pair<int, double>>> graph; // список смежности: [сосед, вес]

    // Сопоставляем ID КС индексам
    int index = 0;
    for (const auto& pair : css) {
        csIdToIndex[pair.first] = index;
        indexToCsId[index] = pair.first;
        index++;
    }

    int n = (int)css.size();
    graph.resize(n);

    // Заполняем граф
    for (const auto& pair : connections) {
        const Connection& conn = pair.second;
        int fromIndex = csIdToIndex[conn.getCsInId()];
        int toIndex = csIdToIndex[conn.getCsOutId()];

        // Находим трубу для этого соединения
        auto pipeIt = pipes.find(conn.getPipeId());
        if (pipeIt != pipes.end()) {
            double weight = GetPipeWeight(pipeIt->second);

            // Добавляем ребро
            graph[fromIndex].push_back({ toIndex, weight });
        }
    }

    // Алгоритм Дейкстры
    int startIndex = csIdToIndex[startId];
    int endIndex = csIdToIndex[endId];

    vector<double> dist(n, numeric_limits<double>::infinity());
    vector<int> parent(n, -1);
    set<pair<double, int>> pq; // приоритетная очередь

    dist[startIndex] = 0.0;
    pq.insert({ 0.0, startIndex });

    while (!pq.empty()) {
        int u = pq.begin()->second;
        pq.erase(pq.begin());

        if (u == endIndex) break;

        for (const auto& neighbor : graph[u]) {
            int v = neighbor.first;
            double weight = neighbor.second;

            if (dist[v] > dist[u] + weight) {
                pq.erase({ dist[v], v });
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.insert({ dist[v], v });
            }
        }
    }

    // Проверка наличия пути
    if (dist[endIndex] == numeric_limits<double>::infinity()) {
        cout << "\nПуть между КС " << startId << " и КС " << endId << " не существует!" << endl;
        return;
    }

    // Восстановление пути
    vector<int> path;
    for (int v = endIndex; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    // Вывод результатов
    cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===" << endl;
    cout << "Начальная КС: ID " << startId << " (" << css.find(startId)->second.getName() << ")" << endl;
    cout << "Конечная КС: ID " << endId << " (" << css.find(endId)->second.getName() << ")" << endl;
    cout << "Длина кратчайшего пути: " << dist[endIndex] << " единиц" << endl;
    cout << "Количество КС на маршруте: " << path.size() << endl;
}