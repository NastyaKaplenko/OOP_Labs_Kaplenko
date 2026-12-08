#include "labs.h"

// ==================== ЛАБА 1 ====================
void runLab1() {
    cout << "\n=== Демонстрация класса DATE (Вариант 7) ===\n\n";
    cout << "0. Конструктор копирования:\n";
    DATE original(14, may, 2026);
    DATE copy(original);
    cout << "   Оригинал: "; original.Print('-'); cout << "\n";
    cout << "   Копия: "; copy.Print('-'); cout << "\n\n";

    cout << "Введите три даты в формате: ДД ММ ГГГГ\n(месяц: 1-январь, 2-февраль, ..., 12-декабрь)\n\n";

    DATE date1, date2, date3;
    cout << "Дата 1: "; cin >> date1;
    cout << "Дата 2: "; cin >> date2;
    cout << "Дата 3: "; cin >> date3;

    cout << "\nВведенные даты:\n";
    cout << "   Дата 1: " << date1 << "\n";
    cout << "   Дата 2: " << date2 << "\n";
    cout << "   Дата 3: " << date3 << "\n\n";

    cout << "1. Метод Print (№3) - вывод с разными разделителями:\n";
    cout << "   Дата 1 с разделителем '-': "; date1.Print('-'); cout << "\n";
    cout << "   Дата 2 с разделителем '/': "; date2.Print('/'); cout << "\n";
    cout << "   Дата 3 с разделителем '.': "; date3.Print('.'); cout << "\n\n";

    cout << "2. Метод Sub (№8) - вычитание дат:\n";
    cout << "   Дата 1: " << date1 << "\n";
    cout << "   Дата 3: " << date3 << "\n";
    DATE diff = date1.Sub(date3);
    cout << "   Результат (Дата 1 - Дата 3): " << diff << "\n\n";

    cout << "3. Метод Valid (10) - проверка дат:\n";
    cout << "   Проверка введенной даты 1: " << (date1.Valid(1, jan, 1) ? "Валидна" : "Невалидна") << "\n"; // пример
    cout << "   Проверка неправильной даты (32.01.2000): " << (date1.Valid(32, jan, 2000) ? "Валидна" : "Невалидна") << "\n";
    cout << "   Проверка 29.02.2023 (невисокосный): " << (date1.Valid(29, feb, 2023) ? "Валидна" : "Невалидна") << "\n";
    cout << "   Проверка 29.02.2024 (високосный): " << (date1.Valid(29, feb, 2024) ? "Валидна" : "Невалидна") << "\n";
}

// ==================== ЛАБА 2 ====================
void runLab2() {
    cout << "\n=== Исходный массив насекомых ===\n";
    const int N = 7;
    Insect** insects = (Insect**)calloc(N, sizeof(Insect*));

    insects[0] = (Insect*)calloc(1, sizeof(Insect)); insects[0]->Init("Комар", 6, true, "коричневый");
    insects[1] = (Insect*)calloc(1, sizeof(Insect)); insects[1]->Init("Муравей", 3, false, "черный");
    insects[2] = (Insect*)calloc(1, sizeof(Insect)); insects[2]->Init("Бабочка", 5, true, "красный");
    insects[3] = (Insect*)calloc(1, sizeof(Insect)); insects[3]->Init("Стрекоза", 9, true, "синий");
    insects[4] = (Insect*)calloc(1, sizeof(Insect)); insects[4]->Init("Пчела", 4, true, "желто-черный");
    insects[5] = (Insect*)calloc(1, sizeof(Insect)); insects[5]->Init("Майский жук", 6, true, "коричневый");
    insects[6] = (Insect*)calloc(1, sizeof(Insect)); insects[6]->Init("Паук", 8, false, "черный");

    for (int i = 0; i < N; i++) { cout << i + 1 << ") "; insects[i]->Print(); }
    cout << "\n=== Массив указателей на летающих насекомых ===\n";

    int flyCount = 0; for (int i = 0; i < N; i++) if (insects[i]->HasWings()) flyCount++;
    Insect** flying = (Insect**)calloc(flyCount, sizeof(Insect*));
    int k = 0; for (int i = 0; i < N; i++) if (insects[i]->HasWings()) flying[k++] = insects[i];
    for (int i = 0; i < flyCount; i++) { cout << i + 1 << ") "; flying[i]->Print(); }

    cout << "\n=== Изменение объекта через указатель ===\n";
    insects[0]->SetColor("серебристый");
    cout << "После insects[0]->SetColor(\"серебристый\"):\n  insects[0]: "; insects[0]->Print();
    cout << "  flying[0]:  "; flying[0]->Print();

    int choice = -1;
    while (choice != 5) {
        cout << "\n=== Выберите признак сортировки массива ===\n";
        cout << "1. По имени\n2. По количеству ног\n3. По крыльям\n4. По цвету\n5. Выход\nВаш выбор: ";
        cin >> choice;
        if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); continue; }

        switch (choice) {
        case 1: qsort(insects, N, sizeof(Insect*), cmpByName); break;
        case 2: qsort(insects, N, sizeof(Insect*), cmpByLegs); break;
        case 3: qsort(insects, N, sizeof(Insect*), cmpByWings); break;
        case 4: qsort(insects, N, sizeof(Insect*), cmpByColor); break;
        }
        if (choice >= 1 && choice <= 4) {
            for (int i = 0; i < N; i++) { cout << i + 1 << ") "; insects[i]->Print(); }
        }
    }
    for (int i = 0; i < N; i++) { insects[i]->~Insect(); free(insects[i]); }
    free(insects); free(flying);
}

// ==================== ЛАБА 3 ====================
void runLab3() {
    int choice = -1;
    while (choice != 0) {
        cout << "========== ЛАБОРАТОРНАЯ РАБОТА 3 ==========\n" << endl;
        cout << "1 - ЛР2 через new/delete (Насекомые)" << endl;
        cout << "2 - Слияние двух массивов (ArrayMerger)" << endl;
        cout << "3 - Тензоры" << endl;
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
        case 1: {
            // ЧАСТЬ А: Насекомые + Сортировка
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
            for (int i = 0; i < N; i++) { cout << i + 1 << ") "; insects[i]->Print(); }
            cout << endl;

            int flyCount = 0;
            for (int i = 0; i < N; i++) if (insects[i]->HasWings()) flyCount++;

            Insect** flying = new Insect * [flyCount];
            int k = 0;
            for (int i = 0; i < N; i++) {
                if (insects[i]->HasWings()) { flying[k] = insects[i]; k++; }
            }

            cout << "=== Массив указателей на летающих насекомых ===" << endl;
            for (int i = 0; i < flyCount; i++) { cout << i + 1 << ") "; flying[i]->Print(); }
            cout << endl;

            int sortChoice = -1;
            while (sortChoice != 5) {
                cout << "=== Выберите признак сортировки массива ===" << endl;
                cout << "1. По имени (по алфавиту)" << endl;
                cout << "2. По количеству ног (от меньшего к большему)" << endl;
                cout << "3. По наличию крыльев (сначала с крыльями)" << endl;
                cout << "4. По цвету (по алфавиту)" << endl;
                cout << "5. Выход (завершить сортировку)" << endl;
                cout << "Ваш выбор: ";
                cin >> sortChoice;

                if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); continue; }

                switch (sortChoice) {
                case 1: qsort(insects, N, sizeof(Insect*), cmpByName);  break;
                case 2: qsort(insects, N, sizeof(Insect*), cmpByLegs);  break;
                case 3: qsort(insects, N, sizeof(Insect*), cmpByWings); break;
                case 4: qsort(insects, N, sizeof(Insect*), cmpByColor); break;
                }

                if (sortChoice >= 1 && sortChoice <= 4) {
                    for (int i = 0; i < N; i++) { cout << i + 1 << ") "; insects[i]->Print(); }
                    cout << endl;
                }
            }

            cout << "=== Изменение объекта через указатель ===" << endl;
            insects[0]->SetColor("серебристый");
            cout << "  insects[0]: "; insects[0]->Print();
            cout << "  flying[0]:  "; flying[0]->Print();

            for (int i = 0; i < N; i++) delete insects[i];
            delete[] insects;
            delete[] flying;
            cout << "Память части А освобождена.\n" << endl;
            break;
        }
        case 2: {
            // ЧАСТЬ Б: Слияние массивов
            cout << "\n========== ЧАСТЬ Б: слияние двух массивов ==========\n" << endl;
            int n, m;
            cout << "Введите размер первого массива N: "; cin >> n;
            cout << "Введите размер второго массива M: "; cin >> m;
            if (n <= 0 || m <= 0) { cout << "Ошибка размеров" << endl; break; }
            ArrayMerger merger(n, m);
            merger.InputA(); merger.InputB();
            cout << "\nВведённые массивы:" << endl;
            merger.PrintA(); merger.PrintB();
            merger.SortAscendingA(); merger.SortAscendingB();
            cout << "\nПосле сортировки:" << endl;
            merger.PrintA(); merger.PrintB();
            merger.Merge();
            cout << endl; merger.PrintResult();
            break;
        }
        case 3: {
            // ЧАСТЬ В: Тензоры
            cout << "\n========== ЧАСТЬ В: ТЕНЗОРЫ ==========\n" << endl;
            int M, N, K1, K2;
            cout << "Введите M, N, K1, K2: "; cin >> M >> N >> K1 >> K2;
            double*** tensor1 = CreateTensor(M, N, K1);
            double*** tensor2 = CreateTensor(M, N, K2);
            cout << "\n"; InputTensor(tensor1, M, N, K1, "1");
            cout << "\n"; InputTensor(tensor2, M, N, K2, "2");
            cout << "\n"; PrintTensor(tensor1, M, N, K1, "Тензор 1");
            DeleteTensor(tensor1, M, N); DeleteTensor(tensor2, M, N);
            break;
        }
        case 0: cout << "Выход." << endl; break;
        default: cout << "Неверный выбор." << endl; break;
        }
    }
}

// ==================== ЛАБА 4 ====================
void runLab4() {
    cout << "=== Вариант 7 (класс DATE) ===\n\n";

    cout << "0. Абстрактный класс BaseDate:\n";
    BaseDate* basePtr;
    DATE dateA(14, may, 2026);
    DateTime dtA(14, may, 2026, 15, 30);

    basePtr = &dateA;
    cout << "basePtr указывает на DATE:     "; basePtr->Print('-'); cout << "\n";
    basePtr = &dtA;
    cout << "basePtr указывает на DateTime: "; basePtr->Print(' '); cout << "\n\n";

    cout << "0.1. Конструктор копирования:\n";
    DATE original(14, may, 2026);
    DATE copy(original);
    cout << "Оригинал: "; original.Print('-'); cout << "\n";
    cout << "Копия:    "; copy.Print('-'); cout << "\n\n";

    cout << "Введите три даты в формате: ДД ММ ГГГГ\n\n";
    DATE date1, date2, date3;
    cout << "Дата 1: "; cin >> date1;
    cout << "Дата 2: "; cin >> date2;
    cout << "Дата 3: "; cin >> date3;

    cout << "\nВведенные даты:\n";
    cout << "   Дата 1: " << date1 << "\n   Дата 2: " << date2 << "\n   Дата 3: " << date3 << "\n\n";

    cout << "1. Метод Print (№3) - вывод с разными разделителями:\n";
    cout << "   Дата 1 с разделителем '-': "; date1.Print('-'); cout << "\n";
    cout << "   Дата 2 с разделителем '/': "; date2.Print('/'); cout << "\n";
    cout << "   Дата 3 с разделителем '.': "; date3.Print('.'); cout << "\n\n";

    cout << "2. Метод Sub (№8) - вычитание дат:\n";
    cout << "   Дата 1: " << date1 << "\n   Дата 3: " << date3 << "\n";
    DATE diff = date1.Sub(date3);
    cout << "   Результат (Дата 1 - Дата 3): " << diff << "\n\n";

    cout << "3. Метод Valid (№10) - проверка дат:\n";
    cout << "   Проверка введенной даты 1: " << (date1.Valid(1, jan, 1) ? "Валидна" : "Невалидна") << "\n"; // заглушка
    cout << "   Проверка неправильной даты (32.01.2000): " << (date1.Valid(32, jan, 2000) ? "Валидна" : "Невалидна") << "\n";
    cout << "   Проверка 29.02.2023: " << (date1.Valid(29, feb, 2023) ? "Валидна" : "Невалидна") << "\n";
    cout << "   Проверка 29.02.2024: " << (date1.Valid(29, feb, 2024) ? "Валидна" : "Невалидна") << "\n\n";

    cout << "========================================\n";
    cout << "4. Демонстрация виртуальных функций\n";
    cout << "========================================\n\n";
    DateTime dt1(14, may, 2026, 15, 30);
    cout << "Создан объект DateTime: "; dt1.Print('-'); cout << "\n";
    cout << "Время: "; dt1.PrintTime(); cout << "\n\n";

    cout << "4.1. Прямой вызов (без полиморфизма):\n";
    cout << "   date1.Print('-'): "; date1.Print('-'); cout << "\n";
    cout << "   dt1.Print('-'):   "; dt1.Print('-'); cout << "\n\n";

    cout << "4.2. Через указатель на базовый класс (полиморфизм):\n";
    DATE* ptr;
    ptr = &date1; cout << "   ptr -> DATE:      "; ptr->Print('-'); cout << "\n";
    ptr = &dt1;   cout << "   ptr -> DateTime:  "; ptr->Print('-'); cout << "\n\n";

    cout << "4.3. Через ссылку на базовый класс (полиморфизм):\n";
    DATE& ref1 = date1; DATE& ref2 = dt1;
    cout << "   ref -> DATE:      "; ref1.Print('-'); cout << "\n";
    cout << "   ref -> DateTime:  "; ref2.Print('-'); cout << "\n\n";

    cout << "5. Проверка dynamic_cast\n";
    BaseDate* dates[3];
    dates[0] = new DATE(14, may, 2026);
    dates[1] = new DateTime(1, jan, 2000, 12, 30);
    dates[2] = new DATE(5, mar, 2024);

    for (int i = 0; i < 3; i++) {
        cout << "dates[" << i << "] -> "; dates[i]->Print('-');
        DateTime* dtPtr = dynamic_cast<DateTime*>(dates[i]);
        if (dtPtr != nullptr) { cout << "  это DateTime, время: "; dtPtr->PrintTime(); }
        else { cout << "  это DATE, времени нет"; }
        cout << "\n";
    }

    DATE d(14, may, 2026); DATE* dp = &d;
    BaseDate* bp = dynamic_cast<BaseDate*>(dp);
    if (bp != nullptr) { cout << "\nПреобразование удалось. bp: "; }
    bp->Print('-'); cout << "\n\n";

    for (int i = 0; i < 3; i++) delete dates[i];
    cout << "=== Конец ===\n";
}

// ==================== ЛАБА 5 ====================
void runLab5() {
    int choice;
    do {
        cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 5 ===\n";
        cout << "1 - Работа с датами (DATE)\n2 - Работа с дробями (Fraction)\n0 - Выход\nВыберите: ";
        cin >> choice;

        if (choice == 1) {
            cout << "\n--- Работа с датами ---\n\nВведите три даты в формате: ДД ММ ГГГГ\n";
            DATE d1, d2, d3;
            cout << "Дата 1: "; cin >> d1;
            cout << "Дата 2: "; cin >> d2;
            cout << "Дата 3: "; cin >> d3;
            cout << "\n1. Перегрузка Print:\n";
            cout << "Print('-')     -> "; d1.Print('-'); cout << "\n";
            cout << "Print('/')     -> "; d2.Print('/'); cout << "\n";
            cout << "Print()        -> "; d3.Print(); cout << "\n";
            cout << "Print(\" и \")   -> "; d1.Print(" и "); cout << "\n\n";
            cout << "2. Оператор ==:\ndate1 == date2: " << (d1 == d2 ? "равны" : "не равны") << "\n";
            cout << "3. Оператор <<:\ndate1: " << d1 << "\n\n4. Метод Valid:\n";
            cout << "Проверка 32.01.2000: " << (d1.Valid(32, jan, 2000) ? "валидна" : "невалидна") << "\n";
            cout << "5. Перегрузка new/delete:\n";
            DATE* p = new DATE(14, may, 2026); cout << "Создан: " << *p << "\n"; delete p;
        }
        else if (choice == 2) {
            cout << "\n--- Работа с дробями ---\n\nВведите первую дробь: ";
            int n1, d1; cin >> n1 >> d1;
            cout << "Введите вторую дробь: ";
            int n2, d2; cin >> n2 >> d2;
            Fraction a(n1, d1), b(n2, d2);
            cout << "\na = " << a << "\nb = " << b << "\n";
            cout << "a + b = " << (a + b) << "\na - b = " << (a - b) << "\na * b = " << (a * b) << "\na / b = " << (a / b) << "\n";
            Fraction c = a;
            cout << "\n++c = " << (++c) << "\n--c = " << (--c) << "\n";
            Fraction d = a;
            cout << "d++ = " << (d++) << " (старое значение)\nd = " << d << "\n";
            cout << "\nПерегрузка new/delete:\n";
            Fraction* p = new Fraction(7, 8); cout << "*p = " << *p << "\n"; delete p;
        }
    } while (choice != 0);
}

// ==================== ЛАБА 6 ====================
void runLab6() {
    cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 6 (Шаблоны) ===\n\n";
    cout << "1. Работа с int:\n";
    int n1; cout << "Введите количество элементов: "; cin >> n1;
    int* arr1 = new int[n1];
    cout << "Введите " << n1 << " целых чисел: ";
    for (int i = 0; i < n1; i++) cin >> arr1[i];
    int target1; cout << "Введите заданное число: "; cin >> target1;
    ArrayProcessor<int> p1(arr1, n1); p1.print(); p1.printAllMostDifferent(target1);
    delete[] arr1;

    cout << "\n2. Работа с double:\n";
    int n2; cout << "Введите количество элементов: "; cin >> n2;
    double* arr2 = new double[n2];
    cout << "Введите " << n2 << " вещественных чисел: ";
    for (int i = 0; i < n2; i++) cin >> arr2[i];
    double target2; cout << "Введите заданное число: "; cin >> target2;
    ArrayProcessor<double> p2(arr2, n2); p2.print(); p2.printAllMostDifferent(target2);
    delete[] arr2;
}

// ==================== ЛАБА 7 ====================
void runLab7() {
    int choice;
    do {
        cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 7 ===\n";
        cout << "1 - Работа с датами (DATE)\n2 - Форматирование потоков (StreamDemo)\n0 - Выход\nВыбор: ";
        cin >> choice;

        if (choice == 1) {
            cout << "\n--- Работа с датами ---\n";
            DATE d1;
            cout << "Введите дату (ДД ММ ГГГГ): "; cin >> d1;
            cout << "Вы ввели: " << d1 << "\n";
        }
        else if (choice == 2) {
            cout << "\n--- Форматирование потоков ---\n";
            StreamDemo obj;
            cout << "Введите f1 i c1 f2 c2: ";
            cin >> obj;
            cout << "Результат: " << obj << "\n";
            ofstream outFile("result.txt");
            if (outFile.is_open()) { outFile << obj; outFile.close(); cout << "Записано в файл.\n"; }
        }
    } while (choice != 0);
}

int main() {
    setlocale(LC_ALL, "Russian");
    int choice;
    do {
        cout << "\n=== ГЛАВНОЕ МЕНЮ (Вариант 7) ===\n";
        cout << "1. Лабораторная 1 (Классы)\n2. Лабораторная 2 (Насекомые)\n";
        cout << "3. Лабораторная 3 (Тензоры)\n4. Лабораторная 4 (Наследование)\n";
        cout << "5. Лабораторная 5 (Дроби)\n6. Лабораторная 6 (Шаблоны)\n";
        cout << "7. Лабораторная 7 (Потоки)\n0. Выход\nВыбор: ";
        cin >> choice;

        switch (choice) {
        case 1: runLab1(); break;
        case 2: runLab2(); break;
        case 3: runLab3(); break;
        case 4: runLab4(); break;
        case 5: runLab5(); break;
        case 6: runLab6(); break;
        case 7: runLab7(); break;
        case 0: cout << "Выход...\n"; break;
        default: cout << "Неверный выбор!\n";
        }
    } while (choice != 0);
    return 0;
}