#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// --- декларації ---
int readInt(const char* msg, int lo, int hi);      // коректне ціле
double readReal(const char* msg, double lo, double hi); // коректне дійсне
bool inFigure(double x, double y);                 // фігура вар.4
void task1();                                      // підрахунок точок
void task2();                                      // сума ряду + кожен 3-й елемент
void task3();                                      // дослідження збіжності

int main() {
    int menu;
    do {                                  // цикл з післяумовою
        cout << "\n1 - points\n2 - series\n3 - convergence\n-1 - exit\n> ";
        menu = readInt("", -1, 4);
        switch (menu) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case -1: cout << "Exit..." << endl; break;
        default: cout << "Wrong task!" << endl;
        }
    } while (menu != -1);
    return 0;
}

// --- функції введення з перевіркою (завдання 4*) ---
int readInt(const char* msg, int lo, int hi) {
    int v;
    while (true) {                        // поки не введе коректно
        cout << msg;
        if (cin >> v && v >= lo && v <= hi) return v;
        cin.clear(); cin.ignore(10000, '\n');
        cout << "Потрiбне цiле вiд " << lo << " до " << hi << endl;
    }
}

double readReal(const char* msg, double lo, double hi) {
    double v;
    while (true) {
        cout << msg;
        if (cin >> v && v >= lo && v <= hi) return v;
        cin.clear(); cin.ignore(10000, '\n');
        cout << "Потрiбне число вiд " << lo << " до " << hi << endl;
    }
}

bool inFigure(double x, double y) {
    // !!! умова варіанта 4 - замінити на свою з табл.1
    bool halfCircle = (x * x + y * y <= 4 && y >= 0);
    bool square = (x >= -2 && x <= 0 && y >= -2 && y <= 0);
    return halfCircle || square;
}

void task1() {
    cout << "Завдання 1: скiльки точок у фигурi" << endl;
    int n = readInt("n (1..1000) = ", 1, 1000);
    int k = 0;                            // лічильник
    for (int i = 1; i <= n; i++) {        // параметризований цикл
        cout << "точка " << i << ":" << endl;
        double x = readReal("  x = ", -100, 100);
        double y = readReal("  y = ", -100, 100);
        if (inFigure(x, y)) k++;
    }
    cout << "Усерединi: " << k << " з " << n << endl;
}

void task2() {
    cout << "Завдання 2: S = sum x^k/k, k=1..n" << endl;
    double x;
    do { x = readReal("x (-100..100, x!=0) = ", -100, 100); }
    while (x == 0);                       // x=0 не має змісту для ряду
    int n = readInt("n (1..1000) = ", 1, 1000);

    double xp = 1, sum = 0;               // xp = x^k
    for (int k = 1; k <= n; k++) {
        xp *= x;                          // наступний степінь без pow()
        double u = xp / k;                // черговий елемент
        sum += u;
        if (k % 3 == 0)                   // парний варіант - кожен третій
            cout << "u[" << k << "] = " << u << endl;
    }
    cout << "S = " << sum << endl;
}

void task3() {
    cout << "Завдання 3: sum n*x^n" << endl;
    const double e = 1E-12;               // мала величина - збіжність
    const double g = 1E+6;                // велика величина - розбіжність
    double x = readReal("x = ", -100, 100);
    int M = readInt("крок виводу M = ", 1, 100000);

    int n = 1;
    double u = x, sum = u;                // перший елемент
    cout << fixed << setprecision(15);    // 15 знаків після точки
    cout << setw(6) << "n" << setw(24) << "u" << setw(24) << "sum" << endl;
    cout << setw(6) << n << setw(24) << u << setw(24) << sum << endl;

    while (fabs(u) >= e && fabs(u) <= g && n < 1000000) {  // цикл з передумовою
        n++;
        u = u * x * n / (n - 1);          // рекурентний перехід
        sum += u;
        if (n % M == 0)
            cout << setw(6) << n << setw(24) << u << setw(24) << sum << endl;
    }
    cout << "останнiй: n=" << n << " u=" << u << " sum=" << sum << endl;

    if (fabs(u) < e) cout << "Ряд ЗБIГАЄТЬСЯ (