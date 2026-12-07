#include "lab4.h"
#include <iostream>

// Конструктор без параметров
DATE::DATE() {
    dd = 1;
    mm = jan;
    yy = 2000;
}

// Конструктор с параметрами
DATE::DATE(unsigned d, month m, unsigned y) {
    dd = d;
    mm = m;
    yy = y;
}

// Конструктор копирования
DATE::DATE(const DATE& other) {
    this->dd = other.dd;
    this->mm = other.mm;
    this->yy = other.yy;
}

// Реализация чисто виртуальной функции Print из BaseDate
void DATE::Print(char smb) {
    std::cout << dd << smb << mm << smb << yy;
}

// Реализация  Valid из BaseDate
unsigned DATE::Valid(unsigned d, month m, unsigned y) {
    if (m < jan || m > dek) return 0;
    if (d < 1 || d > 31) return 0;
    if (y < 1 || y > 9999) return 0;

    if (m == feb && d == 29) {
        bool isLeap = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
        if (!isLeap) return 0;
    }

    if (d == 31 && (m == apr || m == jun || m == sep || m == nov)) {
        return 0;
    }

    return 1;
}

// Метод Sub: вычитание дат
DATE DATE::Sub(DATE what) {
    DATE result(0, jan, 0);

    if (this->yy < what.yy ||
        (this->yy == what.yy && this->mm < what.mm) ||
        (this->yy == what.yy && this->mm == what.mm && this->dd < what.dd)) {

        std::cout << "Внимание: дата 1 меньше даты 3!\n";
        std::cout << "Вычитаем в обратном порядке: ";

        result.dd = what.dd - this->dd;
        result.mm = (month)(what.mm - this->mm);
        result.yy = what.yy - this->yy;

        result.Print('-');
    }
    else {
        result.dd = this->dd - what.dd;
        result.mm = (month)(this->mm - what.mm);
        result.yy = this->yy - what.yy;
    }

    return result;
}

// Конструктор DateTime: сначала вызывается конструктор DATE
DateTime::DateTime(unsigned d, month m, unsigned y, unsigned h, unsigned min)
    : DATE(d, m, y) {
    hours = h;
    minutes = min;
}

// Переопределенный Print: сначала дата, потом время
void DateTime::Print(char smb) {
    DATE::Print(smb);
    std::cout << " " << hours << ":" << minutes;
}

// Метод PrintTime: выводит только время
void DateTime::PrintTime() {
    std::cout << hours << ":" << minutes;
}
