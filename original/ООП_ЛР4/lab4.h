#ifndef LAB4_H
#define LAB4_H

#include <iostream>

enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, okt, nov, dek };

// Абстрактный базовый класс
class BaseDate {
public:
    virtual void Print(char smb) = 0;
    virtual unsigned Valid(unsigned dd, month mm, unsigned yy) = 0;

    virtual ~BaseDate() {}
};

// Класс DATE 
class DATE : public BaseDate {
private:
    unsigned dd;
    month mm;
    unsigned yy;

public:
    DATE();
    DATE(unsigned dd, month mm, unsigned yy);
    DATE(const DATE& other);

    // Реализуем чисто виртуальные функции из BaseDate
    void Print(char smb) override;
    unsigned Valid(unsigned dd, month mm, unsigned yy) override;

    // Собственный виртуальный метод
    virtual DATE Sub(DATE what);

    virtual ~DATE() {}
};

// Класс DateTime 
class DateTime : public DATE {
private:
    unsigned hours;
    unsigned minutes;

public:
    DateTime(unsigned dd, month mm, unsigned yy, unsigned h, unsigned m);

    void Print(char smb) override;
    void PrintTime();
};

#endif
