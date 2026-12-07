#include "labs.h"

// ==================== DATE ====================
DATE::DATE() { dd = 1; mm = jan; yy = 2000; }
DATE::DATE(unsigned d, month m, unsigned y) { dd = d; mm = m; yy = y; }
DATE::DATE(const DATE& other) { this->dd = other.dd; this->mm = other.mm; this->yy = other.yy; }
void DATE::Print(char smb) { cout << dd << smb << mm << smb << yy; }
void DATE::Print() { cout << dd << "." << mm << "." << yy; }
void DATE::Print(const char* format) { cout << dd << format << mm << format << yy; }
unsigned DATE::Valid(unsigned d, month m, unsigned y) {
    if (m < jan || m > dek || d < 1 || d > 31 || y < 1 || y > 9999) return 0;
    if (m == feb && d == 29) { bool isLeap = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0); if (!isLeap) return 0; }
    if (d == 31 && (m == apr || m == jun || m == sep || m == nov)) return 0;
    return 1;
}
DATE DATE::Sub(DATE what) {
    DATE result(0, jan, 0);
    if (this->yy < what.yy || (this->yy == what.yy && this->mm < what.mm) || (this->yy == what.yy && this->mm == what.mm && this->dd < what.dd)) {
        cout << "   ВНИМАНИЕ: Дата 1 меньше Дата 3!\n";
        cout << "   Вычитаем в обратном порядке: Дата 3 - Дата 1 = ";
        result.dd = what.dd - this->dd; result.mm = (month)(what.mm - this->mm); result.yy = what.yy - this->yy;
        result.Print('-'); cout << " (это положительная разность)\n";
    }
    else {
        result.dd = this->dd - what.dd; result.mm = (month)(this->mm - what.mm); result.yy = this->yy - what.yy;
    }
    return result;
}
bool DATE::operator==(const DATE& other) const { return (dd == other.dd && mm == other.mm && yy == other.yy); }
std::ostream& operator<<(std::ostream& os, const DATE& d) { os << d.dd << "-" << d.mm << "-" << d.yy; return os; }
void* DATE::operator new(size_t size) { cout << "Выделяем " << size << " байт для DATE\n"; return malloc(size); }
void DATE::operator delete(void* p) { cout << "Освобождаем память DATE\n"; free(p); }
std::istream& operator>>(std::istream& is, DATE& d) {
    int d_num, m_num, y_num;
    while (true) {
        is >> d_num >> m_num >> y_num;
        if (is.fail() || !d.Valid(d_num, (month)m_num, y_num)) {
            cout << "Ошибка! Неверная дата. Введите заново (ДД ММ ГГГГ): "; is.clear(); is.ignore(10000, '\n');
        }
        else break;
    }
    d.dd = d_num; d.mm = (month)m_num; d.yy = y_num;
    return is;
}

// ==================== DateTime ====================
DateTime::DateTime(unsigned d, month m, unsigned y, unsigned h, unsigned min) : DATE(d, m, y) { hours = h; minutes = min; }
void DateTime::Print(char smb) { DATE::Print(smb); cout << " " << hours << ":" << minutes; }
void DateTime::PrintTime() { cout << hours << ":" << minutes; }

// ==================== INSECT ====================
Insect::Insect() { strcpy_s(name, "Безымянное"); legs = 0; wings = false; strcpy_s(color, "неизвестный"); }
Insect::Insect(const char* n, int l, bool w, const char* c) { strncpy_s(name, n, 49); legs = l; wings = w; strncpy_s(color, c, 29); }
Insect::Insect(const Insect& other) { strcpy_s(name, other.name); legs = other.legs; wings = other.wings; strcpy_s(color, other.color); }
Insect::~Insect() {}
void Insect::Init(const char* n, int l, bool w, const char* c) { strncpy_s(name, n, 49); legs = l; wings = w; strncpy_s(color, c, 29); }
void Insect::SetName(const char* n) { strncpy_s(name, n, 49); }
void Insect::SetColor(const char* c) { strncpy_s(color, c, 29); }
void Insect::Print() const { cout << "Насекомое: " << name << " | Кол-во ног: " << legs << " | Крылья: " << (wings ? "есть" : "нет") << " | Цвет: " << color << endl; }

int cmpByName(const void* a, const void* b) { return strcmp((*(Insect**)a)->GetName(), (*(Insect**)b)->GetName()); }
int cmpByLegs(const void* a, const void* b) { return (*(Insect**)a)->GetLegs() - (*(Insect**)b)->GetLegs(); }
int cmpByWings(const void* a, const void* b) { return ((*(Insect**)b)->HasWings() ? 1 : 0) - ((*(Insect**)a)->HasWings() ? 1 : 0); }
int cmpByColor(const void* a, const void* b) { return strcmp((*(Insect**)a)->GetColor(), (*(Insect**)b)->GetColor()); }

// ==================== ARRAYMERGER ====================
ArrayMerger::ArrayMerger(int sizeA, int sizeB) { n = sizeA; m = sizeB; total = n + m; A = new int[n]; B = new int[m]; result = new int[total]; }
ArrayMerger::~ArrayMerger() { delete[] A; delete[] B; delete[] result; }
void ArrayMerger::InputA() { cout << "Введите " << n << " элементов массива A:\n"; for (int i = 0; i < n; i++) { cout << "A[" << i << "] = "; cin >> A[i]; } }
void ArrayMerger::InputB() { cout << "Введите " << m << " элементов массива B:\n"; for (int i = 0; i < m; i++) { cout << "B[" << i << "] = "; cin >> B[i]; } }
void ArrayMerger::SortAscendingA() { for (int i = 0; i < n - 1; i++) for (int j = 0; j < n - 1 - i; j++) if (A[j] > A[j + 1]) swap(A[j], A[j + 1]); }
void ArrayMerger::SortAscendingB() { for (int i = 0; i < m - 1; i++) for (int j = 0; j < m - 1 - i; j++) if (B[j] > B[j + 1]) swap(B[j], B[j + 1]); }
void ArrayMerger::Merge() {
    int i = n - 1, j = m - 1, k = 0;
    while (i >= 0 && j >= 0) { if (A[i] >= B[j]) result[k++] = A[i--]; else result[k++] = B[j--]; }
    while (i >= 0) result[k++] = A[i--];
    while (j >= 0) result[k++] = B[j--];
}
void ArrayMerger::PrintA() const { cout << "Массив A: "; for (int i = 0; i < n; i++) cout << A[i] << " "; cout << endl; }
void ArrayMerger::PrintB() const { cout << "Массив B: "; for (int i = 0; i < m; i++) cout << B[i] << " "; cout << endl; }
void ArrayMerger::PrintResult() const { cout << "Результат (по убыванию): "; for (int i = 0; i < total; i++) cout << result[i] << " "; cout << endl; }

// ==================== ТЕНЗОРЫ (ЛАБА 3) ====================
double AverageOfSlice(double*** tensor, int M, int N, int t) { double sum = 0.0; for (int i = 0; i < M; i++) for (int j = 0; j < N; j++) sum += tensor[i][j][t]; return sum / (M * N); }
void PrintTensor(double*** tensor, int M, int N, int K, const char* title) {
    cout << "=== " << title << " ===" << endl;
    for (int i = 0; i < M; i++) for (int j = 0; j < N; j++) { cout << "[" << i << "][" << j << "]: "; for (int t = 0; t < K; t++) cout << tensor[i][j][t] << " "; cout << endl; }
    cout << "Средние по слоям: "; for (int t = 0; t < K; t++) cout << "t=" << t << ": " << AverageOfSlice(tensor, M, N, t) << "  "; cout << endl << endl;
}
void InputTensor(double*** tensor, int M, int N, int K, const char* name) {
    cout << "Введите тензор " << name << " (" << M << "x" << N << "x" << K << "):" << endl;
    for (int i = 0; i < M; i++) for (int j = 0; j < N; j++) { cout << "Строка [" << i << "][" << j << "]: "; for (int t = 0; t < K; t++) cin >> tensor[i][j][t]; }
}
void SortTensorBySliceAverage(double*** tensor, int M, int N, int K) {
    for (int a = 0; a < K - 1; a++) for (int b = 0; b < K - 1 - a; b++) {
        if (AverageOfSlice(tensor, M, N, b) > AverageOfSlice(tensor, M, N, b + 1)) {
            for (int i = 0; i < M; i++) for (int j = 0; j < N; j++) swap(tensor[i][j][b], tensor[i][j][b + 1]);
        }
    }
}
double*** CreateTensor(int M, int N, int K) { double*** t = new double** [M]; for (int i = 0; i < M; i++) { t[i] = new double* [N]; for (int j = 0; j < N; j++) t[i][j] = new double[K](); } return t; }
void DeleteTensor(double*** tensor, int M, int N) { for (int i = 0; i < M; i++) { for (int j = 0; j < N; j++) delete[] tensor[i][j]; delete[] tensor[i]; } delete[] tensor; }

// ==================== FRACTION ====================
static int gcd(int a, int b) { a = abs(a); b = abs(b); while (b) { int t = b; b = a % b; a = t; } return a; }
void Fraction::reduce() { if (denominator == 0) return; int g = gcd(numerator, denominator); if (g) { numerator /= g; denominator /= g; } if (denominator < 0) { numerator = -numerator; denominator = -denominator; } }
Fraction::Fraction() { numerator = 0; denominator = 1; }
Fraction::Fraction(int num, int den) { numerator = num; denominator = den; reduce(); }
Fraction Fraction::operator+(const Fraction& o) const { return Fraction(numerator * o.denominator + o.numerator * denominator, denominator * o.denominator); }
Fraction Fraction::operator-(const Fraction& o) const { return Fraction(numerator * o.denominator - o.numerator * denominator, denominator * o.denominator); }
Fraction Fraction::operator*(const Fraction& o) const { return Fraction(numerator * o.numerator, denominator * o.denominator); }
Fraction Fraction::operator/(const Fraction& o) const { return Fraction(numerator * o.denominator, denominator * o.numerator); }
Fraction& Fraction::operator++() { numerator += denominator; reduce(); return *this; }
Fraction& Fraction::operator--() { numerator -= denominator; reduce(); return *this; }
Fraction Fraction::operator++(int) { Fraction t = *this; numerator += denominator; reduce(); return t; }
Fraction Fraction::operator--(int) { Fraction t = *this; numerator -= denominator; reduce(); return t; }
std::ostream& operator<<(std::ostream& os, const Fraction& f) { os << f.numerator << "/" << f.denominator; return os; }
void* Fraction::operator new(size_t size) { cout << "[new] Выделяем " << size << " байт для Fraction\n"; return malloc(size); }
void Fraction::operator delete(void* p) { cout << "[delete] Освобождаем память Fraction\n"; free(p); }

// ==================== STREAMDEMO ====================
std::ostream& operator<<(std::ostream& os, const Manip& m) {
    if (m.useHex) os << std::hex; else os << std::dec;
    os << std::setfill(m.fill) << std::setw(m.width) << std::setprecision(m.precision) << std::fixed;
    return os;
}
std::istream& operator>>(std::istream& is, StreamDemo& obj) {
    float tf1, tf2; int ti; char tc1, tc2;
    while (true) {
        is >> tf1 >> ti >> tc1 >> tf2 >> tc2;
        if (is.fail()) { cout << "Ошибка ввода! Введите данные заново (f1, i, c1, f2, c2): "; is.clear(); is.ignore(10000, '\n'); }
        else { obj.setFields(tf1, tf2, ti, tc1, tc2); break; }
    }
    return is;
}
std::ostream& operator<<(std::ostream& os, const StreamDemo& obj) {
    auto f = obj.getFields();
    os << Manip(9, 0, '*', true) << std::get<2>(f) << " ";
    os << Manip(1, 2, ' ', false) << std::get<0>(f) << " ";
    os << std::get<4>(f) << " ";
    os << Manip(2, 3, ' ', false) << std::get<1>(f) << " ";
    os << std::get<3>(f);
    return os;
}
