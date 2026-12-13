#include <iostream>
#include "pipe.hpp"
#include "utils.hpp"

using namespace std;

Pipe::Pipe(int id) : id(id) {}

int Pipe::getId() const {
    return id;
}

const string& Pipe::getName() const {
    return name;
}

bool Pipe::getRepairStatus() const {
    return isRepair;
}

void Pipe::setRepairStatus(bool status) {
    isRepair = status;
}

int Pipe::getDiameter() const {
    return diameter;
}

bool Pipe::createPipe(int d) {
    cout << "Введите название трубы: ";
    if (!inputString(name)) {
        return false;
    }

    cout << "Введите длину трубы: ";
    if (!inputInt(length, 1)) {
        return false;
    }

    diameter = d;
    if (diameter == 0) {
        cout << "Введите диаметр трубы: ";
        if (!inputInt(diameter, 1)) return false;
    }

    int repairStatus;
    cout << "Труба в ремонте? (1 - да, 0 - нет): ";
    if (!inputInt(repairStatus, 0, 1)) {
        return false;
    }
    isRepair = repairStatus;
    return true;
}

void Pipe::printPipe() const {
    cout << "------------------------------\n";
    cout << "ID: " << id << "\n";
    cout << "Название: " << name << "\n";
    cout << "Диаметр:  " << diameter << "\n";
    cout << "Длина:    " << length << "\n";
    cout << "Ремонт:   " << (isRepair ? "Да" : "Нет") << "\n";
    cout << "------------------------------\n";
}

void Pipe::editPipe() {
    cout << "Труба в ремонте? (1 - да, 0 - нет): ";
    int status;
    if (inputInt(status, 0, 1))
        setRepairStatus(status);
}

void Pipe::savePipe(ofstream& file) const {
    file << id << "\n";
    file << name << "\n";
    file << length << "\n";
    file << diameter << "\n";
    file << isRepair << "\n";
}

bool Pipe::loadPipe(ifstream& file) {
    file >> id;
    getline(file >> ws, name);
    return bool(file >> length >> diameter >> isRepair);
}
