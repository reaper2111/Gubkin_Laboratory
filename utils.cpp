#include "utils.hpp"
#include <iostream>
#include <sstream>

using namespace std;

bool inputString(string& value) {
    if (!getline(cin >> ws, value)) return false;
    std::cerr << value << '\n';
    return true;
}

bool inputInt(int& value, int minimum, int maximum) {
    string text;
    while (inputString(text)) {
        istringstream line(text);
        int number;
        if (line >> number && (line >> ws).eof() && number >= minimum && number <= maximum) {
            value = number;
            return true;
        }
        cout << "Ошибка. Введите целое число от " << minimum << " до " << maximum << ": ";
    }
    return false;
}

bool inputPercent(double& value) {
    string text;
    while (inputString(text)) {
        istringstream line(text);
        double number;
        if (line >> number && (line >> ws).eof() && number >= 0 && number <= 100) {
            value = number;
            return true;
        }
        cout << "Ошибка. Введите процент от 0 до 100 (дробная часть через точку): ";
    }
    return false;
}
