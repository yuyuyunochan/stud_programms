#include <iostream>
#include <cmath>
using namespace std;
const int N = 3;

void Yacobian(double x[], double M[N][N])
{
    M[0][0] = 2 * x[0];
    M[0][1] = 2 * x[1];
    M[0][2] = 2 * x[2];

    M[1][0] = 4 * x[0];
    M[1][1] = 2 * x[1];
    M[1][2] = -4;

    M[2][0] = 6 * x[0];
    M[2][1] = -4;
    M[2][2] = 2 * x[2];
}

void Right(double x[], double F[])
{
    F[0] = x[0] * x[0] + x[1] * x[1] + x[2] * x[2] - 1;
    F[1] = 2 * x[0] * x[0] + x[1] * x[1] - 4 * x[2];
    F[2] = 3 * x[0] * x[0] - 4 * x[1] + x[2] * x[2];
}

void Gauss(double A[N][N], double b[], double x[])
{
    double temp;
    for (int i = 0; i < N; i++)
    {
        int maxRow = i;
        for (int j = i + 1; j < N; j++)
        {
            if (fabs(A[j][i]) > fabs(A[maxRow][i]))
            {
                maxRow = j;
            }
        }

        for (int j = 0; j < N; j++)
        {
            temp = A[i][j];
            A[i][j] = A[maxRow][j];
            A[maxRow][j] = temp;
        }
        temp = b[i];
        b[i] = b[maxRow];
        b[maxRow] = temp;

        for (int j = i + 1; j < N; j++)
        {
            double element = A[j][i] / A[i][i];
            for (int k = i; k < N; k++)
            {
                A[j][k] -= element * A[i][k];
            }
            b[j] -= element * b[i];
        }
    }

    for (int i = N - 1; i >= 0; i--)
    {
        x[i] = b[i];
        for (int j = i + 1; j < N; j++)
        {
            x[i] -= A[i][j] * x[j];
        }
        x[i] /= A[i][i];
    }
}

void InverseMatrix(double x[])
{
    double M[N][N], Jinv[N][N], F[N], Y[N];
    double epsilon = 1e-6;
    int maxIterations = 100;
    int iteration = 0;

    cout << "Метод Ньютона с вычислением обратной матрицы:\n";
    do
    {
        Yacobian(x, M);
        Right(x, F);

        double det = M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) -
                     M[0][1] * (M[1][0] * M[2][2] - M[1][2] * M[2][0]) +
                     M[0][2] * (M[1][0] * M[2][1] - M[1][1] * M[2][0]);

        Jinv[0][0] = (M[1][1] * M[2][2] - M[1][2] * M[2][1]) / det;
        Jinv[0][1] = -(M[0][1] * M[2][2] - M[0][2] * M[2][1]) / det;
        Jinv[0][2] = (M[0][1] * M[1][2] - M[0][2] * M[1][1]) / det;

        Jinv[1][0] = -(M[1][0] * M[2][2] - M[1][2] * M[2][0]) / det;
        Jinv[1][1] = (M[0][0] * M[2][2] - M[0][2] * M[2][0]) / det;
        Jinv[1][2] = -(M[0][0] * M[1][2] - M[0][2] * M[1][0]) / det;

        Jinv[2][0] = (M[1][0] * M[2][1] - M[1][1] * M[2][0]) / det;
        Jinv[2][1] = -(M[0][0] * M[2][1] - M[0][1] * M[2][0]) / det;
        Jinv[2][2] = (M[0][0] * M[1][1] - M[0][1] * M[1][0]) / det;

        for (int i = 0; i < N; i++)
        {
            Y[i] = 0;
            for (int j = 0; j < N; j++)
            {
                Y[i] += Jinv[i][j] * F[j];
            }
        }

        for (int i = 0; i < N; i++)
        {
            x[i] -= Y[i];
        }

        iteration++;
        cout << "Итерация " << iteration << ": ";
        for (int i = 0; i < N; i++)
        {
            cout << "x[" << i << "] = " << x[i] << " ";
        }
        cout << endl;
    } while (iteration < maxIterations && sqrt(Y[0] * Y[0] + Y[1] * Y[1] + Y[2] * Y[2]) > epsilon);

    cout << "Количество итераций метода Ньютона с вычислением обратной матрицы: " << iteration << "\n";
}
void NotInverseMatrix(double x[])
{
    double M[N][N], F[N], Y[N];
    double epsilon = 1e-6;
    int maxIterations = 100;
    int iteration = 0;

    cout << "Метод Ньютона без вычисления обратной матрицы:\n";
    do
    {
        Yacobian(x, M);
        Right(x, F);

        Gauss(M, F, Y);

        for (int i = 0; i < N; i++)
        {
            x[i] -= Y[i];
        }

        iteration++;
        cout << "Итерация " << iteration << ": ";
        for (int i = 0; i < N; i++)
        {
            cout << "x[" << i << "] = " << x[i] << " ";
        }
        cout << endl;
    } while (iteration < maxIterations && sqrt(Y[0] * Y[0] + Y[1] * Y[1] + Y[2] * Y[2]) > epsilon);

    cout << "Количество итераций метода Ньютона без вычисления обратной матрицы: " << iteration << "\n";
}

int main()
{
    double X_Start[N] = {0.5, 0.5, 0.5};
    double xNewtonWithoutInverse[N] = {0.5, 0.5, 0.5};

    InverseMatrix(X_Start);
    cout << "\n";

    NotInverseMatrix(xNewtonWithoutInverse);

    return 0;
}