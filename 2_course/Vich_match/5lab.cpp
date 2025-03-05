#include <iostream>

double lagrange(double x[], double y[], int n, double point) {
    double value = 0.0;

    for (int i = 0; i < n; ++i) {
        double term = y[i];
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                term *= (point - x[j]) / (x[i] - x[j]);
            }
        }
        value += term;
    }

    return value;
}

int main() {

    const int n = 3;
    double x[n] = {100, 121, 144};
    double y[n] = {10, 11, 12};

    double point = 115;

    double result = lagrange(x, y, n, point);

    std::cout << "Интерполированное значение в точке " << point << " равно " << result << std::endl;

    return 0;
}