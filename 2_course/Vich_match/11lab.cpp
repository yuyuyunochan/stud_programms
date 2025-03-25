#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct Point {
    double x;
    double y;
};

void printMatrix(double matrix[3][3], double b[3]) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            cout << matrix[i][j] << "\t";
        }
        cout << "| " << b[i] << endl;
    }
}

void gaussianElimination(double C[3][3], double b[3], double coefficients[3]) {
    // Прямой ход метода Гаусса
    for (int p = 0; p < 3; ++p) {
        // Поиск ведущего элемента
        int maxRow = p;
        for (int i = p + 1; i < 3; ++i) {
            if (abs(C[i][p]) > abs(C[maxRow][p])) {
                maxRow = i;
            }
        }
        // Перестановка строк
        if (maxRow != p) {
            swap(C[p], C[maxRow]);
            swap(b[p], b[maxRow]);
        }
        // Нормализация строки
        double div = C[p][p];
        for (int j = p; j < 3; ++j) {
            C[p][j] /= div;
        }
        b[p] /= div;
        // Исключение переменной
        for (int i = p + 1; i < 3; ++i) {
            double factor = C[i][p];
            for (int j = p; j < 3; ++j) {
                C[i][j] -= factor * C[p][j];
            }
            b[i] -= factor * b[p];
        }
    }
    // Обратный ход
    for (int i = 2; i >= 0; --i) {
        coefficients[i] = b[i];
        for (int j = i + 1; j < 3; ++j) {
            coefficients[i] -= coefficients[j] * C[i][j];
        }
    }
}

int main() {
    vector<Point> points = {
        {0, 0},
        {1, 1},
        {2, 4},
        {3, 9}
    };

    double C[3][3] = {{0}};
    double b[3] = {0};

    for (const auto& p : points) {
        double g0 = 1.0;
        double g1 = p.x;
        double g2 = sqrt(p.x);

        C[0][0] += g0 * g0;
        C[0][1] += g0 * g1;
        C[0][2] += g0 * g2;

        C[1][0] += g1 * g0;
        C[1][1] += g1 * g1;
        C[1][2] += g1 * g2;

        C[2][0] += g2 * g0;
        C[2][1] += g2 * g1;
        C[2][2] += g2 * g2;

        b[0] += p.y * g0;
        b[1] += p.y * g1;
        b[2] += p.y * g2;
    }

    double coefficients[3] = {0};
    gaussianElimination(C, b, coefficients);

    cout << "Коэффициенты аппроксимации:" << endl;
    cout << "a = " << coefficients[0] << endl;
    cout << "b = " << coefficients[1] << endl;
    cout << "c = " << coefficients[2] << endl;

    return 0;
}