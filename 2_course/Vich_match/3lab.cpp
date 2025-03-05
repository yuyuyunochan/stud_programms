#include <iostream>
#include <cmath>

using namespace std;

// Функция, для которой будем искать корни
double f(double x) {
    return x * x - 2; // Пример: x^2 - 2 = 0
}

// Производная функции
double df(double x) {
    return 2 * x; // Производная: 2x
}

// Метод половинного деления
double bisectionMethod(double a, double b, double epsilon) {
    if (f(a) * f(b) >= 0) {
        cout << "Метод половинного деления не применим на данном интервале." << endl;
        return -1;
    }

    double c = a;
    while ((b - a) >= epsilon) {
        c = (a + b) / 2;

        if (f(c) == 0.0)
            break;

        if (f(c) * f(a) < 0)
            b = c;
        else
            a = c;
    }
    return c;
}

// Метод хорд
double chordMethod(double a, double b, double epsilon) {
    if (f(a) * f(b) >= 0) {
        cout << "Метод хорд не применим на данном интервале." << endl;
        return -1;
    }

    double c, cPrev;
    do {
        cPrev = c;
        c = a - f(a) * (b - a) / (f(b) - f(a));

        if (f(c) * f(a) < 0)
            b = c;
        else
            a = c;
    } while (fabs(c - cPrev) > epsilon);

    return c;
}

// Метод Ньютона
double newtonMethod(double x0, double epsilon) {
    double x1;
    do {
        x1 = x0 - f(x0) / df(x0);
        x0 = x1;
    } while (fabs(f(x1)) > epsilon);

    return x1;
}

int main() {
    double a, b, x0, epsilon;

    cout << "Введите интервал [a, b]: ";
    cin >> a >> b;
    cout << "Введите начальное приближение для метода Ньютона: ";
    cin >> x0;
    cout << "Введите точность epsilon: ";
    cin >> epsilon;

    cout << "\nРешение методом половинного деления: " << bisectionMethod(a, b, epsilon) << endl;
    cout << "Решение методом хорд: " << chordMethod(a, b, epsilon) << endl;
    cout << "Решение методом Ньютона: " << newtonMethod(x0, epsilon) << endl;

    return 0;
}