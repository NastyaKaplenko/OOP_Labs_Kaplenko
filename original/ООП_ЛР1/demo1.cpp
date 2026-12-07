#include "lab1.h"
#include <iostream>
#include <clocale>

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "=== Демонстрация класса DATE (Вариант 7) ===\n\n";

    // Копируем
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

    //Ввод дат
    std::cout << "Введите три даты в формате: ДД ММ ГГГГ\n";
    std::cout << "(месяц: 1-январь, 2-февраль, ..., 12-декабрь)\n\n";

    int d1, m1, y1, d2, m2, y2, d3, m3, y3;

    std::cout << "Дата 1: ";
    std::cin >> d1 >> m1 >> y1;
    DATE temp1(d1, (month)m1, y1);
    while (!temp1.Valid(d1, (month)m1, y1)) {
        std::cout << "   Ошибка! Неверная дата. Повторите (день месяц год): ";
        std::cin >> d1 >> m1 >> y1;
        DATE temp1_new(d1, (month)m1, y1);
        temp1 = temp1_new;
    }

    std::cout << "Дата 2: ";
    std::cin >> d2 >> m2 >> y2;
    DATE temp2(d2, (month)m2, y2);
    while (!temp2.Valid(d2, (month)m2, y2)) {
        std::cout << "   Ошибка! Неверная дата. Повторите (день месяц год): ";
        std::cin >> d2 >> m2 >> y2;
        DATE temp2_new(d2, (month)m2, y2);
        temp2 = temp2_new;
    }

    std::cout << "Дата 3: ";
    std::cin >> d3 >> m3 >> y3;
    DATE temp3(d3, (month)m3, y3);
    while (!temp3.Valid(d3, (month)m3, y3)) {
        std::cout << "   Ошибка! Неверная дата. Повторите (день месяц год): ";
        std::cin >> d3 >> m3 >> y3;
        DATE temp3_new(d3, (month)m3, y3);
        temp3 = temp3_new;
    }

    std::cout << "\n";

    // Создание объектов
    DATE date1(d1, (month)m1, y1);
    DATE date2(d2, (month)m2, y2);
    DATE date3(d3, (month)m3, y3);

    // Вывод дат
    std::cout << "Введенные даты:\n";
    std::cout << "   Дата 1: ";
    date1.Print('-');
    std::cout << std::endl;

    std::cout << "   Дата 2: ";
    date2.Print('-');
    std::cout << std::endl;

    std::cout << "   Дата 3: ";
    date3.Print('-');
    std::cout << std::endl;

    std::cout << "\n";

    // Метод Print
    std::cout << "1. Метод Print (№3) - вывод с разными разделителями:\n";
    std::cout << "   Дата 1 с разделителем '-': ";
    date1.Print('-');
    std::cout << std::endl;

    std::cout << "   Дата 2 с разделителем '/': ";
    date2.Print('/');
    std::cout << std::endl;

    std::cout << "   Дата 3 с разделителем '.': ";
    date3.Print('.');
    std::cout << std::endl;

    std::cout << "\n";

    // Метод Sub
    std::cout << "2. Метод Sub (№8) - вычитание дат:\n";
    std::cout << "   Дата 1: ";
    date1.Print('-');
    std::cout << std::endl;

    std::cout << "   Дата 3: ";
    date3.Print('-');
    std::cout << std::endl;

    DATE diff = date1.Sub(date3);
    std::cout << "   Результат (Дата 1 - Дата 3): ";
    diff.Print('-');
    std::cout << std::endl;

    std::cout << "\n";

    // Метод Valid
    std::cout << "3. Метод Valid (10) - проверка дат:\n";
    std::cout << "   Проверка введенной даты 1: " << (date1.Valid(d1, (month)m1, y1) ? "Валидна" : "Невалидна") << std::endl;
    std::cout << "   Проверка введенной даты 2: " << (date2.Valid(d2, (month)m2, y2) ? "Валидна" : "Невалидна") << std::endl;
    std::cout << "   Проверка введенной даты 3: " << (date3.Valid(d3, (month)m3, y3) ? "Валидна" : "Невалидна") << std::endl;
    std::cout << "   Проверка неправильной даты (32.01.2000): " << (date1.Valid(32, jan, 2000) ? "Валидна" : "Невалидна") << std::endl;
    std::cout << "   Проверка 29.02.2023 (невисокосный): " << (date1.Valid(29, feb, 2023) ? "Валидна" : "Невалидна") << std::endl;
    std::cout << "   Проверка 29.02.2024 (високосный): " << (date1.Valid(29, feb, 2024) ? "Валидна" : "Невалидна") << std::endl;

    return 0;
}