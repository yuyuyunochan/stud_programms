#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#ifdef _WIN32
#include <windows.h>
#endif
#define MAX 50
#define MAX_LINE 512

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
    long long g = gcd(f.num, f.den);
    f.num /= g;
    f.den /= g;
    return f;
}

Fraction make_frac(long long n, long long d)
{
    Fraction f = {n, d};
    return reduce(f);
}

Fraction add(Fraction a, Fraction b)
{
    return reduce((Fraction){a.num * b.den + b.num * a.den,
                             a.den * b.den});
}

Fraction sub(Fraction a, Fraction b)
{
    return reduce((Fraction){a.num * b.den - b.num * a.den,
                             a.den * b.den});
}

Fraction mul(Fraction a, Fraction b)
{
    return reduce((Fraction){a.num * b.num,
                             a.den * b.den});
}

Fraction divf(Fraction a, Fraction b)
{
    return reduce((Fraction){a.num * b.den,
                             a.den * b.num});
}

int is_negative(Fraction f) { return f.num < 0; }
int is_zero(Fraction f) { return f.num == 0; }

void print_frac(Fraction f)
{
    f = reduce(f);
    if (f.den == 1)
        printf("%lld", f.num);
    else
        printf("%lld/%lld", f.num, f.den);
}

Fraction table[MAX][MAX];
int basis[MAX];
int m = 0, n = 0, total_vars;

int z_vars[MAX];
int z_vars_count = 0;

void remove_spaces(char *s)
{
    int i, j = 0;
    for (i = 0; s[i]; i++)
        if (!isspace(s[i]))
            s[j++] = s[i];
    s[j] = 0;
}

void detect_n(char *line)
{
    for (int i = 0; line[i]; i++)
    {
        if (line[i] == 'x')
        {
            int var = atoi(&line[i + 1]);
            if (var > n)
                n = var;
        }
    }
}

long long get_coef(char *expr, int var)
{
    char pattern[10];
    sprintf(pattern, "x%d", var);

    char *pos = strstr(expr, pattern);
    if (!pos)
        return 0;

    int start = pos - expr;

    while (start > 0 &&
           expr[start - 1] != '+' &&
           expr[start - 1] != '-' &&
           expr[start - 1] != '=')
    {
        start--;
    }

    if (start > 0 &&
        (expr[start - 1] == '+' || expr[start - 1] == '-'))
    {
        start--;
    }

    int len = (pos - expr) - start;

    if (len == 0)
        return 1;

    char coef_str[32];
    strncpy(coef_str, &expr[start], len);
    coef_str[len] = '\0';

    if (strcmp(coef_str, "+") == 0)
        return 1;

    if (strcmp(coef_str, "-") == 0)
        return -1;

    return atoll(coef_str);
}

long long get_free_term(char *expr)
{
    char *eq = strstr(expr, "=");
    if (!eq)
        return 0;

    eq++;

    char buffer[MAX_LINE];
    strcpy(buffer, eq);

    char *arrow = strstr(buffer, "->");
    if (arrow)
        *arrow = '\0';

    long long value = 0;
    int i = 0;

    while (buffer[i])
    {
        if (buffer[i] == 'x')
        {
            i++;
            while (isdigit(buffer[i]))
                i++;
            continue;
        }

        if (buffer[i] == '+' || buffer[i] == '-' || isdigit(buffer[i]))
        {
            int start = i;

            if (buffer[i] == '+' || buffer[i] == '-')
                i++;

            while (isdigit(buffer[i]))
                i++;

            if (buffer[i] != 'x')
            {
                char temp[32];
                int len = i - start;
                strncpy(temp, &buffer[start], len);
                temp[len] = '\0';
                if (len > 0)
                    value += atoll(temp);
            }
        }
        else
        {
            i++;
        }
    }

    return value;
}

void print_simplex_ratios(int pivot_row)
{
    int width = 8;

    printf("%-6s|", "CO");
    printf("%*s", width, "-");

    for (int j = 1; j <= total_vars; j++)
    {
        if (is_negative(table[pivot_row][j]))
        {
            Fraction r = divf(table[m][j], table[pivot_row][j]);
            if (r.num < 0)
                r.num = -r.num;

            if (r.den == 1)
                printf("%*lld", width, r.num);
            else
            {
                char frac[20];
                sprintf(frac, "%lld/%lld", r.num, r.den);
                printf("%*s", width, frac);
            }
        }
        else
        {
            printf("%*s", width, "-");
        }
    }

    printf("\n");
}

void print_table()
{
    int width = 8;

    printf("\n");

    printf("%-6s|", "б.п");
    printf("%*s", width, "1");

    for (int j = 1; j <= total_vars; j++)
    {
        char name[10];
        sprintf(name, "x%d", j);
        printf("%*s", width, name);
    }
    printf("\n");

    printf("------------------------------------------------------------\n");

    for (int i = 0; i < m; i++)
    {
        char name[10];
        sprintf(name, "x%d", basis[i] + 1);

        printf("%-6s|", name);

        if (table[i][0].den == 1)
            printf("%*lld", width, table[i][0].num);
        else
        {
            char frac[20];
            sprintf(frac, "%lld/%lld",
                    table[i][0].num,
                    table[i][0].den);
            printf("%*s", width, frac);
        }
        for (int j = 1; j <= total_vars; j++)
        {
            if (table[i][j].den == 1)
                printf("%*lld", width, table[i][j].num);
            else
            {
                char frac[20];
                sprintf(frac, "%lld/%lld",
                        table[i][j].num,
                        table[i][j].den);
                printf("%*s", width, frac);
            }
        }
        printf("\n");
    }

    printf("------------------------------------------------------------\n");

    printf("%-6s|", "Z");

    if (table[m][0].den == 1)
        printf("%*lld", width, table[m][0].num);
    else
    {
        char frac[20];
        sprintf(frac, "%lld/%lld",
                table[m][0].num,
                table[m][0].den);
        printf("%*s", width, frac);
    }

    for (int j = 1; j <= total_vars; j++)
    {
        if (table[m][j].den == 1)
            printf("%*lld", width, table[m][j].num);
        else
        {
            char frac[20];
            sprintf(frac, "%lld/%lld",
                    table[m][j].num,
                    table[m][j].den);
            printf("%*s", width, frac);
        }
    }

    printf("\n");
}

int is_dual_feasible()
{
    int has_negative_b = 0;
    for (int i = 0; i < m; i++)
        if (is_negative(table[i][0]))
            has_negative_b = 1;

    int z_non_negative = 1;
    for (int j = 1; j <= total_vars; j++)
        if (is_negative(table[m][j]))
            z_non_negative = 0;

    return has_negative_b && z_non_negative;
}

void pivot(int row, int col)
{
    printf("Разрешающий элемент a[%d][%d] = ", row + 1, col);
    print_frac(table[row][col]);
    printf("\n");

    Fraction p = table[row][col];

    printf("Деление строки %d:\n", row + 1);

    for (int j = 0; j <= total_vars; j++)
    {
        printf("  ");
        print_frac(table[row][j]);
        printf(" / ");
        print_frac(p);
        printf(" = ");

        table[row][j] = divf(table[row][j], p);

        print_frac(table[row][j]);
        printf("\n");
    }

    printf("\nОбнуление столбца x%d\n", col);

    for (int i = 0; i <= m; i++)
    {
        if (i != row)
        {
            Fraction factor = table[i][col];

            if (!is_zero(factor))
            {
                printf("\nСтрока %d: вычитаем ", i + 1);
                print_frac(factor);
                printf(" * (разрешающая строка)\n");

                for (int j = 0; j <= total_vars; j++)
                {
                    printf("  ");
                    print_frac(table[i][j]);
                    printf(" - ");
                    print_frac(factor);
                    printf("*");
                    print_frac(table[row][j]);
                    printf(" = ");

                    table[i][j] =
                        sub(table[i][j],
                            mul(factor, table[row][j]));

                    print_frac(table[i][j]);
                    printf("\n");
                }
            }
        }
    }

    basis[row] = col - 1;
}

void dual_simplex()
{
    while (1)
    {
        int pivot_row = -1;
        Fraction min_b;
        int first = 1;

        for (int i = 0; i < m; i++)
        {
            if (is_negative(table[i][0]))
            {
                if (first ||
                    table[i][0].num * min_b.den <
                        min_b.num * table[i][0].den)
                {
                    min_b = table[i][0];
                    pivot_row = i;
                    first = 0;
                }
            }
        }

        if (pivot_row == -1)
        {
            printf("\nВсе свободные члены неотрицательны.\n");
            printf("Решение оптимально.\n");
            break;
        }

        printf("\nРазрешающая строка: %d (x%d)\n",
               pivot_row + 1,
               basis[pivot_row] + 1);
        printf("Минимальный отрицательный свободный член b = ");
        print_frac(min_b);
        printf("\n");
        print_table();
        print_simplex_ratios(pivot_row);

        int has_negative_element = 0;
        for (int j = 1; j <= total_vars; j++)
        {
            if (is_negative(table[pivot_row][j]))
            {
                has_negative_element = 1;
                break;
            }
        }

        if (!has_negative_element)
        {
            printf("\nВ разрешающей строке отсутствуют отрицательные элементы.\n");
            printf("Система ограничений несовместна.\n");
            return;
        }

        int pivot_col = -1;
        Fraction min_ratio;
        first = 1;

        for (int j = 1; j <= total_vars; j++)
        {
            if (is_negative(table[pivot_row][j]))
            {
                Fraction ratio =
                    divf(table[m][j],
                         table[pivot_row][j]);

                if (ratio.num < 0)
                    ratio.num = -ratio.num;

                if (first ||
                    ratio.num * min_ratio.den <
                        min_ratio.num * ratio.den)
                {
                    min_ratio = ratio;
                    pivot_col = j;
                    first = 0;
                }
            }
        }

        if (pivot_col == -1)
        {
            printf("\nНе удалось определить разрешающий столбец.\n");
            printf("Система ограничений несовместна.\n");
            return;
        }

        printf("\nРазрешающий столбец: x%d\n", pivot_col);

        pivot(pivot_row, pivot_col);

        print_table();
    }

    printf("\nОптимальное решение:\n");

    for (int j = 0; j < total_vars; j++)
    {
        int found = 0;
        for (int i = 0; i < m; i++)
        {
            if (basis[i] == j)
            {
                printf("x%d = ", j + 1);
                print_frac(table[i][0]);
                printf("\n");
                found = 1;
                break;
            }
        }
        if (!found)
            printf("x%d = 0\n", j + 1);
    }

    Fraction optimal_Z = table[m][0];

    printf("Z = ");
    print_frac(optimal_Z);
    printf("\n");

    printf("\nZ max = Z(");

    int first_var = 1;
    for (int j = 0; j < z_vars_count; j++)
    {
        if (!first_var)
            printf(", ");
        first_var = 0;

        int var_idx = z_vars[j] - 1;
        int found = 0;

        for (int i = 0; i < m; i++)
        {
            if (basis[i] == var_idx)
            {
                print_frac(table[i][0]);
                found = 1;
                break;
            }
        }
        if (!found)
            printf("0");
    }

    printf(") = ");
    print_frac(optimal_Z);
    printf("\n");

    int alt_col = -1;

    for (int j = 0; j < total_vars; j++)
    {
        int is_basic = 0;
        for (int i = 0; i < m; i++)
            if (basis[i] == j)
                is_basic = 1;

        if (!is_basic && is_zero(table[m][j + 1]))
        {
            alt_col = j + 1;
            break;
        }
    }

    if (alt_col == -1)
        return;

    printf("\nОбнаружено альтернативное оптимальное решение,\n так как в небазисном столбце x%d нулевой коэффициент Z.\n Задача имеет бесконечное множество решений\n", alt_col);

    Fraction X1[MAX];
    for (int j = 0; j < n; j++)
    {
        int found = 0;
        for (int i = 0; i < m; i++)
            if (basis[i] == j)
            {
                X1[j] = table[i][0];
                found = 1;
                break;
            }
        if (!found)
            X1[j] = make_frac(0, 1);
    }

    int alt_pivot_row = -1;
    Fraction min_ratio;
    int first = 1;

    for (int i = 0; i < m; i++)
    {
        if (!is_zero(table[i][alt_col]) && !is_negative(table[i][alt_col]))
        {
            Fraction ratio = divf(table[i][0], table[i][alt_col]);

            if (first ||
                ratio.num * min_ratio.den < min_ratio.num * ratio.den)
            {
                min_ratio = ratio;
                alt_pivot_row = i;
                first = 0;
            }
        }
    }

    if (alt_pivot_row == -1)
    {
        printf("Альтернативное направление приводит к недопустимому решению. Область допустимых решений не ограничена\n");
        return;
    }

    pivot(alt_pivot_row, alt_col);

    printf("\nТаблица альтернативного оптимального решения:\n");
    print_table();

    Fraction X2[MAX];
    for (int j = 0; j < n; j++)
    {
        int found = 0;
        for (int i = 0; i < m; i++)
            if (basis[i] == j)
            {
                X2[j] = table[i][0];
                found = 1;
                break;
            }
        if (!found)
            X2[j] = make_frac(0, 1);
    }

    printf("\nОбщее решение:\nX* = (");

    first_var = 1;
    for (int idx = 0; idx < z_vars_count; idx++)
    {
        if (!first_var)
            printf("; ");
        first_var = 0;

        int j = z_vars[idx] - 1;

        Fraction delta = sub(X2[j], X1[j]);

        print_frac(X1[j]);

        if (!is_zero(delta))
        {
            if (delta.num > 0)
                printf(" + ");
            else
                printf(" - ");

            if (delta.num < 0)
                delta.num = -delta.num;

            print_frac(delta);
            printf("λ");
        }
    }

    printf("),  λ ∈ [0,1]\n");
    printf("Z(X*) = ");
    print_frac(optimal_Z);
}

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    FILE *f = fopen("input1.txt", "r");
    if (!f)
    {
        printf("Ошибка файла\n");
        return 1;
    }

    char line[MAX_LINE];
    char constraints[MAX][MAX_LINE];

    m = 0;
    n = 0;
    z_vars_count = 0;

    for (int i = 0; i < MAX; i++)
        z_vars[i] = 0;

    while (fgets(line, sizeof(line), f))
    {
        if (strstr(line, "Z"))
            break;

        strcpy(constraints[m], line);
        detect_n(line);
        m++;
    }

    detect_n(line);

    remove_spaces(line);

    for (int j = 1; j <= n; j++)
    {
        long long coef = get_coef(line, j);
        if (coef != 0)
        {
            z_vars[z_vars_count++] = j;
        }
    }

    total_vars = n;

    for (int i = 0; i < m; i++)
    {
        remove_spaces(constraints[i]);

        for (int j = 0; j <= total_vars; j++)
            table[i][j] = make_frac(0, 1);

        char *eq = strstr(constraints[i], "=");

        if (!eq)
        {
            printf("Ошибка: отсутствует знак '=' в строке %d\n", i + 1);
            return 1;
        }

        long long b = atoll(eq + 1);
        table[i][0] = make_frac(b, 1);

        for (int j = 1; j <= n; j++)
        {
            long long coef = get_coef(constraints[i], j);
            table[i][j] = make_frac(coef, 1);
        }
    }

    for (int j = 0; j <= total_vars; j++)
        table[m][j] = make_frac(0, 1);

    for (int j = 1; j <= n; j++)
    {
        long long coef = get_coef(line, j);
        table[m][j] = make_frac(-coef, 1);
    }

    long long free_term = get_free_term(line);
    table[m][0] = make_frac(free_term, 1);

    fclose(f);

    for (int i = 0; i < m; i++)
        basis[i] = -1;

    for (int j = 1; j <= n; j++)
    {
        int one_row = -1;
        int ok = 1;

        for (int i = 0; i < m; i++)
        {
            if (table[i][j].num == 1 && table[i][j].den == 1)
            {
                if (one_row == -1)
                    one_row = i;
                else
                    ok = 0;
            }
            else if (!is_zero(table[i][j]))
            {
                ok = 0;
            }
        }

        if (ok && one_row != -1)
            basis[one_row] = j - 1;
    }

    for (int i = 0; i < m; i++)
    {
        if (basis[i] == -1)
        {
            printf("\nОшибка: отсутствует базисная переменная в строке %d\n", i + 1);
            printf("Двойственный симплекс-метод требует начального базиса\n");
            return 1;
        }
    }

    print_table();

    if (is_dual_feasible())
    {
        printf("\nТаблица двойственно допустима.\n");
        dual_simplex();
    }
    else
    {
        printf("\nТаблица не двойственно допустима.\n");
    }

    return 0;
}