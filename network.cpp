#include <climits>
#include <queue>
#include "network.hpp"
#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>

using namespace std;

int inputId(const map<int, Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Трубы не созданы\n";
        return 0;
    }
    for (const auto& item : pipes) {
        cout << "ID: " << item.first << " | " << item.second.getName() << "\n";
    }
    cout << "Введите ID (0 - назад): ";
    int id;
    while (inputInt(id, 0)) {
        if (id == 0 || pipes.count(id)) return id;
        cout << "Такого ID нет. Введите ID (0 - назад): ";
    }
    return 0;
}

int inputId(const map<int, CompressStation>& stations) {
    if (stations.empty()) {
        cout << "КС не созданы\n";
        return 0;
    }
    for (const auto& item : stations) {
        cout << "ID: " << item.first << " | " << item.second.getName() << "\n";
    }
    cout << "Введите ID (0 - назад): ";
    int id;
    while (inputInt(id, 0)) {
        if (id == 0 || stations.count(id)) return id;
        cout << "Такого ID нет. Введите ID (0 - назад): ";
    }
    return 0;
}

void showObjects(const map<int, Pipe>& pipes, const map<int, CompressStation>& stations, const map<int, Link>& links) {
    if (pipes.empty()) {
        cout << "Трубы не созданы\n";
    }
    for (const auto& item : pipes) {
        item.second.printPipe();
    }

    if (stations.empty()) {
        cout << "Компрессорные станции не созданы\n";
    }
    for (const auto& item : stations) {
        item.second.printCS();
    }
    if (links.empty())
        cout << "Соединений нет." << endl;
    else
        cout << "Соединения (id трубы: КС входа - КС выхода):" << endl;
    for (const auto& [pipeId, link] : links)
        cout << pipeId << ": " << link.idIn << " -> " << link.idOut << endl;
}

set<int> findPipes(const map<int, Pipe>& pipes) {
    set<int> found;
    if (pipes.empty()) {
        cout << "Трубы не созданы\n";
        return found;
    }

    cout << "1. По названию\n2. По признаку ремонта\n0. Назад\nВведите команду: ";
    int choice;
    if (!inputInt(choice, 0, 2) || choice == 0) {
        return found;
    }

    string name;
    int repairStatus = 0;
    if (choice == 1) {
        cout << "Введите название или его часть (с учётом регистра): ";
        if (!inputString(name)) {
            return found;
        }
    } else {
        cout << "Труба в ремонте? (1 - да, 0 - нет): ";
        if (!inputInt(repairStatus, 0, 1)) {
            return found;
        }
    }

    for (const auto& item : pipes) {
        const Pipe& pipe = item.second;
        if ((choice == 1 && pipe.getName().find(name) != string::npos) ||
            (choice == 2 && pipe.getRepairStatus() == repairStatus)) {
            found.insert(pipe.getId());
            pipe.printPipe();
        }
    }

    cout << "Найдено труб: " << found.size() << "\n";
    return found;
}

void findCS(const map<int, CompressStation>& stations) {
    if (stations.empty()) {
        cout << "Компрессорные станции не созданы\n";
        return;
    }

    cout << "1. По названию\n2. По проценту незадействованных цехов\n0. Назад\nВведите команду: ";
    int choice;
    if (!inputInt(choice, 0, 2) || choice == 0) {
        return;
    }

    string name;
    double minimum = 0;
    if (choice == 1) {
        cout << "Введите название или его часть (с учётом регистра): ";
        if (!inputString(name)) {
            return;
        }
    } else {
        cout << "Введите минимальный процент: ";
        if (!inputPercent(minimum)) {
            return;
        }
    }

    int count = 0;
    for (const auto& item : stations) {
        const CompressStation& station = item.second;
        double percent = station.getUnusedPercent();
        if ((choice == 1 && station.getName().find(name) != string::npos) ||
            (choice == 2 && percent >= minimum)) {
            station.printCS();
            count++;
        }
    }
    cout << "Найдено КС: " << count << "\n";
}

set<int> selectPipes(const set<int>& found) {
    cout << "1. Все найденные\n2. Выбрать по ID\n0. Назад\nВведите команду: ";
    int choice;
    if (!inputInt(choice, 0, 2) || choice == 0) {
        return {};
    }
    if (choice == 1) {
        return found;
    }

    set<int> selected;
    while (true) {
        cout << "Введите id трубы из найденных (0 - закончить): ";
        int id;
        if (!inputInt(id) || id == 0) break;
        if (!found.count(id))
            cout << "Этого id нет среди найденных\n";
        else if (selected.count(id))
            cout << "Этот id уже выбран\n";
        else
            selected.insert(id);
    }
    return selected;
}

void editPipes(map<int, Pipe>& pipes, map<int, Link>& links) {
    set<int> found = findPipes(pipes);
    if (found.empty()) {
        return;
    }
    set<int> selected = selectPipes(found);
    if (selected.empty()) {
        return;
    }

    cout << "1. Установить: в ремонте\n"
         << "2. Установить: не в ремонте\n"
         << "3. Удалить\n"
         << "0. Назад\nВведите команду: ";
    int choice;
    if (!inputInt(choice, 0, 3) || choice == 0) {
        return;
    }

    int processed = 0;
    for (int id : selected) {
        if (choice == 3) {
            if (!removePipe(pipes, links, id)) {
                continue;
            }
        } else {
            pipes.at(id).setRepairStatus(choice == 1);
        }
        processed++;
    }
    cout << "Обработано труб: " << processed << "\n";
}

void saveFile(const map<int, Pipe>& pipes, const map<int, CompressStation>& stations, const map<int, Link>& links) {
    cout << "Введите имя файла: ";
    string filename;
    if (!inputString(filename)) {
        return;
    }
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла.\n";
        return;
    }

    file << pipes.size() << "\n";
    for (const auto& item : pipes) {
        item.second.savePipe(file);
    }
    file << stations.size() << "\n";
    for (const auto& item : stations) {
        item.second.saveCS(file);
    }
    file << links.size() << endl;
    for (const auto& [pipeId, link] : links)
    {
        file << pipeId << endl;
        file << link.idIn << endl;
        file << link.idOut << endl;
    }

    file.close();
    if (file.fail()) {
        cout << "Ошибка записи данных в файл.\n";
        return;
    }
    cout << "Данные сохранены в файл.\n";
}

void loadFile(map<int, Pipe>& pipes, map<int, CompressStation>& stations, map<int, Link>& links, int& nextId) {
    cout << "Введите имя файла: ";
    string filename;
    if (!inputString(filename)) {
        return;
    }
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла.\n";
        return;
    }

    int count;
    if (!(file >> count)) {
        cout << "Ошибка чтения данных\n";
        return;
    }

    pipes.clear();
    stations.clear();
    links.clear();
    nextId = 1;

    for (int i = 0; i < count; i++) {
        Pipe pipe;
        if (!pipe.loadPipe(file)) return;
        pipes.emplace(pipe.getId(), pipe);
        nextId = max(nextId, pipe.getId() + 1);
    }

    if (!(file >> count)) return;
    for (int i = 0; i < count; i++) {
        CompressStation station;
        if (!station.loadCS(file)) return;
        stations.emplace(station.getId(), station);
        nextId = max(nextId, station.getId() + 1);
    }

    if (!(file >> count)) return;
    for (int i = 0; i < count; i++) {
        int pipeId;
        Link link;
        if (!(file >> pipeId >> link.idIn >> link.idOut)) return;
        links.emplace(pipeId, link);
    }
    cout << "Данные загружены из файла.\n";
}

bool removePipe(map<int, Pipe>& pipes, map<int, Link>& links, int id)
{
    if (links.count(id))
    {
        cout << "Труба " << id << " подключена к сети. Отключить и удалить? (1 - да, 0 - нет): ";
        int answer;
        if (!inputInt(answer, 0, 1) || answer == 0)
        {
            cout << "Труба не удалена" << endl;
            return false;
        }
        links.erase(id);
    }

    pipes.erase(id);
    return true;
}

bool disconnectStation(map<int, Link>& links, int id)
{
    set<int> connected;
    for (const auto& [pipeId, link] : links)
    {
        if (link.idIn == id || link.idOut == id)
            connected.insert(pipeId);
    }

    if (!connected.empty())
    {
        cout << "К КС подключено труб: " << connected.size() << ". Отключить их и удалить КС? (1 - да, 0 - нет): ";
        int answer;
        if (!inputInt(answer, 0, 1) || answer == 0)
        {
            cout << "КС не удалена" << endl;
            return false;
        }
        for (int pipeId : connected)
            links.erase(pipeId);
    }

    return true;
}

void connect(map<int, Pipe>& pipes, const map<int, CompressStation>& stations, map<int, Link>& links, int& nextId)
{
    cout << "Введите id КС входа: ";
    int idIn;
    if (!inputInt(idIn)) return;
    if (!stations.count(idIn))
    {
        cout << "КС с таким id нет" << endl;
        return;
    }

    cout << "Введите id КС выхода: ";
    int idOut;
    if (!inputInt(idOut)) return;
    if (!stations.count(idOut))
    {
        cout << "КС с таким id нет" << endl;
        return;
    }

    cout << "Введите диаметр трубы (500, 700, 1000 или 1400): ";
    int diameter;
    if (!inputInt(diameter, 500, 1400)) return;
    while (diameter != 500 && diameter != 700 && diameter != 1000 && diameter != 1400)
    {
        cout << "Допустимые диаметры: 500, 700, 1000, 1400. Повторите ввод: ";
        if (!inputInt(diameter, 500, 1400)) return;
    }

    int pipeId = 0;
    for (const auto& [id, pipe] : pipes)
    {
        if (pipe.getDiameter() == diameter && !links.count(id) && !pipe.getRepairStatus())
        {
            pipeId = id;
            break;
        }
    }

    if (pipeId == 0)
    {
        cout << "Свободной трубы диаметром " << diameter << " нет. Создайте новую трубу." << endl;
        Pipe pipe(nextId);
        if (!pipe.createPipe(diameter)) return;
        nextId++;
        pipes.emplace(pipe.getId(), pipe);
        pipeId = pipe.getId();

        if (pipe.getRepairStatus())
        {
            cout << "Труба в ремонте, подключить ее к сети нельзя. Труба создана, но не соединена." << endl;
            return;
        }
    }

    links.emplace(pipeId, Link{ idIn, idOut });
    cout << "Труба " << pipeId << " соединила КС " << idIn << " и КС " << idOut << endl;
}

void disconnect(map<int, Link>& links)
{
    cout << "Введите id трубы: ";
    int id;
    if (!inputInt(id)) return;

    if (!links.count(id))
        cout << "Эта труба не подключена к сети" << endl;
    else
    {
        links.erase(id);
        cout << "Труба отключена" << endl;
    }
}

void topologicalSort(const map<int, CompressStation>& stations, const map<int, Link>& links)
{
    int n = stations.size();
    if (n == 0)
    {
        cout << "КС не созданы. Сортировка невозможна." << endl;
        return;
    }

    vector<int> ids;
    ids.reserve(n);
    map<int, int> indexOf;
    for (const auto& [id, cs] : stations)
    {
        indexOf[id] = ids.size();
        ids.push_back(id);
    }

    vector<vector<int>> matrix;
    matrix.reserve(n);
    for (int i = 0; i < n; i++)
    {
        vector<int> row(n, 0);
        matrix.push_back(row);
    }
    for (const auto& [pipeId, link] : links)
        matrix[indexOf.at(link.idIn)][indexOf.at(link.idOut)] = 1;

    vector<int> inCount(n, 0);
    vector<int> outCount(n, 0);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            inCount[j] += matrix[i][j];
            outCount[i] += matrix[i][j];
        }
    }

    vector<int> order(n);
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        if (inCount[i] == 0 && outCount[i] == 0)
        {
            order[count] = i;
            count++;
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (inCount[i] == 0 && outCount[i] > 0)
        {
            order[count] = i;
            count++;
        }
    }

    for (int k = 0; k < count; k++)
    {
        int i = order[k];
        for (int j = 0; j < n; j++)
        {
            if (matrix[i][j] == 1)
            {
                inCount[j]--;
                if (inCount[j] == 0)
                {
                    order[count] = j;
                    count++;
                }

            }
        }
    }

    if (count < n)
    {
        cout << " Сортировка невозможна: в сети есть цикл" << endl;
        return;
    }

    cout << "Топологическая сортировка КС (id): ";
    for (int index : order)
        cout << ids[index] << " ";
    cout << endl;
}

void findShortestPath(const map<int, Pipe>& pipes, const map<int, CompressStation>& stations, const map<int, Link>& links)
{
    cout << "Начальная КС" << endl;
    int start = inputId(stations);
    if (!start) return;
    cout << "Конечная КС" << endl;
    int finish = inputId(stations);
    if (!finish) return;

    map<int, vector<pair<int, int>>> graph;
    for (const auto& [pipeId, link] : links)
    {
        if (!pipes.count(pipeId) || !stations.count(link.idIn) || !stations.count(link.idOut)) continue;
        int weight = pipes.at(pipeId).getWeight();
        if (weight != INT_MAX)
            graph[link.idIn].push_back({link.idOut, weight});
    }

    // Алгоритм Дейкстры
    map<int, long long> distance;
    map<int, int> previous;
    set<int> visited;
    for (const auto& item : stations)
        distance[item.first] = LLONG_MAX;
    distance[start] = 0;

    while (true)
    {
        int current = 0;
        long long best = LLONG_MAX;
        for (const auto& [id, value] : distance)
        {
            if (!visited.count(id) && value < best)
            {
                current = id;
                best = value;
            }
        }
        if (!current || current == finish) break;
        visited.insert(current);
        for (const auto& [next, weight] : graph[current])
        {
            if (best + weight < distance[next])
            {
                distance[next] = best + weight;
                previous[next] = current;
            }
        }
    }

    if (distance[finish] == LLONG_MAX)
    {
        cout << "Путь не найден" << endl;
        return;
    }
    vector<int> path;
    for (int id = finish; id != start; id = previous.at(id))
        path.push_back(id);
    reverse(path.begin(), path.end());
    cout << "Кратчайший путь: " << start;
    for (int id : path)
        cout << " -> " << id;
    cout << endl << "Длина пути: " << distance[finish] << " км" << endl;
}

void findMaxFlow(const map<int, Pipe>& pipes, const map<int, CompressStation>& stations, const map<int, Link>& links)
{
    cout << "Начальная КС" << endl;
    int start = inputId(stations);
    if (!start) return;
    cout << "Конечная КС" << endl;
    int finish = inputId(stations);
    if (!finish) return;
    if (start == finish)
    {
        cout << "Выберите разные КС" << endl;
        return;
    }

    map<int, map<int, long long>> capacity;
    for (const auto& [pipeId, link] : links)
    {
        if (!pipes.count(pipeId) || !stations.count(link.idIn) || !stations.count(link.idOut)) continue;
        capacity[link.idIn][link.idOut] += pipes.at(pipeId).getCapacity();
    }

    // Алгоритм Эдмондса — Карпа
    long long flow = 0;
    while (true)
    {
        map<int, int> previous;
        queue<int> q;
        q.push(start);
        previous[start] = start;
        while (!q.empty() && !previous.count(finish))
        {
            int current = q.front();
            q.pop();
            for (const auto& [next, value] : capacity[current])
            {
                if (value > 0 && !previous.count(next))
                {
                    previous[next] = current;
                    q.push(next);
                }
            }
        }
        if (!previous.count(finish)) break;

        long long delta = LLONG_MAX;
        for (int id = finish; id != start; id = previous[id])
            delta = min(delta, capacity[previous[id]][id]);

        for (int id = finish; id != start; id = previous[id])
        {
            capacity[previous[id]][id] -= delta;
            capacity[id][previous[id]] += delta;
        }
        flow += delta;
    }
    cout << "Максимальный поток: " << flow << " усл. ед." << endl;
}
