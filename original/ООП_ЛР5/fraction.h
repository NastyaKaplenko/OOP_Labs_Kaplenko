#ifndef FRACTION_H
#define FRACTION_H

#include <iostream>
#include <ostream>
#include <cstddef>   
#include <cstdlib>   

class Fraction {
private:
    int numerator;     // числитель
    int denominator;   // знаменатель

    void reduce();     // сокращение дроби 

public:
    Fraction();
    Fraction(int num, int den);

    Fraction operator+(const Fraction& other) const;
    Fraction operator-(const Fraction& other) const;
    Fraction operator*(const Fraction& other) const;
    Fraction operator/(const Fraction& other) const;

    Fraction& operator++();      // ++f префиксный
    Fraction& operator--();      // --f
    Fraction operator++(int);    // f++ постфиксный
    Fraction operator--(int);    // f--

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f);

    // Перегрузка new и delete
    void* operator new(size_t size);
    void operator delete(void* p);
};

#endif