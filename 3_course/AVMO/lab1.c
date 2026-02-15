#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct
{
    long long num;
    long long den;
} Fraction;

long long gcd(long long a, long long b)
{
    if (b == 0)
        return a < 0 ? -a : a;
    return gcd(b, a % b);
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
    if (g < 0)
        g = -g;
    f.num /= g;
    f.den /= g;

    return f;
}

Fraction make_fraction(long long n, long long d)
{
    Fraction f = {n, d};
    return reduce(f);
}

Fraction double_to_fraction(double val)
{
    if (fabs(val) < 1e-12)
        return make_fraction(0, 1);

    long long sign = (val < 0) ? -1 : 1;
    val = fabs(val);

    long long int_part = (long long)val;
    double frac_part = val - int_part;

    if (frac_part < 1e-12)
    {
        return make_fraction(sign * int_part, 1);
    }

    long long scale = 1000000LL;
    long long approx_numerator = (long long)(frac_part * scale + 0.5);
    long long approx_denominator = scale;

    Fraction f = {sign * (int_part * approx_denominator + approx_numerator), approx_denominator};
    return reduce(f);
}

Fraction add_fraction(Fraction a, Fraction b)
{
    Fraction res;
    res.num = a.num * b.den + b.num * a.den;
    res.den = a.den * b.den;
    return reduce(res);
}

Fraction sub_fraction(Fraction a, Fraction b)
{
    Fraction res;
    res.num = a.num * b.den - b.num * a.den;
    res.den = a.den * b.den;
    return reduce(res);
}

Fraction mul_fraction(Fraction a, Fraction b)
{
    Fraction res;
    res.num = a.num * b.num;
    res.den = a.den * b.den;
    return reduce(res);
}

Fraction div_fraction(Fraction a, Fraction b)
{
    if (b.num == 0)
    {
        fprintf(stderr, "Ошибка: деление на ноль!\n");
        exit(1);
    }
    Fraction res;
    res.num = a.num * b.den;
    res.den = a.den * b.num;
    return reduce(res);
}

double abs_fraction_double(Fraction f)
{
    return (double)abs(f.num) / f.den;
}

int is_zero_fraction(Fraction f)
{
    return f.num == 0;
}

void print_fraction(Fraction f)
{
    f = reduce(f);
    if (f.den == 1)
    {
        printf("%lld", f.num);
    }
    else
    {
        printf("%lld/%lld", f.num, f.den);
    }
}

#define MAX_SIZE 10

Fraction matrix[MAX_SIZE][MAX_SIZE + 1];
int rows, cols;

void print_matrix(const char *step_name)
{
    printf("\n--- %s ---\n", step_name);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            print_fraction(matrix[i][j]);
            printf(" ");
        }
        printf(" | ");
        print_fraction(matrix[i][cols]);
        printf("\n");
    }
}

void swap_rows(int row1, int row2)
{
    for (int j = 0; j <= cols; j++)
    {
        Fraction temp = matrix[row1][j];
        matrix[row1][j] = matrix[row2][j];
        matrix[row2][j] = temp;
    }
}

int main()
{
    FILE *input_file;
    char filename[256];

    printf("Введите имя файла для чтения матрицы: ");
    if (scanf("%255s", filename) != 1)
    {
        fprintf(stderr, "Ошибка: невозможно прочитать имя файла.\n");
        return 1;
    }

    input_file = fopen(filename, "r");
    if (!input_file)
    {
        fprintf(stderr, "Ошибка: невозможно открыть файл '%s'.\n", filename);
        return 1;
    }

    if (fscanf(input_file, "%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0 || rows > MAX_SIZE || cols > MAX_SIZE)
    {
        fprintf(stderr, "Ошибка: некорректные размеры матрицы (1 <= n,m <= %d).\n", MAX_SIZE);
        fclose(input_file);
        return 1;
    }

    printf("Чтение матрицы %d x %d из файла '%s'...\n", rows, cols + 1, filename);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j <= cols; j++)
        {
            double val;
            if (fscanf(input_file, "%lf", &val) != 1)
            {
                fprintf(stderr, "Ошибка: невозможно прочитать элемент [%d][%d] из файла.\n", i, j);
                fclose(input_file);
                return 1;
            }
            matrix[i][j] = double_to_fraction(val);
        }
    }

    fclose(input_file);

    print_matrix("Исходная матрица");

    int current_row = 0;
    int rank = 0;

    for (int col = 0; col < cols && current_row < rows; col++)
    {
        int max_row = current_row;
        double max_val = abs_fraction_double(matrix[current_row][col]);

        for (int i = current_row + 1; i < rows; i++)
        {
            double current_val = abs_fraction_double(matrix[i][col]);
            if (current_val > max_val)
            {
                max_val = current_val;
                max_row = i;
            }
        }

        if (is_zero_fraction(matrix[max_row][col]))
        {
            continue;
        }

        if (max_row != current_row)
        {
            swap_rows(current_row, max_row);
            printf("\nВыбран главный элемент a[%d][%d] = ", current_row + 1, col + 1);
            print_fraction(matrix[current_row][col]);
            printf(". Произведена перестановка строк %d и %d.\n", current_row + 1, max_row + 1);
            print_matrix("Матрица после перестановки");
        }

        Fraction pivot = matrix[current_row][col];
        for (int j = col; j <= cols; j++)
        {
            matrix[current_row][j] = div_fraction(matrix[current_row][j], pivot);
        }

        for (int i = 0; i < rows; i++)
        {
            if (i != current_row && !is_zero_fraction(matrix[i][col]))
            {
                Fraction factor = matrix[i][col];
                for (int j = col; j <= cols; j++)
                {
                    Fraction subtrahend = mul_fraction(factor, matrix[current_row][j]);
                    matrix[i][j] = sub_fraction(matrix[i][j], subtrahend);
                }
            }
        }

        printf("\nОбработка столбца %d завершена. Матрица после исключения:\n", col + 1);
        print_matrix("Матрица после исключения");

        current_row++;
        rank++;
    }

    int inconsistent = 0;
    for (int i = current_row; i < rows; i++)
    {
        int all_zero_coeffs = 1;
        for (int j = 0; j < cols; j++)
        {
            if (!is_zero_fraction(matrix[i][j]))
            {
                all_zero_coeffs = 0;
                break;
            }
        }
        if (all_zero_coeffs && !is_zero_fraction(matrix[i][cols]))
        {
            inconsistent = 1;
            break;
        }
    }

    printf("\n--- Результат анализа ---\n");
    if (inconsistent)
    {
        printf("Система несовместна и не имеет решений.\n");
    }
    else
    {
        int free_vars_count = cols - rank;
        if (free_vars_count > 0)
        {
            printf("Система совместна, но имеет бесконечно много решений.\n");
            printf("Ранг матрицы: %d\n", rank);
            printf("Количество переменных: %d\n", cols);
            printf("Количество свободных переменных: %d\n", free_vars_count);

            printf("\nОбщее решение (базисные переменные выражены через свободные):\n");

            int pivot_cols[MAX_SIZE];
            for (int i = 0; i < cols; i++)
            {
                pivot_cols[i] = -1;
            }

            for (int i = 0; i < rank; i++)
            {
                int first_nonzero = -1;
                for (int j = 0; j < cols; j++)
                {
                    if (!is_zero_fraction(matrix[i][j]))
                    {
                        first_nonzero = j;
                        break;
                    }
                }
                if (first_nonzero != -1)
                {
                    pivot_cols[first_nonzero] = i;
                }
            }

            for (int j = 0; j < cols; j++)
            {
                if (pivot_cols[j] != -1)
                {
                    int row = pivot_cols[j];
                    printf("x_%d = ", j + 1);

                    // Выводим свободный член
                    print_fraction(matrix[row][cols]);

                    for (int k = 0; k < cols; k++)
                    {
                        if (k != j && !is_zero_fraction(matrix[row][k]))
                        {
                            Fraction coeff = matrix[row][k];
                            if (coeff.num > 0)
                            {
                                printf(" - ");
                                print_fraction(coeff);
                            }
                            else if (coeff.num < 0)
                            {
                                printf(" + ");
                                Fraction pos_coeff = make_fraction(-coeff.num, coeff.den);
                                print_fraction(pos_coeff);
                            }
                            printf("*x_%d", k + 1);
                        }
                    }
                    printf("\n");
                }
            }
        }
        else
        {
            printf("Система имеет единственное решение.\n");
            printf("Решение:\n");
            for (int i = 0; i < cols; i++)
            {
                printf("x_%d = ", i + 1);
                print_fraction(matrix[i][cols]);
                printf("\n");
            }
        }
    }

    return 0;
}