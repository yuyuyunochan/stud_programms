#include <iostream>
#include <cmath>
#include <functional>

using namespace std;

double trapeziafunction(const std::function<double(double)>& f, double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.5 * (f(a) + f(b));
    for (int i = 1; i < n; ++i) {
        double x = a + i * h;
        sum += f(x);
    }
    return sum * h;
}

int main() {

    cout << "Введите функцию f(x): ";
    string funcStr;
    cin >> funcStr;

    cout << "Введите нижний предел интегрирования a: ";
    double a;
    cin >> a;

    cout << "Введите верхний предел интегрирования b: ";
    double b;
    cin >> b;

    cout << "Введите допустимую погрешность ε: ";
    double epsilon;
    cin >> epsilon;


    auto f = [&](double x) -> double {
        return sin(x);
    };

    int n = 1;
    double h = b - a;

    double I_n, I_n_2;

    do {
        I_n = trapeziafunction(f, a, b, n);
        n *= 2;
        h /= 2;
        I_n_2 = trapeziafunction(f, a, b, n);

    } while (std::fabs(I_n - I_n_2) >= 3 * epsilon);

    double I_correct = I_n_2 - (1.0 / 3.0) * (I_n - I_n_2);

    cout << "Интеграл с шагом h: " << I_n << endl;
    cout << "Интеграл с шагом h/2: " << I_n_2 << endl;
    cout << "Корректированный интеграл: " << I_correct << endl;

    return 0;
}