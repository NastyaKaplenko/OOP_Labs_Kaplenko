#include "fraction.h"
#include <iostream>

// НОД — для сокращения
static int gcd(int a, int b) {
    a = (a < 0) ? -a : a;
    b = (b < 0) ? -b : b;
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Сокращение дроби
void Fraction::reduce() {
    if (denominator == 0) return;
    int g = gcd(numerator, denominator);
    if (g != 0) {
        numerator /= g;
        denominator /= g;
    }
    if (denominator < 0) {
        numerator = -numerator;
        denominator = -denominator;
    }
}

// Конструктор по умолчанию
Fraction::Fraction() {
    numerator = 0;
    denominator = 1;
}

// Конструктор с параметрами 
Fraction::Fraction(int num, int den) {
    numerator = num;
    denominator = den;
    reduce(); 
}

// Арифметические операторы
Fraction Fraction::operator+(const Fraction& o) const {
    return Fraction(numerator * o.denominator + o.numerator * denominator,
        denominator * o.denominator);
}

Fraction Fraction::operator-(const Fraction& o) const {
    return Fraction(numerator * o.denominator - o.numerator * denominator,
        denominator * o.denominator);
}

Fraction Fraction::operator*(const Fraction& o) const {
    return Fraction(numerator * o.numerator,
        denominator * o.denominator);
}

Fraction Fraction::operator/(const Fraction& o) const {
    return Fraction(numerator * o.denominator,
        denominator * o.numerator);
}

// Инкремент и декремент
Fraction& Fraction::operator++() {
    numerator += denominator;
    reduce();
    return *this;
}

Fraction& Fraction::operator--() {
    numerator -= denominator;
    reduce();
    return *this;
}

Fraction Fraction::operator++(int) {
    Fraction temp = *this;
    numerator += denominator;
    reduce();
    return temp;
}

Fraction Fraction::operator--(int) {
    Fraction temp = *this;
    numerator -= denominator;
    reduce();
    return temp;
}

// Вывод
std::ostream& operator<<(std::ostream& os, const Fraction& f) {
    os << f.numerator << "/" << f.denominator;
    return os;
}

// Перегрузка new 
void* Fraction::operator new(size_t size) {
    std::cout << "[new] Выделяем " << size << " байт для Fraction\n";
    return malloc(size);
}

// Перегрузка delete 
void Fraction::operator delete(void* p) {
    std::cout << "[delete] Освобождаем память Fraction\n";
    free(p);
}
