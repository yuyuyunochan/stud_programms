#include <iostream>
#include <cmath>

using namespace std;

int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; ++i) {
        result *= i;
    }
    return result;
}

void Diff(double y[], double differences[][10], int n) {
    for (int i = 0; i < n; ++i) {
        differences[i][0] = y[i];
    }
    for (int j = 1; j < n; ++j) {
        for (int i = 0; i < n - j; ++i) {
            differences[i][j] = differences[i + 1][j - 1] - differences[i][j - 1];
        }
    }
}

double FirstNewton(double x[], double y[], int n, double value) {
    double differences[10][10];
    Diff(y, differences, n);

    double h = x[1] - x[0];
    double q = (value - x[0]) / h;

    double result = y[0];
    double term = 1.0;

    for (int i = 1; i < n; ++i) {
        term *= (q - i + 1) / i;
        result += term * differences[0][i];
    }

    return result;
}

double SecondNewton(double x[], double y[], int n, double value) {
    double differences[10][10];
    Diff(y, differences, n);

    double h = x[1] - x[0];
    double q = (value - x[n - 1]) / h;

    double result = y[n - 1];
    double term = 1.0;

    for (int i = 1; i < n; ++i) {
        term *= (q + i - 1) / i;
        result += term * differences[n - i - 1][i];
    }

    return result;
}

int main() {
    int n;
    cout << "Введите количество узлов интерполяции: ";
    cin >> n;

    double x[10], y[10];

    cout << "Введите значения x и y:\n";
    for (int i = 0; i < n; ++i) {
        cout << "x[" << i << "] = ";
        cin >> x[i];
        cout << "y[" << i << "] = ";
        cin >> y[i];
    }

    double value;
    cout << "Введите значение x для интерполяции: ";
    cin >> value;

    double firstResult = FirstNewton(x, y, n, value);
    double secondResult = SecondNewton(x, y, n, value);

    cout << "Результат по первой формуле Ньютона: " << firstResult << endl;
    cout << "Результат по второй формуле Ньютона: " << secondResult << endl;

    return 0;
}