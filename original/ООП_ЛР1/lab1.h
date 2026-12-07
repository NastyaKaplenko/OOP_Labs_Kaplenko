#ifndef LAB1_H
#define LAB1_H

#include <iostream>

enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, okt, nov, dek };

class DATE {
private:
    unsigned dd;
    month mm;
    unsigned yy;

public:
    DATE();
    DATE(unsigned d, month m, unsigned y);
    DATE(const DATE& other); // Конструктор копирования

    void Print(char smb);
    unsigned Valid(unsigned d, month m, unsigned y);
    DATE Sub(DATE what);
};

#endif