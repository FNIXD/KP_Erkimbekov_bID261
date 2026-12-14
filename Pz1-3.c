/*
 * Курсовой проект по дисциплине «Основы программирования и алгоритмизации».
 * Подзадачи 1-3. Вариант 8.
 *
 * Y(x) = e^x + 5 + cos(0.001x)
 * V(x) = 2cos^3(x^2) + sin^2(x^3) - 0.08*phi(x),
 * phi(x) = x^3 + 0.2 при x < 1, иначе 2x.
 *
 * ПЗ3: перестановка массива по возрастанию близости к целым.
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <float.h>
#include <windows.h>

#define MAX_X_Y     700.0    /* при x > 709 e^x не помещается в double */
#define GRAPH_WIDTH 60       /* ширина графика в символах */
#define STEP_EPS    1e-9     /* поправка при подсчёте числа шагов */

typedef double (*TFun)(double); /* указатель на функцию double f(double) */
typedef struct { double value; int ok; const char *reason; } TResult;

/* прототипы */
double phi(double x);
double func_y(double x);
double func_v(double x);
const char *check_x(TFun f, double x);
TResult calc(TFun f, double x);
int in_interval(double x, double a, double b, int type);
double *form_x(double a, double b, double dx, int type, int *n);
void sort_by_int(double *a, int n);

int main(void)
{
    int choice, type, fn, i, n, rc, found, col, point_col, axis_col;
    double a = 0, b = 0, dx = 0, x, y, ymin, ymax;
    double *xs = NULL, *ys;
    int *good;
    const char *fname;
    TFun f;
    TResult res;

    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_CTYPE, ".UTF8");
    srand((unsigned)time(NULL));

    printf("************************************************************\n");
    printf("*                                                          *\n");
    printf("*                     КУРСОВОЙ ПРОЕКТ                      *\n");
    printf("*                                                          *\n");
    printf("*   тема: Основы программирования и алгоритмизации         *\n");
    printf("*   Y(x) = e^x + 5 + cos(0.001x)                           *\n");
    printf("*   V(x) = 2cos^3(x^2) + sin^2(x^3) - 0.08*phi(x)          *\n");
    printf("*   phi(x) = x^3 + 0.2 при x < 1, иначе 2x                 *\n");
    printf("*                                                          *\n");
    printf("*   Вариант 8                                              *\n");
    printf("*   Выполнил: Еркимбеков Д.А., группа бИД-261              *\n");
    printf("*                                                          *\n");
    printf("************************************************************\n");

    do
    {
        printf("\n=== Курсовой проект. Вариант 8 ===\n");
        printf("Y(x) = e^x + 5 + cos(0.001x)\n");
        printf("V(x) = 2cos^3(x^2) + sin^2(x^3) - 0.08*phi(x)\n");
        printf("phi(x) = x^3 + 0.2 при x < 1, иначе 2x\n");
        printf("1 - Y(x) в точке      2 - V(x) в точке\n");
        printf("3 - таблица Y(x)      4 - таблица V(x)\n");
        printf("5 - график Y(x)       6 - график V(x)\n");
        printf("7 - набор значений x\n");
        printf("8 - 10 точек от xmin с шагом dx\n");
        printf("9 - N случайных значений\n");
        printf("10 - массив по близости к целым\n");
        printf("0 - выход\n");
        printf("Ваш выбор: ");

        rc = scanf("%d", &choice);
        if (rc != 1)
            return 1;

        switch (choice)
        {
        case 1:
        case 2:
            f = (choice == 1) ? func_y : func_v;
            fname = (choice == 1) ? "Y(x)" : "V(x)";
            printf("x = ");
            rc = scanf("%lf", &x);
            if (rc != 1)
                return 1;
            res = calc(f, x);
            if (!res.ok)
                printf("%s: нет значения (%s)\n", fname, res.reason);
            else
                printf("%s = %.6g\n", fname, res.value);
            break;

        case 3:
        case 4:
        case 5:
        case 6:
            f = (choice == 3 || choice == 5) ? func_y : func_v;
            fname = (choice == 3 || choice == 5) ? "Y(x)" : "V(x)";

            printf("Тип промежутка: 1 - [a;b], 2 - (a;b), 3 - (a;b], 4 - [a;b)\n");
            printf("Ваш выбор: ");
            rc = scanf("%d", &type);
            if (rc != 1 || type < 1 || type > 4)
            {
                printf("Ошибка: тип промежутка от 1 до 4\n");
                break;
            }

            printf("a, b, dx: ");
            rc = scanf("%lf %lf %lf", &a, &b, &dx);
            if (rc != 3)
                return 1;

            if (!isfinite(a) || !isfinite(b) || !isfinite(dx) ||
                a > b || dx <= 0)
            {
                printf("Ошибка: a > b, dx <= 0 или не число\n");
                break;
            }
            if ((b - a) / dx > INT_MAX - 1)
            {
                printf("Ошибка: слишком много точек\n");
                break;
            }

            n = 0;
            xs = form_x(a, b, dx, type, &n);
            if (xs == NULL)
            {
                printf("Недостаточно памяти\n");
                break;
            }
            if (n == 0)
            {
                printf("Промежуток пуст\n");
                free(xs);
                break;
            }

            if (choice == 3 || choice == 4)
            {
                printf("\nТаблица %s\n", fname);
                printf("%15s %15s\n", "x", fname);
                for (i = 0; i < n; i++)
                {
                    res = calc(f, xs[i]);
                    if (!res.ok)
                        printf("%15.12g %15s  %s\n", xs[i], "---", res.reason);
                    else
                        printf("%15.12g %15.6g\n", xs[i], res.value);
                }
            }
            else
            {
                ys = (double *)malloc((size_t)n * sizeof(double));
                good = (int *)malloc((size_t)n * sizeof(int));
                if (ys == NULL || good == NULL)
                {
                    free(ys);
                    free(good);
                    free(xs);
                    printf("Недостаточно памяти\n");
                    break;
                }

                ymin = 0;
                ymax = 0;
                found = 0;
                for (i = 0; i < n; i++)
                {
                    res = calc(f, xs[i]);
                    ys[i] = res.value;
                    good[i] = res.ok;
                    if (!res.ok) continue;
                    if (!found || ys[i] < ymin) ymin = ys[i];
                    if (!found || ys[i] > ymax) ymax = ys[i];
                    found = 1;
                }

                if (!found)
                {
                    printf("Нет значений на промежутке\n");
                    free(ys);
                    free(good);
                    free(xs);
                    break;
                }
                if (ymin > 0) ymin = 0;
                if (ymax < 0) ymax = 0;

                axis_col = (ymin <= 0 && ymax >= 0 && ymax > ymin)
                    ? (int)((0 - ymin) / (ymax - ymin) * (GRAPH_WIDTH - 1) + 0.5)
                    : -1;

                printf("\nГрафик %s: y от %g до %g, '|' - y = 0\n\n", fname, ymin, ymax);

                for (i = 0; i < n; i++)
                {
                    y = ys[i];
                    point_col = -1;
                    if (good[i])
                    {
                        if (ymax > ymin)
                            point_col = (int)((y - ymin) / (ymax - ymin) * (GRAPH_WIDTH - 1) + 0.5);
                        else
                            point_col = GRAPH_WIDTH / 2;
                    }

                    printf("%15.12g :", xs[i]);
                    for (col = 0; col < GRAPH_WIDTH; col++)
                    {
                        if (col == point_col)
                            putchar('*');
                        else
                            putchar(col == axis_col ? '|' : ' ');
                    }
                    printf("\n");
                }
                free(ys);
                free(good);
            }
            free(xs);
            break;

        case 7:
        case 8:
        case 9:
            xs = NULL;
            printf("Функция: 1 - Y(x), 2 - V(x): ");
            rc = scanf("%d", &fn);
            if (rc != 1 || fn < 1 || fn > 2)
            {
                printf("Ошибка: функция 1 или 2\n");
                break;
            }
            f = (fn == 1) ? func_y : func_v;
            fname = (fn == 1) ? "Y(x)" : "V(x)";

            if (choice == 7)
            {
                printf("Сколько значений x? ");
                rc = scanf("%d", &n);
                if (rc != 1 || n < 1)
                {
                    printf("Ошибка: n должно быть больше 0\n");
                    break;
                }
            }
            else if (choice == 8)
            {
                printf("xmin, dx: ");
                rc = scanf("%lf %lf", &a, &dx);
                if (rc != 2)
                    return 1;
                if (dx <= 0)
                {
                    printf("Ошибка: dx должен быть больше нуля\n");
                    break;
                }
                n = 10;
            }
            else
            {
                printf("N, xmin, xmax: ");
                rc = scanf("%d %lf %lf", &n, &a, &b);
                if (rc != 3)
                    return 1;
                if (n < 1 || a > b)
                {
                    printf("Ошибка: N > 0, xmin <= xmax\n");
                    break;
                }
            }

            xs = (double *)malloc((size_t)n * sizeof(double));
            if (xs == NULL)
            {
                printf("Недостаточно памяти\n");
                break;
            }

            if (choice == 7)
            {
                printf("Введите значения x: ");
                for (i = 0; i < n; i++)
                {
                    rc = scanf("%lf", &xs[i]);
                    if (rc != 1)
                    {
                        free(xs);
                        return 1;
                    }
                }
            }
            else
            {
                for (i = 0; i < n; i++)
                    xs[i] = (choice == 8) ? a + i * dx
                        : a + (b - a) * rand() / (RAND_MAX + 1.0);
            }

            printf("\nТаблица %s\n", fname);
            printf("%15s %15s\n", "x", fname);
            for (i = 0; i < n; i++)
            {
                res = calc(f, xs[i]);
                if (!res.ok)
                    printf("%15.12g %15s  %s\n", xs[i], "---", res.reason);
                else
                    printf("%15.12g %15.6g\n", xs[i], res.value);
            }
            free(xs);
            break;

        case 10:
            printf("Сколько чисел? ");
            rc = scanf("%d", &n);
            if (rc != 1 || n < 1)
            {
                printf("Ошибка: n должно быть больше 0\n");
                break;
            }
            xs = (double *)malloc((size_t)n * sizeof(double));
            if (xs == NULL)
            {
                printf("Недостаточно памяти\n");
                break;
            }
            printf("Введите числа: ");
            for (i = 0; i < n; i++)
            {
                rc = scanf("%lf", &xs[i]);
                if (rc != 1)
                {
                    free(xs);
                    return 1;
                }
            }

            printf("\nДо сортировки:\n");
            for (i = 0; i < n; i++)
                printf("%15.12g", xs[i]);
            printf("\n");

            sort_by_int(xs, n);

            printf("\nПосле сортировки:\n");
            for (i = 0; i < n; i++)
                printf("%15.12g", xs[i]);
            printf("\n");
            free(xs);
            break;

        case 0:
            break;

        default:
            printf("Нет такого пункта меню\n");
            break;
        }
    } while (choice != 0);

    printf("Работа программы завершена.\n");
    return 0;
}

/* phi(x): x^3 + 0.2 при x < 1, иначе 2x */
double phi(double x)
{
    if (x < 1)
        return x * x * x + 0.2;
    return x + x;
}

/* Y(x) = e^x + 5 + cos(0.001x) */
double func_y(double x)
{
    return exp(x) + 5 + cos(0.001 * x);
}

/* V(x) = 2cos^3(x^2) + sin^2(x^3) - 0.08*phi(x) */
double func_v(double x)
{
    double c = cos(x * x);
    double s = sin(x * x * x);

    return 2 * c * c * c + s * s - 0.08 * phi(x);
}

/* проверяю f(x), возвращаю причину отказа или NULL */
const char *check_x(TFun f, double x)
{
    if (!isfinite(x))
        return "x не является числом";
    if (f == func_y && x > MAX_X_Y)
        return "x > 700: e^x не помещается в double";
    return NULL;
}

/* считаю f(x) через указатель; при отказе ok = 0 */
TResult calc(TFun f, double x)
{
    TResult r = {0, 0, NULL};

    r.reason = check_x(f, x);
    if (r.reason != NULL)
        return r;
    r.value = f(x);
    if (!isfinite(r.value))
    {
        r.reason = "результат не помещается в double";
        return r;
    }
    r.ok = 1;
    return r;
}

/* проверяю, входит ли x в промежуток типа type */
int in_interval(double x, double a, double b, int type)
{
    double scale = fmax(1.0, fmax(fabs(x), fmax(fabs(a), fabs(b))));
    double eps = 64.0 * DBL_EPSILON * scale;
    int left = (type == 1 || type == 4) ? (x >= a - eps) : (x > a + eps);
    int right = (type == 1 || type == 3) ? (x <= b + eps) : (x < b - eps);

    return left && right;
}

/* заполняю динамический массив xs точками промежутка */
double *form_x(double a, double b, double dx, int type, int *n)
{
    int i, count = 0, steps = (int)((b - a) / dx + STEP_EPS) + 1;
    double *xs;

    xs = (double *)malloc((size_t)steps * sizeof(double));
    if (xs == NULL)
        return NULL;
    for (i = 0; i < steps; i++)
    {
        double x = a + i * dx;
        if (in_interval(x, a, b, type))
            xs[count++] = x;
    }
    *n = count;
    return xs;
}

/* sort_by_int: сортирую массив по возрастанию близости к целым */
void sort_by_int(double *a, int n)
{
    int i, j;
    double t;

    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (fabs(a[j] - round(a[j])) > fabs(a[j + 1] - round(a[j + 1])))
            {
                t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}
