#include "lab7.h"
#include <iostream>
#include <iomanip>
#include <limits>  
#include <tuple> // для работы с кортежами

// Реализация класса Manip для манипуляторов
std::ostream& operator<<(std::ostream& os, const Manip& m) {
    if (m.useHex) os << std::hex; else os << std::dec;
    os << std::setfill(m.fill) << std::setw(m.width) << std::setprecision(m.precision) << std::fixed;
    return os;
}

// Конструкторы
DATE::DATE() {
    dd = 1;
    mm = jan;
    yy = 2000;
}

DATE::DATE(unsigned d, month m, unsigned y) {
    dd = d;
    mm = m;
    yy = y;
}

DATE::DATE(const DATE& other) {
    this->dd = other.dd;
    this->mm = other.mm;
    this->yy = other.yy;
}

// Методы
void DATE::Print(char smb) {
    std::cout << dd << smb << mm << smb << yy;
}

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

DATE DATE::Sub(DATE what) {
    DATE result(0, jan, 0);

    if (this->yy < what.yy ||
        (this->yy == what.yy && this->mm < what.mm) ||
        (this->yy == what.yy && this->mm == what.mm && this->dd < what.dd)) {

        std::cout << "   ВНИМАНИЕ: Дата 1 меньше Дата 3!\n";
        std::cout << "   Вычитаем в обратном порядке: Дата 3 - Дата 1 = ";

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

// Перегрузка ввода >> 
std::istream& operator>>(std::istream& is, DATE& d) {
    int d_num, m_num, y_num;
    while (true) {
        is >> d_num >> m_num >> y_num;
        if (is.fail() || !d.Valid(d_num, (month)m_num, y_num)) {
            std::cout << "Ошибка! Неверная дата. Введите заново (ДД ММ ГГГГ): ";
            is.clear();
            is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            break;
        }
    }
    d.dd = d_num;
    d.mm = (month)m_num;
    d.yy = y_num;
    return is;
}

// Перегрузка вывода <<
std::ostream& operator<<(std::ostream& os, const DATE& d) {
    os << d.dd << "." << d.mm << "." << d.yy;
    return os;
}


// Реализация класса StreamDemo
// Перегрузка ввода >> с валидацией
std::istream& operator>>(std::istream& is, StreamDemo& obj) {
    float temp_f1, temp_f2;
    int temp_i;
    char temp_c1, temp_c2;

    while (true) {
        is >> temp_f1 >> temp_i >> temp_c1 >> temp_f2 >> temp_c2;

        if (is.fail()) {
            std::cout << "Ошибка ввода! Введите данные заново (f1, i, c1, f2, c2): ";
            is.clear();
            is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            // Используем сеттер для сохранения данных в объект
            obj.setFields(temp_f1, temp_f2, temp_i, temp_c1, temp_c2);
            break;
        }
    }
    return is;
}

// Перегрузка вывода << с использованием кортежей и класса Manip
std::ostream& operator<<(std::ostream& os, const StreamDemo& obj) {
    auto fields = obj.getFields();

    // Извлекаем значения из кортежа по индексам
    float f1_val = std::get<0>(fields); 
    float f2_val = std::get<1>(fields);
    int i_val = std::get<2>(fields);  
    char c1_val = std::get<3>(fields); 
    char c2_val = std::get<4>(fields);

    // Используем класс Manip для форматирования (hex, ширина, точность, заполнитель)
    os << Manip(9, 0, '*', true) << i_val << " ";
    os << Manip(1, 2, ' ', false) << f1_val << " ";
    os << c2_val << " ";
    os << Manip(2, 3, ' ', false) << f2_val << " ";
    os << c1_val;

    return os;
}