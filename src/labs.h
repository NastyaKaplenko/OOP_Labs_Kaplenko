#ifndef LABS_H
#define LABS_H

#include <iostream>
#include <iomanip>
#include <fstream>
#include <tuple>
#include <limits>
#include <string>
#include <sstream>
#include <locale>
#include <cstring>
#include <cstdlib>
#include <cmath>

using namespace std;

enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, okt, nov, dek };

// ==================== ЛАБА 1, 4, 5, 7: DATE ====================
class BaseDate {
public:
    virtual void Print(char smb) = 0;
    virtual unsigned Valid(unsigned dd, month mm, unsigned yy) = 0;
    virtual ~BaseDate() {}
};

class DATE : public BaseDate {
private:
    unsigned dd; month mm; unsigned yy;
public:
    DATE(); DATE(unsigned d, month m, unsigned y); DATE(const DATE& other);
    void Print(char smb) override;
    void Print(); void Print(const char* format);
    unsigned Valid(unsigned d, month m, unsigned y) override;
    DATE Sub(DATE what);
    bool operator==(const DATE& other) const;
    friend std::ostream& operator<<(std::ostream& os, const DATE& d);
    void* operator new(size_t size);
    void operator delete(void* p);
    friend std::istream& operator>>(std::istream& is, DATE& d);
};

class DateTime : public DATE {
private:
    unsigned hours, minutes;
public:
    DateTime(unsigned dd, month mm, unsigned yy, unsigned h, unsigned m);
    void Print(char smb) override;
    void PrintTime();
};

// ==================== ЛАБА 2 и 3: INSECT ====================
class Insect {
private:
    char name[50]; int legs; bool wings; char color[30];
public:
    Insect(); Insect(const char* n, int l, bool w, const char* c); Insect(const Insect& other); ~Insect();
    void Init(const char* n, int l, bool w, const char* c);
    const char* GetName() const { return name; }
    int GetLegs() const { return legs; }
    bool HasWings() const { return wings; }
    const char* GetColor() const { return color; }
    void SetName(const char* n); void SetColor(const char* c); void Print() const;
};

int cmpByName(const void* a, const void* b);
int cmpByLegs(const void* a, const void* b);
int cmpByWings(const void* a, const void* b);
int cmpByColor(const void* a, const void* b);

// ==================== ЛАБА 3: ARRAYMERGER ====================
class ArrayMerger {
private:
    int* A; int n; int* B; int m; int* result; int total;
public:
    ArrayMerger(int sizeA, int sizeB); ~ArrayMerger();
    void InputA(); void InputB(); void SortAscendingA(); void SortAscendingB(); void Merge();
    void PrintA() const; void PrintB() const; void PrintResult() const;
};

double AverageOfSlice(double*** tensor, int M, int N, int t);
void PrintTensor(double*** tensor, int M, int N, int K, const char* title);
void InputTensor(double*** tensor, int M, int N, int K, const char* name);
void SortTensorBySliceAverage(double*** tensor, int M, int N, int K);
double*** CreateTensor(int M, int N, int K);
void DeleteTensor(double*** tensor, int M, int N);

// ==================== ЛАБА 5: FRACTION ====================
class Fraction {
private:
    int numerator, denominator;
    void reduce();
public:
    Fraction(); Fraction(int num, int den);
    Fraction operator+(const Fraction& o) const; Fraction operator-(const Fraction& o) const;
    Fraction operator*(const Fraction& o) const; Fraction operator/(const Fraction& o) const;
    Fraction& operator++(); Fraction& operator--(); Fraction operator++(int); Fraction operator--(int);
    friend std::ostream& operator<<(std::ostream& os, const Fraction& f);
    void* operator new(size_t size); void operator delete(void* p);
};

// ==================== ЛАБА 6: ШАБЛОН ====================
template <class T>
class ArrayProcessor {
private:
    T* data; int size;
public:
    ArrayProcessor(T* arr, int n) {
        size = n; data = new T[size];
        for (int i = 0; i < size; i++) data[i] = arr[i];
    }
    ~ArrayProcessor() { delete[] data; }
    void printAllMostDifferent(T target) {
        if (size == 0) return;
        double maxDiff = 0;
        for (int i = 0; i < size; i++) {
            double diff = (data[i] > target) ? (data[i] - target) : (target - data[i]);
            if (diff > maxDiff) maxDiff = diff;
        }
        cout << "Наиболее отличаются элементы с индексами:\n";
        bool first = true;
        for (int i = 0; i < size; i++) {
            double diff = (data[i] > target) ? (data[i] - target) : (target - data[i]);
            if (diff == maxDiff) {
                if (!first) cout << ", ";
                cout << i << " (значение = " << data[i] << ")";
                first = false;
            }
        }
        cout << endl;
    }
    void print() {
        for (int i = 0; i < size; i++) cout << data[i] << " ";
        cout << endl;
    }
};

// ==================== ЛАБА 7: STREAMDEMO ====================
class Manip {
public:
    int width; int precision; char fill; bool useHex;
    Manip(int w, int p, char f, bool h) : width(w), precision(p), fill(f), useHex(h) {}
    friend std::ostream& operator<<(std::ostream& os, const Manip& m);
};

class StreamDemo {
private:
    float f1, f2; int i; char c1, c2;
public:
    std::tuple<float, float, int, char, char> getFields() const { return std::make_tuple(f1, f2, i, c1, c2); }
    void setFields(float nf1, float nf2, int ni, char nc1, char nc2) { f1 = nf1; f2 = nf2; i = ni; c1 = nc1; c2 = nc2; }
    friend std::istream& operator>>(std::istream& is, StreamDemo& obj);
    friend std::ostream& operator<<(std::ostream& os, const StreamDemo& obj);
};

#endif
