#include "lab5.h"
#include "fraction.h"
#include <iostream>
#include <clocale>

// ===== Функция для работы с датами =====
void workWithDate() {
    std::cout << "\n--- Работа с датами ---\n\n";

    int d1, m1, y1, d2, m2, y2, d3, m3, y3;

    std::cout << "Введите три даты в формате: ДД ММ ГГГГ\n";
    std::cout << "(месяц: 1-январь, 2-февраль, ..., 12-декабрь)\n\n";

    // Ввод даты 1
    std::cout << "Дата 1: ";
    std::cin >> d1 >> m1 >> y1;
    DATE temp1(d1, (month)m1, y1);
    while (!temp1.Valid(d1, (month)m1, y1)) {
        std::cout << "Ошибка! Повторите: ";
        std::cin >> d1 >> m1 >> y1;
        DATE t(d1, (month)m1, y1);
        temp1 = t;
    }

    // Ввод даты 2
    std::cout << "Дата 2: ";
    std::cin >> d2 >> m2 >> y2;
    DATE temp2(d2, (month)m2, y2);
    while (!temp2.Valid(d2, (month)m2, y2)) {
        std::cout << "Ошибка! Повторите: ";
        std::cin >> d2 >> m2 >> y2;
        DATE t(d2, (month)m2, y2);
        temp2 = t;
    }

    // Ввод даты 3
    std::cout << "Дата 3: ";
    std::cin >> d3 >> m3 >> y3;
    DATE temp3(d3, (month)m3, y3);
    while (!temp3.Valid(d3, (month)m3, y3)) {
        std::cout << "Ошибка! Повторите: ";
        std::cin >> d3 >> m3 >> y3;
        DATE t(d3, (month)m3, y3);
        temp3 = t;
    }

    std::cout << "\n";

    DATE date1(d1, (month)m1, y1);
    DATE date2(d2, (month)m2, y2);
    DATE date3(d3, (month)m3, y3);
    DATE date4;

    std::cout << "Введённые даты:\n";
    std::cout << "Дата 1: "; date1.Print('-'); std::cout << std::endl;
    std::cout << "Дата 2: "; date2.Print('-'); std::cout << std::endl;
    std::cout << "Дата 3: "; date3.Print('-'); std::cout << std::endl;
    std::cout << "Дата 4 (по умолчанию): "; date4.Print('-'); std::cout << std::endl;

    std::cout << "\n1. Перегрузка функции Print:\n";
    std::cout << "Print('-')     -> "; date1.Print('-'); std::cout << std::endl;
    std::cout << "Print('/')     -> "; date1.Print('/'); std::cout << std::endl;
    std::cout << "Print()        -> "; date1.Print();    std::cout << std::endl;
    std::cout << "Print(\" и \")   -> "; date1.Print(" и "); std::cout << std::endl;

    std::cout << "\n2. Перегрузка оператора ==:\n";
    std::cout << "date1 == date2: " << (date1 == date2 ? "равны" : "не равны") << std::endl;
    std::cout << "date1 == date3: " << (date1 == date3 ? "равны" : "не равны") << std::endl;

    std::cout << "\n3. Перегрузка оператора <<:\n";
    std::cout << "date1: " << date1 << std::endl;
    std::cout << "date2: " << date2 << std::endl;
    std::cout << "date4: " << date4 << std::endl;

    std::cout << "\n4. Метод Valid:\n";
    std::cout << "Проверка 32.01.2000: " << (date1.Valid(32, jan, 2000) ? "валидна" : "невалидна") << std::endl;
    std::cout << "Проверка 29.02.2023: " << (date1.Valid(29, feb, 2023) ? "валидна" : "невалидна") << std::endl;
    std::cout << "Проверка 29.02.2024: " << (date1.Valid(29, feb, 2024) ? "валидна" : "невалидна") << std::endl;

    std::cout << "\n5. Перегрузка new и delete:\n";
    DATE* p = new DATE(14, may, 2026);
    std::cout << "Создан объект: "; p->Print('-'); std::cout << std::endl;
    delete p;
    std::cout << "Объект удалён\n";
}

// ===== Функция для работы с дробями =====
void workWithFraction() {
    std::cout << "\n--- Работа с дробями ---\n\n";

    int n1, d1, n2, d2;

    std::cout << "Введите первую дробь (числитель и знаменатель через пробел): ";
    std::cin >> n1 >> d1;
    Fraction a(n1, d1);

    std::cout << "Введите вторую дробь (числитель и знаменатель через пробел): ";
    std::cin >> n2 >> d2;
    Fraction b(n2, d2);

    std::cout << "\n";

    std::cout << "a = " << a << std::endl;
    std::cout << "b = " << b << std::endl;
    std::cout << std::endl;

    std::cout << "a + b = " << (a + b) << std::endl;
    std::cout << "a - b = " << (a - b) << std::endl;
    std::cout << "a * b = " << (a * b) << std::endl;
    std::cout << "a / b = " << (a / b) << std::endl;

    std::cout << "\nИнкремент/декремент:\n";
    Fraction c = a;
    std::cout << "c = a = " << c << std::endl;
    std::cout << "++c = " << (++c) << std::endl;
    std::cout << "--c = " << (--c) << std::endl;

    std::cout << "\nПостфиксные:\n";
    Fraction d = a;
    std::cout << "d = a = " << d << std::endl;
    std::cout << "d++ = " << (d++) << " (старое значение)" << std::endl;
    std::cout << "d = " << d << " (после d++)" << std::endl;
    std::cout << "d-- = " << (d--) << " (старое значение)" << std::endl;
    std::cout << "d = " << d << " (после d--)" << std::endl;

    std::cout << "\nПерегрузка new/delete:\n";
    Fraction* p = new Fraction(7, 8);
    std::cout << "*p = " << *p << std::endl;
    delete p;
}

// ===== Главная функция =====
int main() {
    setlocale(LC_ALL, "Russian");

    int choice;

    do {
        std::cout << "\n=== Лабораторная работа 5 ===\n";
        std::cout << "1 - Работа с датами (DATE)\n";
        std::cout << "2 - Работа с дробями (Fraction)\n";
        std::cout << "0 - Выход\n";
        std::cout << "Выберите: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            workWithDate();
            break;
        case 2:
            workWithFraction();
            break;
        case 0:
            std::cout << "Выход...\n";
            break;
        default:
            std::cout << "Неверный выбор!\n";
        }

    } while (choice != 0);

    return 0;
}