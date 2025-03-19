#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

const int max_elements = 100;

void GaussMatrix(int n, double a[], double b[], double c[], double d[], double x[]) {
    for (int i = 1; i < n; ++i) {
        double m = a[i] / b[i - 1];
        b[i] -= m * c[i - 1];
        d[i] -= m * d[i - 1];
    }

    x[n - 1] = d[n - 1] / b[n - 1];
    for (int i = n - 2; i >= 0; --i) {
        x[i] = (d[i] - c[i] * x[i + 1]) / b[i];
    }
}

void vector_d(int n, double h[], double Y[], double d[]) {
    for (int i = 1; i < n - 1; ++i) {
        d[i] = (Y[i + 1] - Y[i]) / h[i] - (Y[i] - Y[i - 1]) / h[i - 1];
    }
}

double Spline(int n, double X[], double Y[], double M[], double x) {
    int i = 0;
    while (i < n - 1 && x > X[i + 1]) {
        ++i;
    }

    double h = X[i + 1] - X[i];
    double S = M[i] * pow(X[i + 1] - x, 3) / (6 * h) +
               M[i + 1] * pow(x - X[i], 3) / (6 * h) +
               (Y[i] - M[i] * h * h / 6) * (X[i + 1] - x) / h +
               (Y[i + 1] - M[i + 1] * h * h / 6) * (x - X[i]) / h;

    return S;
}

int main() {
    int n;
    cout << "Введите количество узлов интерполяции: ";
    cin >> n;

    if (n < 2) {
        cout << "Количество узлов должно быть не менее 2." << endl;
        return 1;
    }

    double X[max_elements];
    double Y[max_elements];

    cout << "Введите узлы интерполяции (x):" << endl;
    for (int i = 0; i < n; ++i) {
        cin >> X[i];
    }

    if (!is_sorted(X, X + n)) {
        cout << "Узлы интерполяции должны быть отсортированы по возрастанию." << endl;
        return 1;
    }

    cout << "Введите значения функции в узлах (y):" << endl;
    for (int i = 0; i < n; ++i) {
        cin >> Y[i];
    }

    double h[max_elements - 1];
    for (int i = 0; i < n - 1; ++i) {
        h[i] = X[i + 1] - X[i];
    }

    double a[max_elements - 2], b[max_elements - 1], c[max_elements - 2];
    double d[max_elements - 1];
    double M[max_elements];

    vector_d(n, h, Y, d);

    d[0] = 0;
    d[n - 1] = 0;

    for (int i = 0; i < n - 2; ++i) {
        a[i] = h[i] / 6.0;
        b[i + 1] = (h[i] + h[i + 1]) / 3.0;
        c[i] = h[i + 1] / 6.0;
    }
    b[0] = 1.0;
    b[n - 1] = 1.0;

    GaussMatrix(n - 1, a, b, c, d, M);

    double x;
    cout << "Введите точку x для интерполяции: ";
    cin >> x;

    if (x < X[0] || x > X[n - 1]) {
        cout << "Точка x находится вне интервала узлов интерполяции." << endl;
        return 0;
    }

    double result = Spline(n, X, Y, M, x);
    cout << "Значение сплайна в точке x = " << x << " равно " << result << endl;

    return 0;
}