#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 60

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
    return a == 0 ? 1 : a;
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
        f.num *= -1;
        f.den *= -1;
    }

    long long g = gcd(f.num, f.den);
    f.num /= g;
    f.den /= g;
    return f;
}

Fraction make(long long n, long long d)
{
    Fraction f = {n, d};
    return reduce(f);
}

Fraction add(Fraction a, Fraction b)
{
    return reduce(make(a.num * b.den + b.num * a.den, a.den * b.den));
}

Fraction sub(Fraction a, Fraction b)
{
    return reduce(make(a.num * b.den - b.num * a.den, a.den * b.den));
}

Fraction mul(Fraction a, Fraction b)
{
    return reduce(make(a.num * b.num, a.den * b.den));
}

Fraction divf(Fraction a, Fraction b)
{
    if (b.num == 0)
    {
        printf("Деление на ноль\n");
        exit(1);
    }
    return reduce(make(a.num * b.den, a.den * b.num));
}

int is_zero(Fraction f) { return f.num == 0; }
int is_neg(Fraction f) { return f.num < 0; }

void print_frac(Fraction f)
{
    f = reduce(f);
    if (f.den == 1)
        printf("%lld", f.num);
    else
        printf("%lld/%lld", f.num, f.den);
}

Fraction T[MAX][MAX];
int basis[MAX];
int is_artificial[MAX];
int active_col[MAX];

int m, n;
int total;

void print_table(int rows)
{
    printf("\n------------------------------------------------------------------\n");
    printf("б.п.\t|\t1\t");

    for (int j = 1; j <= total; j++)
        if (active_col[j])
            printf("x%d\t", j);

    printf("\n");

    for (int i = 0; i < rows; i++)
    {
        if (i < m)
            printf("x%d\t|\t", basis[i]);
        else if (i == m)
            printf("Z\t|\t");
        else
            printf("M\t|\t");

        print_frac(T[i][0]);
        printf("\t");

        for (int j = 1; j <= total; j++)
        {
            if (active_col[j])
            {
                print_frac(T[i][j]);
                printf("\t");
            }
        }
        printf("\n");
    }
}

int pivot_col(int row)
{
    int col = -1;
    Fraction min = make(0, 1);

    for (int j = 1; j <= total; j++)
    {
        if (!active_col[j])
            continue;

        if (is_neg(T[row][j]))
        {
            if (col == -1 ||
                T[row][j].num * min.den <
                    min.num * T[row][j].den)
            {
                col = j;
                min = T[row][j];
            }
        }
    }
    return col;
}

int pivot_row(int col)
{
    int row = -1;

    for (int i = 0; i < m; i++)
    {
        if (!is_zero(T[i][col]) && !is_neg(T[i][col]))
        {
            if (row == -1)
                row = i;
            else
            {
                Fraction r1 = divf(T[i][0], T[i][col]);
                Fraction r2 = divf(T[row][0], T[row][col]);

                if (r1.num * r2.den < r2.num * r1.den)
                    row = i;
            }
        }
    }
    return row;
}

void pivot(int row, int col, int rows)
{
    int leaving = basis[row];
    Fraction p = T[row][col];

    printf("\nРазрешающий элемент: ");
    print_frac(p);
    printf(" (строка %d, столбец x%d)\n\n", row + 1, col);
    printf("Деление разрешающей строки:\n");
    for (int j = 0; j <= total; j++)
    {
        printf("a[%d,%d] = ", row, j);
        print_frac(T[row][j]);
        printf(" / ");
        print_frac(p);
        printf("\n");

        T[row][j] = divf(T[row][j], p);
    }

    // Обнуляем столбец
    printf("\nОбнуление остальных строк:\n");
    for (int i = 0; i < rows; i++)
    {
        if (i == row)
            continue;

        Fraction factor = T[i][col];

        for (int j = 0; j <= total; j++)
        {
            if (!is_zero(factor))
            {
                printf("a[%d,%d] = ", i, j);
                print_frac(T[i][j]);
                printf(" - (");
                print_frac(factor);
                printf(" * ");
                print_frac(T[row][j]);
                printf(")\n");

                T[i][j] = sub(T[i][j], mul(factor, T[row][j]));
            }
        }
    }

    basis[row] = col;

    if (is_artificial[leaving])
    {
        active_col[leaving] = 0;
        printf("Искусственная переменная x%d вычеркнута\n", leaving);
    }
}

void canonicalize_Z()
{
    for (int i = 0; i < m; i++)
    {
        int bcol = basis[i];

        if (!is_zero(T[m][bcol]))
        {
            Fraction factor = T[m][bcol];

            for (int j = 0; j <= total; j++)
            {
                T[m][j] = sub(T[m][j], mul(factor, T[i][j]));
            }
        }
    }
}
void build_M_row()
{
    for (int j = 0; j <= total; j++)
        T[m + 1][j] = make(0, 1);
    for (int j = 1; j <= total; j++)
        if (is_artificial[j])
            T[m + 1][j] = make(1, 1);

    for (int i = 0; i < m; i++)
    {
        if (is_artificial[basis[i]])
        {
            for (int j = 0; j <= total; j++)
                T[m + 1][j] = sub(T[m + 1][j], T[i][j]);
        }
    }
}

int check_feasible()
{
    for (int i = 0; i < m; i++)
    {
        if (is_artificial[basis[i]] &&
            !is_zero(T[i][0]))
            return 0;
    }
    return 1;
}

void remove_artificial()
{
    for (int j = 1; j <= total; j++)
        if (is_artificial[j])
            active_col[j] = 0;
}
int find_natural_basis(int row)
{
    for (int j = 1; j <= total; j++)
    {
        if (!active_col[j])
            continue;

        if (T[row][j].num == 1 && T[row][j].den == 1)
        {
            int ok = 1;

            for (int i = 0; i < m; i++)
            {
                if (i != row && !is_zero(T[i][j]))
                {
                    ok = 0;
                    break;
                }
            }

            if (ok)
                return j;
        }
    }

    return -1;
}
int is_basic(int col)
{
    for (int i = 0; i < m; i++)
        if (basis[i] == col)
            return 1;
    return 0;
}

int main()
{
    FILE *f = fopen("input.txt", "r");
    if (!f)
    {
        printf("Нет input.txt\n");
        return 1;
    }

    fscanf(f, "%d%d", &m, &n);

    char type[4];
    fscanf(f, "%3s", type);

    long long c[MAX];
    for (int i = 0; i < n; i++)
        fscanf(f, "%lld", &c[i]);

    int was_min = 0;
    if (strcmp(type, "min") == 0)
    {
        was_min = 1;
        for (int i = 0; i < n; i++)
            c[i] *= -1;
    }

    total = n;

    for (int i = 0; i < MAX; i++)
    {
        active_col[i] = 1;
        is_artificial[i] = 0;
        basis[i] = 0;
    }

    char sign[3];
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            long long x;
            fscanf(f, "%lld", &x);
            T[i][j + 1] = make(x, 1);
        }

        fscanf(f, "%2s", sign);

        long long b;
        fscanf(f, "%lld", &b);
        T[i][0] = make(b, 1);

        if (T[i][0].num < 0)
        {
            for (int j = 0; j <= total; j++)
                T[i][j] = make(-T[i][j].num, T[i][j].den);

            if (strcmp(sign, "<=") == 0)
                strcpy(sign, ">=");
            else if (strcmp(sign, ">=") == 0)
                strcpy(sign, "<=");
        }

        if (strcmp(sign, "<=") == 0)
        {
            total++;
            for (int k = 0; k <= m + 1; k++)
                T[k][total] = make(0, 1);

            T[i][total] = make(1, 1);
            basis[i] = total;
        }
        else if (strcmp(sign, ">=") == 0)
        {
            total++;
            for (int k = 0; k <= m + 1; k++)
                T[k][total] = make(0, 1);

            T[i][total] = make(-1, 1);

            total++;
            for (int k = 0; k <= m + 1; k++)
                T[k][total] = make(0, 1);

            T[i][total] = make(1, 1);
            basis[i] = total;
            is_artificial[total] = 1;
        }
    }

    fclose(f);

    for (int i = 0; i < m; i++)
    {
        if (basis[i] != 0)
            continue;

        int natural = find_natural_basis(i);

        if (natural != -1)
            basis[i] = natural;
        else
        {
            total++;
            for (int k = 0; k <= m + 1; k++)
                T[k][total] = make(0, 1);

            T[i][total] = make(1, 1);
            basis[i] = total;
            is_artificial[total] = 1;
        }
    }

    for (int j = 0; j <= total; j++)
        T[m][j] = make(0, 1);

    for (int j = 0; j < n; j++)
        T[m][j + 1] = make(-c[j], 1);

    canonicalize_Z();
    build_M_row();

    printf("\nМетод искусственного базиса\n");

    while (1)
    {
        print_table(m + 2);

        int col = pivot_col(m + 1);
        if (col == -1)
            break;

        int row = pivot_row(col);
        if (row == -1)
        {
            printf("Не ограничена\n");
            return 0;
        }

        pivot(row, col, m + 2);
    }

    if (!check_feasible())
    {
        printf("Система ограничений несовместна\n");
        return 0;
    }

    remove_artificial();
    printf("Симплекс-метод");
    while (1)
    {
        print_table(m + 1);

        int col = pivot_col(m);
        if (col == -1)
            break;

        int row = pivot_row(col);
        if (row == -1)
        {
            printf("Функция не ограничена\n");
            return 0;
        }

        pivot(row, col, m + 1);
    }

    int has_alternative = 0;
    int alt_col = -1;

    for (int j = 1; j <= total; j++)
    {
        if (!active_col[j])
            continue;

        if (is_basic(j))
            continue;

        if (is_zero(T[m][j]))
        {
            has_alternative = 1;
            alt_col = j;
            break;
        }
    }

    if (has_alternative)
    {
        printf("\nОбнаружено бесконечное множество решений\n");
        printf("Альтернативный столбец: x%d\n", alt_col);

        Fraction sol1[MAX];
        for (int i = 0; i < n; i++)
            sol1[i] = make(0, 1);

        for (int i = 0; i < m; i++)
            if (basis[i] <= n)
                sol1[basis[i] - 1] = T[i][0];

        int row = pivot_row(alt_col);

        if (row != -1)
        {
            pivot(row, alt_col, m + 1);
            print_table(m + 1);

            Fraction sol2[MAX];
            for (int i = 0; i < n; i++)
                sol2[i] = make(0, 1);

            for (int i = 0; i < m; i++)
                if (basis[i] <= n)
                    sol2[basis[i] - 1] = T[i][0];

            printf("\nПервое решение:\n");
            for (int i = 0; i < n; i++)
            {
                printf("x%d = ", i + 1);
                print_frac(sol1[i]);
                printf("\n");
            }

            printf("\nВторое решение:\n");
            for (int i = 0; i < n; i++)
            {
                printf("x%d = ", i + 1);
                print_frac(sol2[i]);
                printf("\n");
            }

            printf("\nОбщее решение:\n");
            printf("0 ≤ λ ≤ 1\n");

            for (int i = 0; i < n; i++)
            {
                printf("x%d(λ) = ", i + 1);
                print_frac(sol1[i]);
                printf(" + (");

                Fraction diff = sub(sol2[i], sol1[i]);
                print_frac(diff);

                printf("λ)\n");
            }
        }
    }

    printf("\nРЕШЕНИЕ\n");

    Fraction sol[MAX];
    for (int i = 0; i < n; i++)
        sol[i] = make(0, 1);

    for (int i = 0; i < m; i++)
        if (basis[i] <= n)
            sol[basis[i] - 1] = T[i][0];

    for (int i = 0; i < n; i++)
    {
        printf("x%d = ", i + 1);
        print_frac(sol[i]);
        printf("\n");
    }

    Fraction Z = make(0, 1);
    for (int i = 0; i < n; i++)
        Z = add(Z, mul(make(c[i], 1), sol[i]));

    if (was_min)
        Z.num *= -1;

    printf("\nZ %s = Z(", was_min ? "min" : "max");

    for (int i = 0; i < n; i++)
    {
        print_frac(sol[i]);
        if (i != n - 1)
            printf(", ");
    }

    printf(") = ");
    print_frac(Z);
    printf("\n");

    return 0;
}