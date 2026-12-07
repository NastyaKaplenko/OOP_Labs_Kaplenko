#ifndef LAB7_H
#define LAB7_H

#include <iostream>
#include <iomanip>
#include <tuple>
#include <limits>

enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, okt, nov, dek };

// Класс для пользовательских манипуляторов
class Manip {
public:
    int width;
    int precision;
    char fill;
    bool useHex;

    Manip(int w, int p, char f, bool h) : width(w), precision(p), fill(f), useHex(h) {}

    friend std::ostream& operator<<(std::ostream& os, const Manip& m);
};

// Класс DATE
class DATE {
private:
    unsigned dd;
    month mm;
    unsigned yy;

public:
    DATE();
    DATE(unsigned d, month m, unsigned y);
    DATE(const DATE& other);

    void Print(char smb);
    DATE Sub(DATE what);
    unsigned Valid(unsigned d, month m, unsigned y);

    friend std::istream& operator>>(std::istream& is, DATE& d);
    friend std::ostream& operator<<(std::ostream& os, const DATE& d);
};

// Класс StreamDemo
class StreamDemo {
private:
    float f1, f2;
    int i;
    char c1, c2;

public:
    // Геттеры и сеттеры через кортеж
    std::tuple<float, float, int, char, char> getFields() const {
        return std::make_tuple(f1, f2, i, c1, c2);
    }

    void setFields(float nf1, float nf2, int ni, char nc1, char nc2) {
        f1 = nf1; f2 = nf2; i = ni; c1 = nc1; c2 = nc2;
    }

    friend std::istream& operator>>(std::istream& is, StreamDemo& obj);
    friend std::ostream& operator<<(std::ostream& os, const StreamDemo& obj);
};

#endif
