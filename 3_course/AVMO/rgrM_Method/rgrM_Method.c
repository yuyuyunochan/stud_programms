#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif
#define MAX 20

typedef struct
{
    long long num;
    long long den;
} Fraction;

Fraction T[MAX][MAX];
int basis[MAX];
int is_artificial[MAX];
int active_col[MAX];

int m, n;
int total;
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
void parse_equation(char *line, int row)
{
    char *ptr = line;
    long long sign = 1;

    while (*ptr)
    {
        if (*ptr == '+')
        {
            sign = 1;
            ptr++;
        }
        else if (*ptr == '-')
        {
            sign = -1;
            ptr++;
        }
        else if (*ptr == 'x')
        {
            long long coef = sign;

            char *start = ptr - 1;
            if (start >= line && (*(start) >= '0' && *(start) <= '9'))
            {
                coef = 0;
                char *num_start = start;

                while (num_start > line &&
                       (*(num_start - 1) >= '0' && *(num_start - 1) <= '9'))
                    num_start--;

                sscanf(num_start, "%lld", &coef);
                coef *= sign;
            }

            int index;
            sscanf(ptr + 1, "%d", &index);

            T[row][index] = make(coef, 1);
            ptr++;
        }
        else if (*ptr == '=')
        {
            long long b;
            sscanf(ptr + 1, "%lld", &b);
            T[row][0] = make(b, 1);
            break;
        }
        else
        {
            ptr++;
        }
    }

    if (T[row][0].num < 0)
    {
        for (int j = 0; j < MAX; j++)
        {
            T[row][j].num *= -1;
        }
    }
}
void parse_objective(char *line)
{
    char *ptr = strchr(line, '=');
    if (!ptr)
        return;

    ptr++;
    long long sign = 1;

    while (*ptr && strncmp(ptr, "->", 2) != 0)
    {
        if (*ptr == '+')
        {
            sign = 1;
            ptr++;
        }
        else if (*ptr == '-')
        {
            sign = -1;
            ptr++;
        }
        else if (*ptr == 'x')
        {
            long long coef = sign;

            char *start = ptr - 1;
            if (start >= line && (*(start) >= '0' && *(start) <= '9'))
            {
                coef = 0;
                char *num_start = start;

                while (num_start > line && (*(num_start - 1) >= '0' && *(num_start - 1) <= '9'))
                    num_start--;

                sscanf(num_start, "%lld", &coef);
                coef *= sign;
            }

            int index;
            sscanf(ptr + 1, "%d", &index);

            T[m][index] = make(-coef, 1);
            ptr++;
        }
        else
        {
            ptr++;
        }
    }

    T[m][0] = make(0, 1);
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

void print_table(int rows, int pivot_column)
{
    printf("\n------------------------------------------------------------------\n");
    printf("б.п.\t|\t1\t");

    for (int j = 1; j <= total; j++)
        if (active_col[j])
            printf("x%d\t", j);
    if (pivot_column != -1)
        printf("С.О.");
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

        if (i < m && pivot_column != -1)
        {
            if (!is_zero(T[i][pivot_column]) && !is_neg(T[i][pivot_column]))
            {
                Fraction ratio = divf(T[i][0], T[i][pivot_column]);
                print_frac(ratio);
            }
            else
            {
                printf("—");
            }
        }
        else
        {
            if (i >= m)
                printf(" ");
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

    printf("\nПересчет элементов таблицы:\n");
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

int is_basic(int col)
{
    for (int i = 0; i < m; i++)
        if (basis[i] == col)
            return 1;
    return 0;
}

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    FILE *f = fopen("input4.txt", "r");
    if (!f)
    {
        printf("Ошибка: Файл input.txt не найден\n");
        return 1;
    }

    char line[512];

    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
            T[i][j] = make(0, 1);
        active_col[i] = 1;
        is_artificial[i] = 0;
        basis[i] = 0;
    }

    m = 0;
    n = 0;

    while (fgets(line, sizeof(line), f))
    {
        if (strncmp(line, "Z", 1) == 0)
            break;
        parse_equation(line, m);
        for (int j = 1; j < MAX; j++)
            if (!is_zero(T[m][j]) && j > n)
                n = j;
        m++;
    }

    total = n;
    parse_objective(line);
    fclose(f);

    for (int i = 0; i < m; i++)
    {
        int found = -1;
        for (int j = 1; j <= total; j++)
        {
            if (T[i][j].num == 1 && T[i][j].den == 1)
            {
                int ok = 1;
                for (int k = 0; k < m; k++)
                    if (k != i && !is_zero(T[k][j]))
                    {
                        ok = 0;
                        break;
                    }
                if (ok)
                {
                    found = j;
                    break;
                }
            }
        }

        if (found != -1)
            basis[i] = found;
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

    canonicalize_Z();
    build_M_row();

    printf("\nМетод искусственного базиса\n");
    while (1)
    {
        int col = pivot_col(m + 1);
        print_table(m + 2, col);
        if (col == -1)
            break;
        int row = pivot_row(col);
        if (row == -1)
        {
            printf("\nОбласть допустимых решений не ограничена\n");
            return 0;
        }
        pivot(row, col, m + 2);
    }

    if (!check_feasible())
    {
        printf("Система ограничений несовместна, так как искусственные переменные не смогли выйти из базиса:\n");
        for (int i = 0; i < m; i++)
            if (is_artificial[basis[i]] && !is_zero(T[i][0]))
            {
                printf("x%d = ", basis[i]);
                print_frac(T[i][0]);
                printf("\n");
            }
        return 0;
    }

    remove_artificial();

    printf("\nСимплекс-метод\n");
    while (1)
    {
        int col = pivot_col(m);
        print_table(m + 1, col);
        if (col == -1)
            break;
        int row = pivot_row(col);
        if (row == -1)
        {
            printf("\nФункция не ограничена: в столбце x%d нет положительных элементов для выбора разрешающей строки\n", col);
            return 0;
        }
        pivot(row, col, m + 1);
    }

    Fraction X1[MAX], X2[MAX];
    for (int i = 0; i < n; i++)
        X1[i] = make(0, 1);
    for (int i = 0; i < m; i++)
        if (basis[i] <= n)
            X1[basis[i] - 1] = T[i][0];

    int alt_col = -1;
    for (int j = 1; j <= n; j++)
    {
        if (active_col[j] && !is_basic(j) && is_zero(T[m][j]))
        {
            for (int i = 0; i < m; i++)
                if (T[i][j].num > 0)
                {
                    alt_col = j;
                    break;
                }
            if (alt_col != -1)
                break;
        }
    }

    if (alt_col == -1)
    {
        printf("\nОптимальное решение единственно:\n");
        for (int i = 0; i < n; i++)
        {
            printf("x%d = ", i + 1);
            print_frac(X1[i]);
            printf("\n");
        }
        printf("Z max = ");
        print_frac(T[m][0]);
    }
    else
    {
        printf("\nЗадача имеет бесконечно много решений\n");
        printf("Найдена вторая оптимальная вершина через столбец x%d:\n", alt_col);

        int a_row = pivot_row(alt_col);
        pivot(a_row, alt_col, m + 1);
        print_table(m + 1, -1);

        for (int i = 0; i < n; i++)
            X2[i] = make(0, 1);
        for (int i = 0; i < m; i++)
            if (basis[i] <= n)
                X2[basis[i] - 1] = T[i][0];

        printf("\nОбщее решение:\n");
        printf("X* = { ");
        for (int i = 0; i < n; i++)
        {

            Fraction coef1 = X1[i];
            Fraction coef2 = X2[i];

            if (is_zero(coef1) && is_zero(coef2))
            {
                printf("0");
            }

            else if (!is_zero(coef1) && is_zero(coef2))
            {
                printf("");
                print_frac(coef1);
                printf(" - ");
                print_frac(coef1);
                printf("λ");
            }

            else if (is_zero(coef1) && !is_zero(coef2))
            {
                print_frac(coef2);
                printf("λ");
            }
            else
            {
                printf("");
                print_frac(coef1);
                printf(" - ");
                print_frac(coef1);
                printf("λ");

                if (coef2.num > 0)
                    printf(" + ");
                else
                    printf(" - ");

                Fraction abs_coef2 = coef2;
                if (abs_coef2.num < 0)
                    abs_coef2.num *= -1;

                print_frac(abs_coef2);
                printf("λ");
            }

            if (i < n - 1)
                printf(";  ");
        }
        printf(" }\nгде λ ∈ [0, 1]\n");
        printf("\nZ max = ");
        print_frac(T[m][0]);

        return 0;
    }
}