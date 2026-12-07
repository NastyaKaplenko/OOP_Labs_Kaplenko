#include "lab7.h"
#include <iostream>
#include <clocale>
#include <fstream>

// Функция для лабораторной 1
void workWithDate() {
    std::cout << "\n=== Лабораторная работа 1 (Вариант 7) ===\n\n";

    std::cout << "0. Конструктор копирования:\n";
    DATE original(14, may, 2026);
    DATE copy(original);

    std::cout << "   Оригинал: ";
    original.Print('-');
    std::cout << std::endl;

    std::cout << "   Копия: ";
    copy.Print('-');
    std::cout << std::endl;

    std::cout << "\n";

    std::cout << "Введите три даты в формате: ДД ММ ГГГГ\n";
    std::cout << "(месяц: 1-январь, 2-февраль, ..., 12-декабрь)\n\n";

    DATE date1, date2, date3;
    std::cout << "Дата 1: "; std::cin >> date1; // Использует operator>>
    std::cout << "Дата 2: "; std::cin >> date2;
    std::cout << "Дата 3: "; std::cin >> date3;

    std::cout << "\nВведенные даты:\n";
    std::cout << "   Дата 1: " << date1 << std::endl; // Использует operator<<
    std::cout << "   Дата 2: " << date2 << std::endl;
    std::cout << "   Дата 3: " << date3 << std::endl;

    std::cout << "\n1. Метод Print (3) - вывод с разными разделителями:\n";
    std::cout << "   Дата 1 с разделителем '-': "; date1.Print('-'); std::cout << std::endl;
    std::cout << "   Дата 2 с разделителем '/': "; date2.Print('/'); std::cout << std::endl;
    std::cout << "   Дата 3 с разделителем '.': "; date3.Print('.'); std::cout << std::endl;

    std::cout << "\n2. Метод Sub (8) - вычитание дат:\n";
    DATE diff = date1.Sub(date3);
    std::cout << "\n   Результат (Дата 1 - Дата 3): ";
    diff.Print('-');
    std::cout << std::endl;

    std::cout << "\n3. Метод Valid (10) - проверка дат:\n";
    std::cout << "   Проверка 32.01.2000: " << (date1.Valid(32, jan, 2000) ? "Валидна" : "Невалидна") << std::endl;
    std::cout << "   Проверка 29.02.2023: " << (date1.Valid(29, feb, 2023) ? "Валидна" : "Невалидна") << std::endl;
    std::cout << "   Проверка 29.02.2024: " << (date1.Valid(29, feb, 2024) ? "Валидна" : "Невалидна") << std::endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;
    do {
        std::cout << "\n=== Выберите задание ===\n";
        std::cout << "1. Лабораторная 1 (работа с датами)\n";
        std::cout << "2. Лабораторная 7 (форматирование потоков)\n";
        std::cout << "0. Выход\n";
        std::cout << "Выбор: ";
        std::cin >> choice;

        if (choice == 1) {
            workWithDate();
        }
        else if (choice == 2) {
            std::cout << "\n=== Лабораторная работа 7 (Вариант 7) ===\n\n";
            StreamDemo obj;
            std::cout << "Введите данные в порядке: f1 (float), i (int), c1 (char), f2 (float), c2 (char):\n";
            std::cout << "Пример: 3.14 42 A 2.71 B\n";
            std::cout << "Ваш ввод: ";
            std::cin >> obj;

            std::cout << "\nВывод на экран (порядок: i f1 c2 f2 c1, система H):\n";
            std::cout << obj << std::endl;

            std::ofstream outFile("result.txt");
            if (outFile.is_open()) {
                outFile << obj;
                outFile.close();
                std::cout << "\nРезультат также записан в файл result.txt\n";
            }
            else {
                std::cout << "Ошибка открытия файла!\n";
            }
        }
        else if (choice == 0) {
            std::cout << "Выход...\n";
        }
        else {
            std::cout << "Неверный выбор!\n";
        }
    } while (choice != 0);

    return 0;
}