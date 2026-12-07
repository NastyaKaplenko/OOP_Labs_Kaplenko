#include "labs.h"

// ==================== ËÀÁÀ 1 ====================
void runLab1() {
    cout << "\n=== Äåìîíñòðàöèÿ êëàññà DATE (Âàðèàíò 7) ===\n\n";
    cout << "0. Êîíñòðóêòîð êîïèðîâàíèÿ:\n";
    DATE original(14, may, 2026);
    DATE copy(original);
    cout << "   Îðèãèíàë: "; original.Print('-'); cout << "\n";
    cout << "   Êîïèÿ: "; copy.Print('-'); cout << "\n\n";

    cout << "Ââåäèòå òðè äàòû â ôîðìàòå: ÄÄ ÌÌ ÃÃÃÃ\n(ìåñÿö: 1-ÿíâàðü, 2-ôåâðàëü, ..., 12-äåêàáðü)\n\n";

    DATE date1, date2, date3;
    cout << "Äàòà 1: "; cin >> date1;
    cout << "Äàòà 2: "; cin >> date2;
    cout << "Äàòà 3: "; cin >> date3;

    cout << "\nÂâåäåííûå äàòû:\n";
    cout << "   Äàòà 1: " << date1 << "\n";
    cout << "   Äàòà 2: " << date2 << "\n";
    cout << "   Äàòà 3: " << date3 << "\n\n";

    cout << "1. Ìåòîä Print (¹3) - âûâîä ñ ðàçíûìè ðàçäåëèòåëÿìè:\n";
    cout << "   Äàòà 1 ñ ðàçäåëèòåëåì '-': "; date1.Print('-'); cout << "\n";
    cout << "   Äàòà 2 ñ ðàçäåëèòåëåì '/': "; date2.Print('/'); cout << "\n";
    cout << "   Äàòà 3 ñ ðàçäåëèòåëåì '.': "; date3.Print('.'); cout << "\n\n";

    cout << "2. Ìåòîä Sub (¹8) - âû÷èòàíèå äàò:\n";
    cout << "   Äàòà 1: " << date1 << "\n";
    cout << "   Äàòà 3: " << date3 << "\n";
    DATE diff = date1.Sub(date3);
    cout << "   Ðåçóëüòàò (Äàòà 1 - Äàòà 3): " << diff << "\n\n";

    cout << "3. Ìåòîä Valid (10) - ïðîâåðêà äàò:\n";
    cout << "   Ïðîâåðêà ââåäåííîé äàòû 1: " << (date1.Valid(1, jan, 1) ? "Âàëèäíà" : "Íåâàëèäíà") << "\n"; // ïðèìåð
    cout << "   Ïðîâåðêà íåïðàâèëüíîé äàòû (32.01.2000): " << (date1.Valid(32, jan, 2000) ? "Âàëèäíà" : "Íåâàëèäíà") << "\n";
    cout << "   Ïðîâåðêà 29.02.2023 (íåâèñîêîñíûé): " << (date1.Valid(29, feb, 2023) ? "Âàëèäíà" : "Íåâàëèäíà") << "\n";
    cout << "   Ïðîâåðêà 29.02.2024 (âèñîêîñíûé): " << (date1.Valid(29, feb, 2024) ? "Âàëèäíà" : "Íåâàëèäíà") << "\n";
}

// ==================== ËÀÁÀ 2 ====================
void runLab2() {
    cout << "\n=== Èñõîäíûé ìàññèâ íàñåêîìûõ ===\n";
    const int N = 7;
    Insect** insects = (Insect**)calloc(N, sizeof(Insect*));

    insects[0] = (Insect*)calloc(1, sizeof(Insect)); insects[0]->Init("Êîìàð", 6, true, "êîðè÷íåâûé");
    insects[1] = (Insect*)calloc(1, sizeof(Insect)); insects[1]->Init("Ìóðàâåé", 3, false, "÷åðíûé");
    insects[2] = (Insect*)calloc(1, sizeof(Insect)); insects[2]->Init("Áàáî÷êà", 5, true, "êðàñíûé");
    insects[3] = (Insect*)calloc(1, sizeof(Insect)); insects[3]->Init("Ñòðåêîçà", 9, true, "ñèíèé");
    insects[4] = (Insect*)calloc(1, sizeof(Insect)); insects[4]->Init("Ï÷åëà", 4, true, "æåëòî-÷åðíûé");
    insects[5] = (Insect*)calloc(1, sizeof(Insect)); insects[5]->Init("Ìàéñêèé æóê", 6, true, "êîðè÷íåâûé");
    insects[6] = (Insect*)calloc(1, sizeof(Insect)); insects[6]->Init("Ïàóê", 8, false, "÷åðíûé");

    for (int i = 0; i < N; i++) { cout << i + 1 << ") "; insects[i]->Print(); }
    cout << "\n=== Ìàññèâ óêàçàòåëåé íà ëåòàþùèõ íàñåêîìûõ ===\n";
    int flyCount = 0; for (int i = 0; i < N; i++) if (insects[i]->HasWings()) flyCount++;
    Insect** flying = (Insect**)calloc(flyCount, sizeof(Insect*));
    int k = 0; for (int i = 0; i < N; i++) if (insects[i]->HasWings()) flying[k++] = insects[i];
    for (int i = 0; i < flyCount; i++) { cout << i + 1 << ") "; flying[i]->Print(); }

    cout << "\n=== Èçìåíåíèå îáúåêòà ÷åðåç óêàçàòåëü ===\n";
    insects[0]->SetColor("ñåðåáðèñòûé");
    cout << "Ïîñëå insects[0]->SetColor(\"ñåðåáðèñòûé\"):\n  insects[0]: "; insects[0]->Print();
    cout << "  flying[0]:  "; flying[0]->Print();

    int choice = -1;
    while (choice != 5) {
        cout << "\n=== Âûáåðèòå ïðèçíàê ñîðòèðîâêè ìàññèâà ===\n";
        cout << "1. Ïî èìåíè\n2. Ïî êîëè÷åñòâó íîã\n3. Ïî êðûëüÿì\n4. Ïî öâåòó\n5. Âûõîä\nÂàø âûáîð: ";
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

// ==================== ËÀÁÀ 3 ====================
void runLab3() {
    cout << "\n========== ËÀÁÎÐÀÒÎÐÍÀß ÐÀÁÎÒÀ 3 (ÒÅÍÇÎÐÛ) ==========\n\n";
    int M, N, K1, K2;
    cout << "Ââåäèòå M (ïëîñêîñòè): "; cin >> M;
    cout << "Ââåäèòå N (ñòðîêè): "; cin >> N;
    cout << "Ââåäèòå K1 (äëèíà 1): "; cin >> K1;
    cout << "Ââåäèòå K2 (äëèíà 2): "; cin >> K2;

    double*** tensor1 = CreateTensor(M, N, K1);
    double*** tensor2 = CreateTensor(M, N, K2);
    cout << "\n"; InputTensor(tensor1, M, N, K1, "1");
    cout << "\n"; InputTensor(tensor2, M, N, K2, "2");
    cout << "\n"; PrintTensor(tensor1, M, N, K1, "Ïåðâûé òåíçîð");
    PrintTensor(tensor2, M, N, K2, "Âòîðîé òåíçîð");

    SortTensorBySliceAverage(tensor1, M, N, K1);
    SortTensorBySliceAverage(tensor2, M, N, K2);
    cout << "\nÏîñëå ñîðòèðîâêè:\n";
    PrintTensor(tensor1, M, N, K1, "Ïåðâûé òåíçîð (ñîðò)");
    PrintTensor(tensor2, M, N, K2, "Âòîðîé òåíçîð (ñîðò)");

    int K3 = K1 + K2; double*** result = CreateTensor(M, N, K3);
    for (int i = 0; i < M; i++) for (int j = 0; j < N; j++) {
        for (int t = 0; t < K1; t++) result[i][j][t] = tensor1[i][j][t];
        for (int t = 0; t < K2; t++) result[i][j][K1 + t] = tensor2[i][j][t];
    }
    SortTensorBySliceAverage(result, M, N, K3);
    cout << "\n"; PrintTensor(result, M, N, K3, "Ðåçóëüòàò");

    DeleteTensor(tensor1, M, N); DeleteTensor(tensor2, M, N); DeleteTensor(result, M, N);
    cout << "Ïàìÿòü îñâîáîæäåíà.\n\nÏðîâåðêà delete nullptr:\n";
    double* p = nullptr; delete p; cout << "1-é delete (p=nullptr)\n";
    delete p; cout << "2-é delete (p=nullptr)\nÂûâîä: delete nullptr áåçîïàñåí.\n";
}

// ==================== ËÀÁÀ 4 ====================
void runLab4() {
    cout << "=== Âàðèàíò 7 (êëàññ DATE) ===\n\n";

    // Àáñòðàêòíûé êëàññ BaseDate
    cout << "0. Àáñòðàêòíûé êëàññ BaseDate:\n";
    BaseDate* basePtr;
    DATE dateA(14, may, 2026);
    DateTime dtA(14, may, 2026, 15, 30);

    basePtr = &dateA;
    cout << "basePtr óêàçûâàåò íà DATE:     "; basePtr->Print('-'); cout << "\n";
    basePtr = &dtA;
    cout << "basePtr óêàçûâàåò íà DateTime: "; basePtr->Print(' '); cout << "\n\n";

    // Êîíñòðóêòîð êîïèðîâàíèÿ
    cout << "0.1. Êîíñòðóêòîð êîïèðîâàíèÿ:\n";
    DATE original(14, may, 2026);
    DATE copy(original);
    cout << "Îðèãèíàë: "; original.Print('-'); cout << "\n";
    cout << "Êîïèÿ:    "; copy.Print('-'); cout << "\n\n";

    // Ââîä äàò
    cout << "Ââåäèòå òðè äàòû â ôîðìàòå: ÄÄ ÌÌ ÃÃÃÃ\n\n";
    DATE date1, date2, date3;
    cout << "Äàòà 1: "; cin >> date1;
    cout << "Äàòà 2: "; cin >> date2;
    cout << "Äàòà 3: "; cin >> date3;

    cout << "\nÂâåäåííûå äàòû:\n";
    cout << "   Äàòà 1: " << date1 << "\n   Äàòà 2: " << date2 << "\n   Äàòà 3: " << date3 << "\n\n";

    // Print
    cout << "1. Ìåòîä Print (¹3) - âûâîä ñ ðàçíûìè ðàçäåëèòåëÿìè:\n";
    cout << "   Äàòà 1 ñ ðàçäåëèòåëåì '-': "; date1.Print('-'); cout << "\n";
    cout << "   Äàòà 2 ñ ðàçäåëèòåëåì '/': "; date2.Print('/'); cout << "\n";
    cout << "   Äàòà 3 ñ ðàçäåëèòåëåì '.': "; date3.Print('.'); cout << "\n\n";

    // Sub
    cout << "2. Ìåòîä Sub (¹8) - âû÷èòàíèå äàò:\n";
    cout << "   Äàòà 1: " << date1 << "\n   Äàòà 3: " << date3 << "\n";
    DATE diff = date1.Sub(date3);
    cout << "   Ðåçóëüòàò (Äàòà 1 - Äàòà 3): " << diff << "\n\n";

    // Valid
    cout << "3. Ìåòîä Valid (¹10) - ïðîâåðêà äàò:\n";
    cout << "   Ïðîâåðêà ââåäåííîé äàòû 1: " << (date1.Valid(1, jan, 1) ? "Âàëèäíà" : "Íåâàëèäíà") << "\n"; // çàãëóøêà
    cout << "   Ïðîâåðêà íåïðàâèëüíîé äàòû (32.01.2000): " << (date1.Valid(32, jan, 2000) ? "Âàëèäíà" : "Íåâàëèäíà") << "\n";
    cout << "   Ïðîâåðêà 29.02.2023: " << (date1.Valid(29, feb, 2023) ? "Âàëèäíà" : "Íåâàëèäíà") << "\n";
    cout << "   Ïðîâåðêà 29.02.2024: " << (date1.Valid(29, feb, 2024) ? "Âàëèäíà" : "Íåâàëèäíà") << "\n\n";

    // Âèðòóàëüíûå ôóíêöèè
    cout << "========================================\n";
    cout << "4. Äåìîíñòðàöèÿ âèðòóàëüíûõ ôóíêöèé\n";
    cout << "========================================\n\n";
    DateTime dt1(14, may, 2026, 15, 30);
    cout << "Ñîçäàí îáúåêò DateTime: "; dt1.Print('-'); cout << "\n";
    cout << "Âðåìÿ: "; dt1.PrintTime(); cout << "\n\n";

    cout << "4.1. Ïðÿìîé âûçîâ (áåç ïîëèìîðôèçìà):\n";
    cout << "   date1.Print('-'): "; date1.Print('-'); cout << "\n";
    cout << "   dt1.Print('-'):   "; dt1.Print('-'); cout << "\n\n";

    cout << "4.2. ×åðåç óêàçàòåëü íà áàçîâûé êëàññ (ïîëèìîðôèçì):\n";
    DATE* ptr;
    ptr = &date1; cout << "   ptr -> DATE:      "; ptr->Print('-'); cout << "\n";
    ptr = &dt1;   cout << "   ptr -> DateTime:  "; ptr->Print('-'); cout << "\n\n";

    cout << "4.3. ×åðåç ññûëêó íà áàçîâûé êëàññ (ïîëèìîðôèçì):\n";
    DATE& ref1 = date1; DATE& ref2 = dt1;
    cout << "   ref -> DATE:      "; ref1.Print('-'); cout << "\n";
    cout << "   ref -> DateTime:  "; ref2.Print('-'); cout << "\n\n";

    // dynamic_cast
    cout << "5. Ïðîâåðêà dynamic_cast\n";
    BaseDate* dates[3];
    dates[0] = new DATE(14, may, 2026);
    dates[1] = new DateTime(1, jan, 2000, 12, 30);
    dates[2] = new DATE(5, mar, 2024);

    for (int i = 0; i < 3; i++) {
        cout << "dates[" << i << "] -> "; dates[i]->Print('-');
        DateTime* dtPtr = dynamic_cast<DateTime*>(dates[i]);
        if (dtPtr != nullptr) { cout << "  ýòî DateTime, âðåìÿ: "; dtPtr->PrintTime(); }
        else { cout << "  ýòî DATE, âðåìåíè íåò"; }
        cout << "\n";
    }

    DATE d(14, may, 2026); DATE* dp = &d;
    BaseDate* bp = dynamic_cast<BaseDate*>(dp);
    if (bp != nullptr) { cout << "\nÏðåîáðàçîâàíèå óäàëîñü. bp: "; }
    bp->Print('-'); cout << "\n\n";

    for (int i = 0; i < 3; i++) delete dates[i];
    cout << "=== Êîíåö ===\n";
}

// ==================== ËÀÁÀ 5 ====================
void runLab5() {
    int choice;
    do {
        cout << "\n=== ËÀÁÎÐÀÒÎÐÍÀß ÐÀÁÎÒÀ 5 ===\n";
        cout << "1 - Ðàáîòà ñ äàòàìè (DATE)\n2 - Ðàáîòà ñ äðîáÿìè (Fraction)\n0 - Âûõîä\nÂûáåðèòå: ";
        cin >> choice;

        if (choice == 1) {
            cout << "\n--- Ðàáîòà ñ äàòàìè ---\n\nÂâåäèòå òðè äàòû â ôîðìàòå: ÄÄ ÌÌ ÃÃÃÃ\n";
            DATE d1, d2, d3;
            cout << "Äàòà 1: "; cin >> d1;
            cout << "Äàòà 2: "; cin >> d2;
            cout << "Äàòà 3: "; cin >> d3;
            cout << "\n1. Ïåðåãðóçêà Print:\n";
            cout << "Print('-')     -> "; d1.Print('-'); cout << "\n";
            cout << "Print('/')     -> "; d2.Print('/'); cout << "\n";
            cout << "Print()        -> "; d3.Print(); cout << "\n";
            cout << "Print(\" è \")   -> "; d1.Print(" è "); cout << "\n\n";
            cout << "2. Îïåðàòîð ==:\ndate1 == date2: " << (d1 == d2 ? "ðàâíû" : "íå ðàâíû") << "\n";
            cout << "3. Îïåðàòîð <<:\ndate1: " << d1 << "\n\n4. Ìåòîä Valid:\n";
            cout << "Ïðîâåðêà 32.01.2000: " << (d1.Valid(32, jan, 2000) ? "âàëèäíà" : "íåâàëèäíà") << "\n";
            cout << "5. Ïåðåãðóçêà new/delete:\n";
            DATE* p = new DATE(14, may, 2026); cout << "Ñîçäàí: " << *p << "\n"; delete p;
        }
        else if (choice == 2) {
            cout << "\n--- Ðàáîòà ñ äðîáÿìè ---\n\nÂâåäèòå ïåðâóþ äðîáü: ";
            int n1, d1; cin >> n1 >> d1;
            cout << "Ââåäèòå âòîðóþ äðîáü: ";
            int n2, d2; cin >> n2 >> d2;
            Fraction a(n1, d1), b(n2, d2);
            cout << "\na = " << a << "\nb = " << b << "\n";
            cout << "a + b = " << (a + b) << "\na - b = " << (a - b) << "\na * b = " << (a * b) << "\na / b = " << (a / b) << "\n";
            Fraction c = a;
            cout << "\n++c = " << (++c) << "\n--c = " << (--c) << "\n";
            Fraction d = a;
            cout << "d++ = " << (d++) << " (ñòàðîå çíà÷åíèå)\nd = " << d << "\n";
            cout << "\nÏåðåãðóçêà new/delete:\n";
            Fraction* p = new Fraction(7, 8); cout << "*p = " << *p << "\n"; delete p;
        }
    } while (choice != 0);
}

// ==================== ËÀÁÀ 6 ====================
void runLab6() {
    cout << "\n=== ËÀÁÎÐÀÒÎÐÍÀß ÐÀÁÎÒÀ 6 (Øàáëîíû) ===\n\n";
    cout << "1. Ðàáîòà ñ int:\n";
    int n1; cout << "Ââåäèòå êîëè÷åñòâî ýëåìåíòîâ: "; cin >> n1;
    int* arr1 = new int[n1];
    cout << "Ââåäèòå " << n1 << " öåëûõ ÷èñåë: ";
    for (int i = 0; i < n1; i++) cin >> arr1[i];
    int target1; cout << "Ââåäèòå çàäàííîå ÷èñëî: "; cin >> target1;
    ArrayProcessor<int> p1(arr1, n1); p1.print(); p1.printAllMostDifferent(target1);
    delete[] arr1;

    cout << "\n2. Ðàáîòà ñ double:\n";
    int n2; cout << "Ââåäèòå êîëè÷åñòâî ýëåìåíòîâ: "; cin >> n2;
    double* arr2 = new double[n2];
    cout << "Ââåäèòå " << n2 << " âåùåñòâåííûõ ÷èñåë: ";
    for (int i = 0; i < n2; i++) cin >> arr2[i];
    double target2; cout << "Ââåäèòå çàäàííîå ÷èñëî: "; cin >> target2;
    ArrayProcessor<double> p2(arr2, n2); p2.print(); p2.printAllMostDifferent(target2);
    delete[] arr2;
}

// ==================== ËÀÁÀ 7 ====================
void runLab7() {
    int choice;
    do {
        cout << "\n=== ËÀÁÎÐÀÒÎÐÍÀß ÐÀÁÎÒÀ 7 ===\n";
        cout << "1 - Ðàáîòà ñ äàòàìè (DATE)\n2 - Ôîðìàòèðîâàíèå ïîòîêîâ (StreamDemo)\n0 - Âûõîä\nÂûáîð: ";
        cin >> choice;

        if (choice == 1) {
            cout << "\n--- Ðàáîòà ñ äàòàìè ---\n";
            DATE d1;
            cout << "Ââåäèòå äàòó (ÄÄ ÌÌ ÃÃÃÃ): "; cin >> d1;
            cout << "Âû ââåëè: " << d1 << "\n";
        }
        else if (choice == 2) {
            cout << "\n--- Ôîðìàòèðîâàíèå ïîòîêîâ ---\n";
            StreamDemo obj;
            cout << "Ââåäèòå f1 i c1 f2 c2: ";
            cin >> obj;
            cout << "Ðåçóëüòàò: " << obj << "\n";
            ofstream outFile("result.txt");
            if (outFile.is_open()) { outFile << obj; outFile.close(); cout << "Çàïèñàíî â ôàéë.\n"; }
        }
    } while (choice != 0);
}

int main() {
    setlocale(LC_ALL, "Russian");
    int choice;
    do {
        cout << "\n=== ÃËÀÂÍÎÅ ÌÅÍÞ (Âàðèàíò 7) ===\n";
        cout << "1. Ëàáîðàòîðíàÿ 1 (Êëàññû)\n2. Ëàáîðàòîðíàÿ 2 (Íàñåêîìûå)\n";
        cout << "3. Ëàáîðàòîðíàÿ 3 (Òåíçîðû)\n4. Ëàáîðàòîðíàÿ 4 (Íàñëåäîâàíèå)\n";
        cout << "5. Ëàáîðàòîðíàÿ 5 (Äðîáè)\n6. Ëàáîðàòîðíàÿ 6 (Øàáëîíû)\n";
        cout << "7. Ëàáîðàòîðíàÿ 7 (Ïîòîêè)\n0. Âûõîä\nÂûáîð: ";
        cin >> choice;

        switch (choice) {
        case 1: runLab1(); break;
        case 2: runLab2(); break;
        case 3: runLab3(); break;
        case 4: runLab4(); break;
        case 5: runLab5(); break;
        case 6: runLab6(); break;
        case 7: runLab7(); break;
        case 0: cout << "Âûõîä...\n"; break;
        default: cout << "Íåâåðíûé âûáîð!\n";
        }
    } while (choice != 0);
    return 0;
}
