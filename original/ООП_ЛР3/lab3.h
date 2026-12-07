#ifndef LAB3_H
#define LAB3_H

#include <iostream>
#include <cstring>
using namespace std;

// Класс 1: Insect (ЛР2)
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

// Класс 2: ArrayMerger (ЛР3)
class ArrayMerger {
private:
    int* A;       
    int  n;         
    int* B;         
    int  m;         
    int* result;    
    int  total;    

public:
    ArrayMerger(int sizeA, int sizeB);
    ~ArrayMerger();

    void InputA();              
    void InputB();              
    void SortAscendingA();      
    void SortAscendingB();      
    void Merge();               

    void PrintA()      const;
    void PrintB()      const;
    void PrintResult() const;
};

#endif
