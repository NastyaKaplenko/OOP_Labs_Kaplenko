#include "lab2.h"
#include <clocale>
#include <cstdlib>
#include <cstring>

// Сортировка по имени (по алфавиту)
int cmpByName(const void* a, const void* b) {
    Insect* ia = *(Insect**)a;
    Insect* ib = *(Insect**)b;
    return strcmp(ia->GetName(), ib->GetName());
}

// Сортировка по количеству ног (от меньшего к большему)
int cmpByLegs(const void* a, const void* b) {
    Insect* ia = *(Insect**)a;
    Insect* ib = *(Insect**)b;
    return ia->GetLegs() - ib->GetLegs();
}

// Сортировка по наличию крыльев (сначала с крыльями, потом без)
int cmpByWings(const void* a, const void* b) {
    Insect* ia = *(Insect**)a;
    Insect* ib = *(Insect**)b;
    return (ib->HasWings() ? 1 : 0) - (ia->HasWings() ? 1 : 0);
}

// Сортировка по цвету (по алфавиту)
int cmpByColor(const void* a, const void* b) {
    Insect* ia = *(Insect**)a;
    Insect* ib = *(Insect**)b;
    return strcmp(ia->GetColor(), ib->GetColor());
}

int main() {
    setlocale(LC_ALL, "Russian");

    const int N = 7;

    // Массив указателей через calloc
    Insect** insects = (Insect**)calloc(N, sizeof(Insect*));

    // Создаём объекты через calloc + Init
    insects[0] = (Insect*)calloc(1, sizeof(Insect));
    insects[0]->Init("Комар", 6, true, "коричневый");

    insects[1] = (Insect*)calloc(1, sizeof(Insect));
    insects[1]->Init("Муравей", 3, false, "черный");

    insects[2] = (Insect*)calloc(1, sizeof(Insect));
    insects[2]->Init("Бабочка", 5, true, "красный");

    insects[3] = (Insect*)calloc(1, sizeof(Insect));
    insects[3]->Init("Стрекоза", 9, true, "синий");

    insects[4] = (Insect*)calloc(1, sizeof(Insect));
    insects[4]->Init("Пчела", 4, true, "желто-черный");

    insects[5] = (Insect*)calloc(1, sizeof(Insect));
    insects[5]->Init("Майский жук", 6, true, "коричневый");

    insects[6] = (Insect*)calloc(1, sizeof(Insect));
    insects[6]->Init("Паук", 8, false, "черный");

    cout << "=== Исходный массив насекомых ===" << endl;
    for (int i = 0; i < N; i++) {
        cout << i + 1 << ") ";
        insects[i]->Print();
    }
    cout << endl;

    // Новый массив указателей на летающих
    int flyCount = 0;
    for (int i = 0; i < N; i++)
        if (insects[i]->HasWings()) flyCount++;

    Insect** flying = (Insect**)calloc(flyCount, sizeof(Insect*));

    int k = 0;
    for (int i = 0; i < N; i++) {
        if (insects[i]->HasWings()) {
            flying[k] = insects[i];   //копируем адрес, а не объект
            k++;
        }
    }

    cout << "=== Массив указателей на летающих насекомых ===" << endl;
    for (int i = 0; i < flyCount; i++) {
        cout << i + 1 << ") ";
        flying[i]->Print();
    }
    cout << endl;

    // Демонстрация изменения через указатель
    cout << "=== Изменение объекта через указатель ===" << endl;
    insects[0]->SetColor("серебристый");
    cout << "После insects[0]->SetColor(\"серебристый\"):" << endl;
    cout << "  insects[0]: "; insects[0]->Print();
    cout << "  flying[0]:  "; flying[0]->Print();
    cout << endl;

    // Цикл сортировки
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

        // Вывод ошибки
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nНеверный ввод. Попробуйте снова.\n" << endl;
            choice = -1;
            continue;
        }

        // Сортировка через qsort
        switch (choice) {
        case 1:
            qsort(insects, N, sizeof(Insect*), cmpByName);
            cout << "\n=== Весь массив отсортирован по имени ===" << endl;
            break;
        case 2:
            qsort(insects, N, sizeof(Insect*), cmpByLegs);
            cout << "\n=== Весь массив отсортирован по количеству ног ===" << endl;
            break;
        case 3:
            qsort(insects, N, sizeof(Insect*), cmpByWings);
            cout << "\n=== Весь массив отсортирован по наличию крыльев ===" << endl;
            break;
        case 4:
            qsort(insects, N, sizeof(Insect*), cmpByColor);
            cout << "\n=== Весь массив отсортирован по цвету ===" << endl;
            break;
        case 0:
            cout << "\n=== Выход из сортировки ===" << endl;
            break;
        default:
            cout << "\nНеверный выбор. Сортировка не выполнена." << endl;
            break;
        }

        // Вывод результата сортировки
        if (choice >= 1 && choice <= 4) {
            for (int i = 0; i < N; i++) {
                cout << i + 1 << ") ";
                insects[i]->Print();
            }
            cout << endl;
        }
    }

    // Освобождение памяти через free
    for (int i = 0; i < N; i++) {
        insects[i]->~Insect();
        free(insects[i]);
    }
    free(insects);
    free(flying);

    cout << "Память освобождена." << endl;
    return 0;
}
