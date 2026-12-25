#include <iostream>
#include "cstation.hpp"
#include "utils.hpp"

using namespace std;

CompressStation::CompressStation(int id) : id(id) {}

int CompressStation::getId() const {
    return id;
}

const string& CompressStation::getName() const {
    return name;
}

double CompressStation::getUnusedPercent() const {
    if (worker_count == 0) {
        return 0;
    }
    return 100.0 * (worker_count - worker_count_active) / worker_count;
}

bool CompressStation::createCS() {
    cout << "Введите название КС: ";
    if (!inputString(name)) {
        return false;
    }

    cout << "Введите количество цехов: ";
    if (!inputInt(worker_count, 1, 1000)) {
        return false;
    }

    cout << "Введите количество работающих цехов: ";
    if (!inputInt(worker_count_active, 0, worker_count)) {
        return false;
    }

    cout << "Введите класс станции (1, 2 или 3): ";
    return inputInt(station_class, 1, 3);
}

void CompressStation::printCS() const {
    cout << "------------------------------\n";
    cout << "ID: " << id << "\n";
    cout << "Название:            " << name << "\n";
    cout << "Всего цехов:         " << worker_count << "\n";
    cout << "Работающих цехов:    " << worker_count_active << "\n";
    cout << "Незадействованных цехов: " << getUnusedPercent() << "%\n";
    cout << "Класс станции:       " << station_class << "\n";
    cout << "------------------------------\n";
}

void CompressStation::editCS() {
    cout << "5. Редактировать КС\n\n";

    cout << "1. Запустить цех\n"
         << "2. Остановить цех\n"
         << "0. Назад\n\n";

    cout << "Введите команду: ";
    int choice;
    if (!inputInt(choice, 0, 2)) {
        return;
    }

    if (choice == 1) {
        if (worker_count_active < worker_count)
            worker_count_active++;
        else
            cout << "Все цеха уже запущены\n";
    } else if (choice == 2) {
        if (worker_count_active > 0)
            worker_count_active--;
        else
            cout << "Все цеха уже остановлены\n";
    } else {
        return;
    }

    cout << "Работающих цехов: " << worker_count_active << " из " << worker_count << "\n";
}

void CompressStation::saveCS(ofstream& file) const {
    file << id << "\n";
    file << name << "\n";
    file << worker_count << "\n";
    file << worker_count_active << "\n";
    file << station_class << "\n";
}

bool CompressStation::loadCS(ifstream& file) {
    file >> id;
    getline(file >> ws, name);
    return bool(file >> worker_count >> worker_count_active >> station_class);
}
