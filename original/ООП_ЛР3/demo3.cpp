/*#define _CRT_SECURE_NO_WARNINGS
#include "lab3.h"
#include <clocale>
#include <cstring>

// Сортировка насекомых
int cmpByName(const void* a, const void* b) {
    Insect* ia = *(Insect***)a;
    Insect* ib = *(Insect**)b;
    return strcmp(ia->GetName(), ib->GetName());
}

int cmpByLegs(const void* a, const void* b) {
    Insect* ia = *(Insect**)a;
    Insect* ib = *(Insect**)b;
    return ia->GetLegs() - ib->GetLegs();
}

int cmpByWings(const void* a, const void* b) {
    Insect* ia = *(Insect**)a;
    Insect* ib = *(Insect**)b;
    return (ib->HasWings() ? 1 : 0) - (ia->HasWings() ? 1 : 0);
}

int cmpByColor(const void* a, const void* b) {
    Insect* ia = *(Insect**)a;
    Insect* ib = *(Insect**)b;
    return strcmp(ia->GetColor(), ib->GetColor());
}

// ЛР2 через new и delete
void RunPartA() {
    cout << "\n========== ЧАСТЬ А: ЛР2 через new/delete ==========\n" << endl;

    const int N = 7;

    Insect** insects = new Insect * [N];

    insects[0] = new Insect("Комар", 6, true, "коричневый");
    insects[1] = new Insect("Муравей", 3, false, "черный");
    insects[2] = new Insect("Бабочка", 5, true, "красный");
    insects[3] = new Insect("Стрекоза", 9, true, "синий");
    insects[4] = new Insect("Пчела", 4, true, "желто-черный");
    insects[5] = new Insect("Майский жук", 6, true, "коричневый");
    insects[6] = new Insect("Паук", 8, false, "черный");

    cout << "=== Исходный массив насекомых ===" << endl;
    for (int i = 0; i < N; i++) {
        cout << i + 1 << ") ";
        insects[i]->Print();
    }
    cout << endl;

    int flyCount = 0;
    for (int i = 0; i < N; i++)
        if (insects[i]->HasWings()) flyCount++;

    // Новый массив указателей через new
    Insect** flying = new Insect * [flyCount];

    int k = 0;
    for (int i = 0; i < N; i++) {
        if (insects[i]->HasWings()) {
            flying[k] = insects[i];   // копируем адрес
            k++;
        }
    }

    cout << "=== Массив указателей на летающих насекомых ===" << endl;
    for (int i = 0; i < flyCount; i++) {
        cout << i + 1 << ") ";
        flying[i]->Print();
    }
    cout << endl;

    int choice = -1;

        while (choice != 5) {
            cout << "=== Выберите признак сортировки массива ===" << endl;
            cout << "1. По имени (по алфавиту)" << endl;
            cout << "2. По количеству ног (от меньшего к большему)" << endl;
            cout << "3. По наличию крыльев (сначала с крыльями)" << endl;
            cout << "4. По цвету (по алфавиту)" << endl;
            cout << "5. Выход (завершить сортировку)" << endl;
            cout << "Ваш выбор: ";

            cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nНеверный ввод.\n" << endl;
            choice = -1;
            continue;
        }

        switch (choice) {
        case 1: qsort(insects, N, sizeof(Insect*), cmpByName);  break;
        case 2: qsort(insects, N, sizeof(Insect*), cmpByLegs);  break;
        case 3: qsort(insects, N, sizeof(Insect*), cmpByWings); break;
        case 4: qsort(insects, N, sizeof(Insect*), cmpByColor); break;
        case 0: break;
        default: cout << "\nНеверный выбор." << endl; break;
        }

        if (choice >= 1 && choice <= 4) {
            for (int i = 0; i < N; i++) {
                cout << i + 1 << ") ";
                insects[i]->Print();
            }
            cout << endl;
        }
    }

    // Ссылочный указатель
    cout << "=== Изменение объекта через указатель ===" << endl;
    insects[0]->SetColor("серебристый");
    cout << "  insects[0]: "; insects[0]->Print();
    cout << "  flying[0]:  "; flying[0]->Print();
    cout << endl;

    for (int i = 0; i < N; i++)
        delete insects[i];     

    delete[] insects;           
    delete[] flying;           

    cout << "Память части А освобождена.\n" << endl;
}

// === ЛР3 ===
void RunPartB() {
    cout << "\n========== ЧАСТЬ Б: слияние двух массивов ==========\n" << endl;

    int n, m, k;
    cout << "Введите размер первого массива N: ";
    cin >> n;
    cout << "Введите размер второго массива M: ";
    cin >> m;

    if (n <= 0 || m <= 0) {
        cout << "Ошибка: размеры должны быть положительными." << endl;
        return;
    }

    // Создаём объект класса ArrayMerger 
    ArrayMerger merger(n, m);

    cout << endl;
    merger.InputA();
    cout << endl;
    merger.InputB();

    cout << "\nВведённые массивы (в порядке ввода):" << endl;
    merger.PrintA();
    merger.PrintB();

    // Автоматическая сортировка
    merger.SortAscendingA();
    merger.SortAscendingB();

    cout << "\nПосле сортировки по возрастанию:" << endl;
    merger.PrintA();
    merger.PrintB();

    // Слияние по убыванию
    merger.Merge();

    cout << endl;
    merger.PrintResult();

    cout << "\nПамять части Б освобождена.\n" << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int choice = -1;
    while (choice != 0) {
        cout << "========== ЛАБОРАТОРНАЯ РАБОТА 3 ==========\n" << endl;
        cout << "1 - ЧАСТЬ А: ЛР2 через new/delete" << endl;
        cout << "2 - ЧАСТЬ Б: слияние двух массивов" << endl;
        cout << "0 - Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Неверный ввод.\n" << endl;
            choice = -1;
            continue;
        }

        switch (choice) {
        case 1: RunPartA(); break;
        case 2: RunPartB(); break;
        case 0: cout << "Выход." << endl; break;
        default: cout << "Неверный выбор." << endl; break;
        }
    }

    return 0;
}
*/


#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <clocale>
using namespace std;


// Среднее значение всех элементов слоя tensor[*][*][t]
double AverageOfSlice(double*** tensor, int M, int N, int t) {
    double sum = 0.0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            sum += tensor[i][j][t];
    return sum / (M * N);
}

// Вывод тензора
void PrintTensor(double*** tensor, int M, int N, int K, const char* title) {
    cout << "=== " << title << " ===" << endl;

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            cout << "[" << i << "][" << j << "]: ";
            for (int t = 0; t < K; t++)
                cout << tensor[i][j][t] << " ";
            cout << endl;
        }
    }

    cout << "Средние по слоям: ";
    for (int t = 0; t < K; t++)
        cout << "t=" << t << ": " << AverageOfSlice(tensor, M, N, t) << "  ";
    cout << endl << endl;
}

// Ввод тензора — по строкам (K чисел через пробел)
void InputTensor(double*** tensor, int M, int N, int K, const char* name) {
    cout << "Введите тензор " << name
        << " (" << M << "x" << N << "x" << K << "):" << endl;
    cout << "Вводите " << K << " чисел через пробел в каждой строке." << endl;

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            cout << "Строка [" << i << "][" << j << "]: ";
            for (int t = 0; t < K; t++)
                cin >> tensor[i][j][t];
        }
    }
}

// Сортировка слоёв тензора по среднему (пузырьковая)
void SortTensorBySliceAverage(double*** tensor, int M, int N, int K) {
    for (int a = 0; a < K - 1; a++) {
        for (int b = 0; b < K - 1 - a; b++) {
            double avg1 = AverageOfSlice(tensor, M, N, b);
            double avg2 = AverageOfSlice(tensor, M, N, b + 1);

            if (avg1 > avg2) {
                for (int i = 0; i < M; i++)
                    for (int j = 0; j < N; j++) {
                        double tmp = tensor[i][j][b];
                        tensor[i][j][b] = tensor[i][j][b + 1];
                        tensor[i][j][b + 1] = tmp;
                    }
            }
        }
    }
}

// Создание пустого тензора M × N × K
double*** CreateTensor(int M, int N, int K) {
    double*** tensor = new double** [M];
    for (int i = 0; i < M; i++) {
        tensor[i] = new double* [N];
        for (int j = 0; j < N; j++)
            tensor[i][j] = new double[K]();
    }
    return tensor;
}


// Освобождение памяти тензора
void DeleteTensor(double*** tensor, int M, int N) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++)
            delete[] tensor[i][j];
        delete[] tensor[i];
    }
    delete[] tensor;
}


int main() {
    setlocale(LC_ALL, "Russian");

    cout << "========== ТЕНЗОРЫ (double***) ==========\n" << endl;

    // Ввод размеров
    int M, N, K1, K2;
    cout << "Введите M (количество плоскостей): ";
    cin >> M;
    cout << "Введите N (количество строк в плоскости): ";
    cin >> N;
    cout << "Введите K1 (длина первого тензора): ";
    cin >> K1;
    cout << "Введите K2 (длина второго тензора): ";
    cin >> K2;

    if (M <= 0 || N <= 0 || K1 <= 0 || K2 <= 0) {
        cout << "Ошибка: размеры должны быть положительными." << endl;
        return 1;
    }

    // Создание двух тензоров
    double*** tensor1 = CreateTensor(M, N, K1);
    double*** tensor2 = CreateTensor(M, N, K2);

    // Ввод тензоров
    cout << endl;
    InputTensor(tensor1, M, N, K1, "1");
    cout << endl;
    InputTensor(tensor2, M, N, K2, "2");

    // Вывод исходных тензоров
    cout << endl;
    PrintTensor(tensor1, M, N, K1, "Первый тензор (K1)");
    PrintTensor(tensor2, M, N, K2, "Второй тензор (K2)");

    // Сортировка слоёв
    SortTensorBySliceAverage(tensor1, M, N, K1);
    SortTensorBySliceAverage(tensor2, M, N, K2);

    cout << "После сортировки слоёв по среднему (от меньшего к большему):" << endl;
    PrintTensor(tensor1, M, N, K1, "Первый тензор (отсортирован)");
    PrintTensor(tensor2, M, N, K2, "Второй тензор (отсортирован)");

    // Объединение
    int K3 = K1 + K2;
    double*** result = CreateTensor(M, N, K3);

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            for (int t = 0; t < K1; t++)
                result[i][j][t] = tensor1[i][j][t];

            for (int t = 0; t < K2; t++)
                result[i][j][K1 + t] = tensor2[i][j][t];
        }
    }

    SortTensorBySliceAverage(result, M, N, K3); //сортировка двух тензоров

    cout << endl;
    PrintTensor(result, M, N, K3, "Результат: тензор MxNx(K1+K2)");


    // Освобождение памяти
    DeleteTensor(tensor1, M, N);
    // DeleteTensor(tensor1, M, N);
    DeleteTensor(tensor2, M, N);
    DeleteTensor(result, M, N);

    cout << "Память освобождена.\n" << endl;


    // Провекра delete nullptr и двойной delete nullptr
    cout << "Проверка delete nullptr" << endl;
    double* p = nullptr;        
    delete p;                  
    cout << "1-й delete p (p = nullptr)" << endl;

    delete p;                   
    cout << "2-й delete p (p = nullptr)" << endl;
    cout << "Вывод: delete nullptr безопасен, можно вызывать многократно." << endl << endl;

    return 0;
}