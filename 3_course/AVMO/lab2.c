#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

typedef struct
{
    long long num;
    long long den;
} Fraction;

long long gcd(long long a, long long b)
{
    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;
    while (b)
    {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

Fraction reduce(Fraction f)
{
    if (f.num == 0)
    {
        f.den = 1;
        return f;
    }
    if (f.den < 0)
    {
        f.num = -f.num;
        f.den = -f.den;
    }
    long long g = gcd(f.num < 0 ? -f.num : f.num, f.den);
    f.num /= g;
    f.den /= g;
    return f;
}

Fraction make_fraction(long long n, long long d)
{
    Fraction f = {n, d};
    return reduce(f);
}

Fraction add_frac(Fraction a, Fraction b)
{
    Fraction r = {a.num * b.den + b.num * a.den, a.den * b.den};
    return reduce(r);
}

Fraction sub_frac(Fraction a, Fraction b)
{
    Fraction r = {a.num * b.den - b.num * a.den, a.den * b.den};
    return reduce(r);
}

Fraction mul_frac(Fraction a, Fraction b)
{
    Fraction r = {a.num * b.num, a.den * b.den};
    return reduce(r);
}

Fraction div_frac(Fraction a, Fraction b)
{
    if (b.num == 0)
    {
        fprintf(stderr, "Деление на ноль!\n");
        exit(1);
    }
    Fraction r = {a.num * b.den, a.den * b.num};
    return reduce(r);
}

int is_zero(Fraction f) { return f.num == 0; }

double abs_frac_dbl(Fraction f)
{
    double v = (double)f.num / (double)f.den;
    return v < 0 ? -v : v;
}

void print_frac(Fraction f)
{
    f = reduce(f);
    if (f.den == 1)
        printf("%lld", f.num);
    else
        printf("%lld/%lld", f.num, f.den);
}

#define MAX_SIZE 10

Fraction orig[MAX_SIZE][MAX_SIZE + 1];
int m, n;

void print_matrix_mn(Fraction mat[][MAX_SIZE + 1], int rows, int cols_total, const char *title)
{
    printf("\n--- %s ---\n", title);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols_total; j++)
        {
            print_frac(mat[i][j]);
            if (j == cols_total - 2)
                printf("  | ");
            else
                printf("  ");
        }
        printf("\n");
    }
}

int solve_subsystem(int basis[], int r, Fraction sol[])
{
    Fraction sub[MAX_SIZE][MAX_SIZE + 1];
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < r; j++)
            sub[i][j] = orig[i][basis[j]];
        sub[i][r] = orig[i][n];
    }

    int current_row = 0;
    int pivot_row_for_col[MAX_SIZE];
    for (int j = 0; j < r; j++)
        pivot_row_for_col[j] = -1;

    for (int col = 0; col < r && current_row < m; col++)
    {
        int best = -1;
        double best_val = 0;
        for (int i = current_row; i < m; i++)
        {
            double v = abs_frac_dbl(sub[i][col]);
            if (v > best_val)
            {
                best_val = v;
                best = i;
            }
        }
        if (best == -1 || is_zero(sub[best][col]))
            return 0;

        if (best != current_row)
            for (int j = 0; j <= r; j++)
            {
                Fraction t = sub[current_row][j];
                sub[current_row][j] = sub[best][j];
                sub[best][j] = t;
            }

        Fraction pv = sub[current_row][col];
        for (int j = col; j <= r; j++)
            sub[current_row][j] = div_frac(sub[current_row][j], pv);

        for (int i = 0; i < m; i++)
        {
            if (i != current_row && !is_zero(sub[i][col]))
            {
                Fraction f = sub[i][col];
                for (int j = col; j <= r; j++)
                    sub[i][j] = sub_frac(sub[i][j], mul_frac(f, sub[current_row][j]));
            }
        }
        pivot_row_for_col[col] = current_row;
        current_row++;
    }

    if (current_row < r)
        return 0;

    for (int i = current_row; i < m; i++)
    {
        if (!is_zero(sub[i][r]))
            return 0;
    }

    for (int j = 0; j < n; j++)
        sol[j] = make_fraction(0, 1);
    for (int col = 0; col < r; col++)
    {
        int row = pivot_row_for_col[col];
        sol[basis[col]] = sub[row][r];
    }
    return 1;
}

int combo[MAX_SIZE];
int solution_count = 0;

void enumerate(int start, int depth, int r)
{
    if (depth == r)
    {
        Fraction sol[MAX_SIZE];
        if (solve_subsystem(combo, r, sol))
        {
            solution_count++;
            printf("\nБазисное решение %d  (базисные столбцы:", solution_count);
            for (int j = 0; j < r; j++)
                printf(" x_%d", combo[j] + 1);
            printf(")\n");
            for (int j = 0; j < n; j++)
            {
                printf("  x_%d = ", j + 1);
                print_frac(sol[j]);
                printf("\n");
            }
        }
        return;
    }
    for (int i = start; i < n; i++)
    {
        combo[depth] = i;
        enumerate(i + 1, depth + 1, r);
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    char filename[256];
    printf("Введите имя файла: ");
    if (scanf("%255s", filename) != 1)
    {
        fprintf(stderr, "Ошибка чтения имени файла.\n");
        return 1;
    }

    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        fprintf(stderr, "Не удалось открыть файл '%s'.\n", filename);
        return 1;
    }

    if (fscanf(fp, "%d %d", &m, &n) != 2 || m <= 0 || n <= 0 || m > MAX_SIZE || n > MAX_SIZE)
    {
        fprintf(stderr, "Некорректные размеры матрицы.\n");
        fclose(fp);
        return 1;
    }

    for (int i = 0; i < m; i++)
        for (int j = 0; j <= n; j++)
        {
            long long val;
            if (fscanf(fp, "%lld", &val) != 1)
            {
                fprintf(stderr, "Ошибка чтения элемента [%d][%d].\n", i, j);
                fclose(fp);
                return 1;
            }
            orig[i][j] = make_fraction(val, 1);
        }
    fclose(fp);

    printf("Система: %d уравнений, %d переменных\n", m, n);
    print_matrix_mn(orig, m, n + 1, "Исходная расширенная матрица");

    Fraction mat[MAX_SIZE][MAX_SIZE + 1];
    for (int i = 0; i < m; i++)
        for (int j = 0; j <= n; j++)
            mat[i][j] = orig[i][j];

    int rank = 0;
    for (int col = 0; col < n && rank < m; col++)
    {
        int best = -1;
        double best_val = 0;
        for (int i = rank; i < m; i++)
        {
            double v = abs_frac_dbl(mat[i][col]);
            if (v > best_val)
            {
                best_val = v;
                best = i;
            }
        }
        if (best == -1 || is_zero(mat[best][col]))
            continue;

        if (best != rank)
        {
            for (int j = 0; j <= n; j++)
            {
                Fraction t = mat[rank][j];
                mat[rank][j] = mat[best][j];
                mat[best][j] = t;
            }
            printf("Перестановка строк %d и %d\n", rank + 1, best + 1);
        }

        Fraction pv = mat[rank][col];
        for (int j = col; j <= n; j++)
            mat[rank][j] = div_frac(mat[rank][j], pv);

        for (int i = 0; i < m; i++)
        {
            if (i != rank && !is_zero(mat[i][col]))
            {
                Fraction f = mat[i][col];
                for (int j = col; j <= n; j++)
                    mat[i][j] = sub_frac(mat[i][j], mul_frac(f, mat[rank][j]));
            }
        }

        char buf[128];
        sprintf(buf, "После исключения по столбцу %d", col + 1);
        print_matrix_mn(mat, m, n + 1, buf);
        rank++;
    }

    printf("\nРанг системы: %d\n", rank);

    /* Проверяем совместность */
    for (int i = rank; i < m; i++)
    {
        int all_zero = 1;
        for (int j = 0; j < n; j++)
            if (!is_zero(mat[i][j]))
            {
                all_zero = 0;
                break;
            }
        if (all_zero && !is_zero(mat[i][n]))
        {
            printf("Система несовместна.\n");
            return 0;
        }
    }

    printf("Свободных переменных: %d\n", n - rank);
    printf("Перебор C(%d,%d) = комбинаций базисов\n\n", n, rank);

    printf("БАЗИСНЫЕ РЕШЕНИЯ\n");
    enumerate(0, 0, rank);

    if (solution_count == 0)
        printf("\nБазисных решений не найдено.\n");
    else
        printf("\nВсего базисных решений: %d\n", solution_count);

    return 0;
}