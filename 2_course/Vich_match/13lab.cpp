#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
double f(double x, double y) {
    return x + y;
}

int main() {
    double x0, y0, xn, h;
     cout << "Введите начальную точку x0: ";
     cin >> x0;
     cout << "Введите начальное значение y0: ";
     cin >> y0;
     cout << "Введите конечную точку xn: ";
     cin >> xn;
     cout << "Введите шаг h: ";
     cin >> h;

    if (xn <= x0 || h <= 0) {
         cerr << "Ошибка: Неверные входные данные!" <<  endl;
        return 1;
    }

    double x = x0;
    double y = y0;

     cout <<  setw(10) << "x" <<  setw(15) << "y" <<  endl;

    while (x <= xn) {
         cout <<  fixed <<  setprecision(6)
                  <<  setw(10) << x <<  setw(15) << y <<  endl;

        double y_h = y + h * f(x, y);

        double y_half1 = y + (h / 2) * f(x, y);
        double y_half2 = y_half1 + (h / 2) * f(x + h / 2, y_half1);

        y = y_half2 + (y_half2 - y_h) / 3;

        x += h;
    }

    return 0;
}