#include <iostream>
#include <cmath>
using namespace std;

double f(double x) {
    return x * x - 4 * x + 6;
}

int main() {
    double a, b, epsilon;
     cout << "Введите начало интервала [a]: ";
     cin >> a;
     cout << "Введите конец интервала [b]: ";
     cin >> b;
     cout << "Введите точность ε: ";
     cin >> epsilon;

    if (a >= b || epsilon <= 0) {
         cout << "Ошибка: Неверные входные данные!" <<  endl;
        return 1;
    }

    const double phi = (3 - sqrt(5)) / 2;

    double x1 = a + phi * (b - a);
    double x2 = a + (1 - phi) * (b - a);

    double f1 = f(x1);
    double f2 = f(x2);

    while (fabs(b - a) > epsilon) {
        if (f1 < f2) {
            b = x2;
            x2 = x1;
            f2 = f1;
            x1 = a + phi * (b - a);
            f1 = f(x1);
        } else {
            a = x1;
            x1 = x2;
            f1 = f2;
            x2 = a + (1 - phi) * (b - a);
            f2 = f(x2);
        }
    }

    double x_min = (a + b) / 2;
    double f_min = f(x_min);

     cout << "Минимум функции достигается в точке x = " << x_min <<  endl;
     cout << "Значение функции в этой точке: f(x) = " << f_min <<  endl;

    return 0;
}