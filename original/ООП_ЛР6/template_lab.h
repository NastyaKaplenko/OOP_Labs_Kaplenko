#ifndef TEMPLATE_LAB_H
#define TEMPLATE_LAB_H

#include <iostream>
#include <type_traits> 
#include <cstdio>      // для printf

// Вариативный шаблон 
inline void myPrint() {
    std::cout << std::endl;
}

// Выводит первый аргумент и рекурсивно вызывает себя для остальных
template <typename T, typename... Args>
void myPrint(T first, Args... rest) {
    std::cout << first;
    myPrint(rest...);
}


// Шаблон класса для работы с массивом
template <class T>
class ArrayProcessor {
private:
    T* data;
    int size;

public:
    // Конструктор и деструктор
    ArrayProcessor(T* arr, int n) {
        size = n;
        data = new T[size];
        for (int i = 0; i < size; i++) {
            data[i] = arr[i];
        }
    }

    ~ArrayProcessor() {
        delete[] data;
    }

    // Находит максимальную разницу
    double getMaxDiff(T target) {
        if (size == 0) return 0;
        double maxDiff = 0;
        for (int i = 0; i < size; i++) {
            double diff = (data[i] > target) ? (data[i] - target) : (target - data[i]);
            if (diff > maxDiff) maxDiff = diff;
        }
        return maxDiff;
    }

    // Поиск индекса нужного элемента
    void printAllMostDifferent(T target) {
        if (size == 0) return;
        double maxDiff = getMaxDiff(target);

        // Используем printf для вывода текста
        //printf("Наиболее отличаются элементы с индексами: ");
        myPrint("Наиболее отличаются элементы с индексами: ");  //для вариативного шаблона

        bool first = true;
        for (int i = 0; i < size; i++) {
            double diff = (data[i] > target) ? (data[i] - target) : (target - data[i]);
            if (diff == maxDiff) { //выводим все
                if (!first) printf(", ");

                // Выводим индекс и значение через printf
                if (std::is_floating_point<T>::value) {
                    printf("%d (значение = %g)", i, (double)data[i]);
                }
                else {
                    printf("%d (значение = %d)", i, (int)data[i]);
                }

                first = false;
            }
        }
        printf("\n"); 
    }

    /* Вывод массива (можно тоже переделать на printf, но оставим std::cout)
    void print() {
        for (int i = 0; i < size; i++) {
            std::cout << data[i];
            if (std::is_floating_point<T>::value && data[i] == (int)data[i]) {
                std::cout << ".0";
            }
            std::cout << " ";
        }
        std::cout << std::endl;
    }
};*/

//Вывод массива (переделан на printf)
    void print() {
        for (int i = 0; i < size; i++) {
            if (std::is_floating_point<T>::value) {
                printf("%g ", (double)data[i]);
            } else {
                printf("%d ", (int)data[i]);
            }
        }
        printf("\n"); 
    }
};

#endif
