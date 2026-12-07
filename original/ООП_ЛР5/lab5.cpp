#include "lab5.h"
#include <iostream>
#include <cstdlib>
#include <cstddef>

// Конструктор 1
DATE::DATE(unsigned d, month m, unsigned y) {
    dd = d;
    mm = m;
    yy = y;
}

// Конструктор 12
DATE::DATE() {
    dd = 1;
    mm = jan;
    yy = 1;
}

// Метод Print 3
void DATE::Print(char smb) {
    std::cout << dd << smb << mm << smb << yy;
}

// Метод Valid 10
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

// Перегрузка Print без параметров (разделитель — точка)
void DATE::Print() {
    std::cout << dd << "." << mm << "." << yy;
}

// Перегрузка Print со строкой-разделителем
void DATE::Print(const char* format) {
    std::cout << dd << format << mm << format << yy;
}

// Перегрузка оператора ==
bool DATE::operator==(const DATE& other) const {
    return (dd == other.dd && mm == other.mm && yy == other.yy);
}

// Перегрузка оператора <<
std::ostream& operator<<(std::ostream& os, const DATE& d) {
    os << d.dd << "-" << d.mm << "-" << d.yy;
    return os;
}

void* DATE::operator new(size_t size) {
    std::cout << "Выделяем " << size << " байт для DATE\n";
    void* p = malloc(size);
    return p;
}

void DATE::operator delete(void* p) {
    std::cout << "Освобождаем память DATE\n";
    free(p);
}

//Проверка перегрузки функций
int func(int a, int b) {
    std::cout << "func(int, int) = ";
    return a + b;
}

int func(int a) {
    std::cout << "func(int) = ";
    return a * 2;
}

int func(float a, float b) {
    std::cout << "func(float, float) = ";
    return (int)(a + b);
}

/*float func(int a, int b) {
    return (float)(a + b);
}
*/