#include <iostream>
#include <cmath>
#include <complex>

using namespace std;

const double PI = 3.14;

void A_coefficient(int n, double y[], complex<double> A[]) {
    for (int j = -n/2; j <= n/2; ++j) {
        A[j + n/2] = 0;
        for (int k = 0; k < n; ++k) {
            A[j + n/2] += y[k] * exp(complex<double>(0, -2 * PI * j * k / n));
        }
        A[j + n/2] /= n;
    }
}

double trigonometry(int n, double x0, double h, complex<double> A[], double x) {
    complex<double> result(0, 0);
    for (int j = -n/2; j <= n/2; ++j) {
        result += A[j + n/2] * exp(complex<double>(0, 2 * PI * j * (x - x0) / (n * h)));
    }
    return result.real();
}

int main() {
    int n = 3;
    double y[] = {10, 11, 12};
    double x0 = 0;
    double h = 1;

    complex<double> A[n];

    A_coefficient(n, y, A);

    double x = 115;
    double result = trigonometry(n, x0, h, A, x);

    cout << "Интерполированное значение в точке x = " << x << " равно: " << result << endl;

    return 0;
}