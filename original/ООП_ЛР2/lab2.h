#pragma once
#ifndef LAB2_H
#define LAB2_H

#include <iostream>
#include <cstring>
using namespace std;

// Класс, описывающий насекомое
class Insect {
private:
    char name[50];     
    int  legs;      
    bool wings;      
    char color[30];

public:
    Insect();
    Insect(const char* n, int l, bool w, const char* c);
    Insect(const Insect& other);
    ~Insect();

    // Инициализируем конструктор дла calloc
    void Init(const char* n, int l, bool w, const char* c);

    const char* GetName()  const { return name; }
    int         GetLegs()  const { return legs; }
    bool        HasWings() const { return wings; }
    const char* GetColor() const { return color; }

    void SetName(const char* n);
    void SetLegs(int l) { legs = l; }
    void SetWings(bool w) { wings = w; }
    void SetColor(const char* c);

    void Print() const;
};

#endif
