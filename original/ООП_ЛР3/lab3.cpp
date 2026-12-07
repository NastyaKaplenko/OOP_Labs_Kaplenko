#define _CRT_SECURE_NO_WARNINGS
#include "lab3.h"


// === Реализация класса Insect ===
// Конструктор по умолчанию
Insect::Insect() {
    strcpy(name, "Безымянное");
    legs = 0;
    wings = false;
    strcpy(color, "неизвестный");
}

// Конструктор с параметрами
Insect::Insect(const char* n, int l, bool w, const char* c) {
    strncpy(name, n, 49);  name[49] = '\0';
    legs = l;
    wings = w;
    strncpy(color, c, 29); color[29] = '\0';
}

// Конструктор копирования
Insect::Insect(const Insect& other) {
    strcpy(name, other.name);
    legs = other.legs;
    wings = other.wings;
    strcpy(color, other.color);
}

Insect::~Insect() {}

void Insect::SetName(const char* n) {
    strncpy(name, n, 49); name[49] = '\0';
}

void Insect::SetColor(const char* c) {
    strncpy(color, c, 29); color[29] = '\0';
}

void Insect::Print() const {
    cout << "Насекомое: " << name
        << " | Кол-во ног: " << legs
        << " | Крылья: " << (wings ? "есть" : "нет")
        << " | Цвет: " << color
        << endl;
}

// === Реализация класса ArrayMerger ===
// Конструктор
ArrayMerger::ArrayMerger(int sizeA, int sizeB) {
    n = sizeA;
    m = sizeB;
    total = n + m;

    A = new int[n];        
    B = new int[m];        
    result = new int[total];   
}

// Деструктор
ArrayMerger::~ArrayMerger() {
    delete[] A;
    delete[] B;
    delete[] result;
}

void ArrayMerger::InputA() {
    cout << "Введите " << n << " элементов массива A:\n";
    for (int i = 0; i < n; i++) {
        cout << "A[" << i << "] = ";
        cin >> A[i];
    }
}

void ArrayMerger::InputB() {
    cout << "Введите " << m << " элементов массива B:\n";
    for (int i = 0; i < m; i++) {
        cout << "B[" << i << "] = ";
        cin >> B[i];
    }
}

// Сортировка массива A по возрастанию
void ArrayMerger::SortAscendingA() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (A[j] > A[j + 1]) {
                // меняем местами
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
            }
        }
    }
}

// Сортировка массива B по возрастанию
void ArrayMerger::SortAscendingB() {
    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < m - 1 - i; j++) {
            if (B[j] > B[j + 1]) {
                int temp = B[j];
                B[j] = B[j + 1];
                B[j + 1] = temp;
            }
        }
    }
}

// Слияние двух отсортированных по возрастанию массивов
void ArrayMerger::Merge() {
    int i = n - 1;  
    int j = m - 1; 
    int k = 0;       

    while (i >= 0 && j >= 0) {
        if (A[i] >= B[j]) {
            result[k] = A[i];   
            i--;
        }
        else {
            result[k] = B[j];   
            j--;
        }
        k++;
    }

    while (i >= 0) {
        result[k] = A[i];
        i--;
        k++;
    }

    while (j >= 0) {
        result[k] = B[j];
        j--;
        k++;
    }
}

void ArrayMerger::PrintA() const {
    cout << "Массив A: ";
    for (int i = 0; i < n; i++)
        cout << A[i] << " ";
    cout << endl;
}

void ArrayMerger::PrintB() const {
    cout << "Массив B: ";
    for (int i = 0; i < m; i++)
        cout << B[i] << " ";
    cout << endl;
}

void ArrayMerger::PrintResult() const {
    cout << "Результат (по убыванию): ";
    for (int i = 0; i < total; i++)
        cout << result[i] << " ";
    cout << endl;
}
   