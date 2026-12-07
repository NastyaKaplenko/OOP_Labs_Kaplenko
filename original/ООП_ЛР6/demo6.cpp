#include "template_lab.h"
#include <iostream>
#include <clocale>
#include <string>
#include <sstream> 
#include <locale>  
#include <limits>
#include <cctype>  

// Целое ли число? 
bool isInteger(const std::string& s) {
    if (s.empty()) return false;
    size_t start = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (start >= s.size()) return false;
    for (size_t i = start; i < s.size(); i++) {
        if (!isdigit(s[i])) return false; //точка или нет
    }
    return true;
}

// Вещественное ли число?
bool isDouble(const std::string& s) {
    if (s.empty()) return false;

    int dots = 0;
    size_t start = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (start >= s.size()) return false;

    for (size_t i = start; i < s.size(); i++) {
        if (s[i] == '.' || s[i] == ',') {
            dots++;
        }
        else if (!isdigit(s[i])) {
            return false; // если не цифра и не точка, то ошибка
        }
    }
    return dots <= 1;
}

// Очистка буфера ввода
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "=== Лабораторная работа 6 (Вариант 7) ===\n\n";

    // Целые числа
    std::cout << "1. Работа с целыми числами (int):\n";

    int n1 = 0;
    std::string input;
    while (true) {
        std::cout << "Введите количество элементов: ";
        std::cin >> input;
        if (isInteger(input) && std::stoi(input) > 0) {
            n1 = std::stoi(input);
            break;
        }
        std::cout << "Ошибка! Введите целое число больше 0.\n";
    }

    int* intArr = new int[n1];
    std::cout << "Введите " << n1 << " целых чисел через пробел: ";
    for (int i = 0; i < n1; i++) {
        while (true) {
            std::cin >> input;
            if (isInteger(input)) {
                intArr[i] = std::stoi(input);
                break;
            }
            std::cout << "Ошибка! '" << input << "' не является целым числом. Введите снова: ";
        }
    }

    int targetInt;
    std::cout << "Введите заданное целое число для поиска: ";
    while (true) {
        std::cin >> input;
        if (isInteger(input)) {
            targetInt = std::stoi(input);
            break;
        }
        std::cout << "Ошибка! Введите целое число: ";
    }

    ArrayProcessor<int> intProc(intArr, n1); //создание объекта шаблонного класса

    std::cout << "Массив: ";
    intProc.print();

    intProc.printAllMostDifferent(targetInt);
    std::cout << "\n";

    delete[] intArr;


    // Вещественные числа
    std::cout << "2. Работа с вещественными числами (double):\n";

    int n2 = 0;
    while (true) {
        std::cout << "Введите количество элементов: ";
        std::cin >> input;
        if (isInteger(input) && std::stoi(input) > 0) {
            n2 = std::stoi(input);
            break;
        }
        std::cout << "Ошибка! Введите целое число больше 0.\n";
    }

    double* doubleArr = new double[n2];
    std::cout << "Введите " << n2 << " вещественных чисел через пробел (например, 1.5 2.3): ";
    for (int i = 0; i < n2; i++) {
        while (true) {
            std::cin >> input;

            for (size_t j = 0; j < input.size(); j++) {
                if (input[j] == ',') input[j] = '.';
            }

            if (isDouble(input)) {
                std::istringstream iss(input);
                iss.imbue(std::locale::classic());
                double val;
                iss >> val;
                doubleArr[i] = val;
                break;
            }
            std::cout << "Ошибка! '" << input << "' не является вещественным числом. Введите снова: ";
        }
    }

    double targetDouble;
    std::cout << "Введите заданное вещественное число для поиска: ";
    while (true) {
        std::cin >> input;

        // Заменяем запятую на точку
        for (size_t j = 0; j < input.size(); j++) {
            if (input[j] == ',') input[j] = '.';
        }

        if (isDouble(input)) {
            std::istringstream iss(input);
            iss.imbue(std::locale::classic());
            iss >> targetDouble;
            break;
        }
        std::cout << "Ошибка! Введите вещественное число: ";
    }

    ArrayProcessor<double> doubleProc(doubleArr, n2); //создание объекта шаблонного класса

    std::cout << "Массив: "; //вызов обычного метода print()
    doubleProc.print();

    doubleProc.printAllMostDifferent(targetDouble);
    std::cout << "\n";

    delete[] doubleArr;

    std::cout << "=== Конец ===\n";
    return 0;
}
