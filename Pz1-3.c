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
#include <windows.h>

#define MAX_X_Y     700.0    /* при x > 709 e^x не помещается в double */
#define MAX_X_V     1000.0   /* при больших |x| sin и cos теряют точность */
#define MAX_POINTS  200      /* максимум точек таблицы и графика */
#define GRAPH_WIDTH 60       /* ширина графика в символах */
#define EPS         1e-9     /* допуск при сравнении границ */

typedef double (*TFun)(double); /* указатель на функцию double f(double) */

/* прототипы */
void name(void);
double phi(double x);
double func_y(double x);
double func_v(double x);
const char *check_x(TFun f, double x);
double calc(TFun f, double x, const char **reason);
int in_interval(double x, double a, double b, int type);
int form_x(double a, double b, double dx, int type, double *xs);
void sort_by_int(double *a, int n);

int main(void)
{
    int choice, type, fn, i, n, found, col, point_col, axis_col;
    double a, b, dx, x, y, ymin, ymax;
    double xs[MAX_POINTS], ys[MAX_POINTS];
    const char *reason, *fname;
    TFun f;

    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_CTYPE, ".UTF8");
    srand((unsigned)time(NULL));

    /* приветствие в рамке */
    name();

    /* переделал меню: теперь отдельно точка, таблица и график для Y и V */
    do
    {
        printf("\n=== Курсовой проект. Вариант 8 ===\n");
        printf("1 - Y(x) в точке      2 - V(x) в точке\n");
        printf("3 - таблица Y(x)      4 - таблица V(x)\n");
        printf("5 - график Y(x)       6 - график V(x)\n");
        printf("7 - набор значений x\n");
        printf("8 - 10 точек от xmin с шагом dx\n");
        printf("9 - N случайных значений\n");
        printf("10 - массив по близости к целым\n");
        printf("0 - выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1)
            return 1;

        switch (choice)
        {
        case 1:
        case 2:
            f = (choice == 1) ? func_y : func_v;
            fname = (choice == 1) ? "Y(x)" : "V(x)";
            printf("x = ");
            if (scanf("%lf", &x) != 1)
                return 1;
            y = calc(f, x, &reason);
            if (isnan(y))
                printf("%s: нет значения (%s)\n", fname, reason);
            else
                printf("%s = %.6g\n", fname, y);
            break;

        case 3:
        case 4:
        case 5:
        case 6:
            f = (choice == 3 || choice == 5) ? func_y : func_v;
            fname = (choice == 3 || choice == 5) ? "Y(x)" : "V(x)";

            /* добавил типы промежутков: отрезок, интервал и оба полуинтервала */
            printf("Тип промежутка: 1 - [a;b], 2 - (a;b), 3 - (a;b], 4 - [a;b)\n");
            printf("Ваш выбор: ");
            if (scanf("%d", &type) != 1 || type < 1 || type > 4)
            {
                printf("Ошибка: тип промежутка от 1 до 4\n");
                break;
            }

            printf("a, b, dx: ");
            if (scanf("%lf %lf %lf", &a, &b, &dx) != 3)
                return 1;

            if (!isfinite(a) || !isfinite(b) || !isfinite(dx) ||
                a > b || dx <= 0 || (b - a) / dx >= MAX_POINTS)
            {
                printf("Ошибка: a > b, dx <= 0, не число или больше %d точек\n", MAX_POINTS);
                break;
            }

            n = form_x(a, b, dx, type, xs);
            if (n == 0)
            {
                printf("Промежуток пуст\n");
                break;
            }

            /* переделал вывод: таблица и график теперь в main, без print_table и print_graph */
            if (choice == 3 || choice == 4)
            {
                printf("\nТаблица %s\n", fname);
                printf("%10s %15s\n", "x", fname);
                for (i = 0; i < n; i++)
                {
                    y = calc(f, xs[i], &reason);
                    if (isnan(y))
                        printf("%10.4f %15s  %s\n", xs[i], "---", reason);
                    else
                        printf("%10.4f %15.6g\n", xs[i], y);
                }
            }
            else
            {
                /* для графика сначала ищу границы значений */
                ymin = 0;
                ymax = 0;
                found = 0;
                for (i = 0; i < n; i++)
                {
                    ys[i] = calc(f, xs[i], &reason);
                    if (isnan(ys[i]))
                        continue;
                    if (!found || ys[i] < ymin) ymin = ys[i];
                    if (!found || ys[i] > ymax) ymax = ys[i];
                    found = 1;
                }

                if (!found)
                {
                    printf("Нет значений на промежутке\n");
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
                    if (!isnan(y))
                    {
                        if (ymax > ymin)
                            point_col = (int)((y - ymin) / (ymax - ymin) * (GRAPH_WIDTH - 1) + 0.5);
                        else
                            point_col = GRAPH_WIDTH / 2;
                    }

                    printf("%10.4f :", xs[i]);
                    for (col = 0; col < GRAPH_WIDTH; col++)
                    {
                        if (col == point_col)
                            putchar('*');
                        else
                            putchar(col == axis_col ? '|' : ' ');
                    }
                    printf("\n");
                }
            }
            break;

        case 7:
        case 8:
        case 9:
            /* добавил ПЗ2: набор x, 10 точек и случайные значения */
            printf("Функция: 1 - Y(x), 2 - V(x): ");
            if (scanf("%d", &fn) != 1 || fn < 1 || fn > 2)
            {
                printf("Ошибка: функция 1 или 2\n");
                break;
            }
            f = (fn == 1) ? func_y : func_v;
            fname = (fn == 1) ? "Y(x)" : "V(x)";

            if (choice == 7)
            {
                printf("Сколько значений x? ");
                if (scanf("%d", &n) != 1 || n < 1 || n > MAX_POINTS)
                {
                    printf("Ошибка: от 1 до %d значений\n", MAX_POINTS);
                    break;
                }
                printf("Введите значения x: ");
                for (i = 0; i < n; i++)
                    if (scanf("%lf", &xs[i]) != 1)
                        return 1;
            }
            else if (choice == 8)
            {
                printf("xmin, dx: ");
                if (scanf("%lf %lf", &a, &dx) != 2)
                    return 1;
                if (dx <= 0)
                {
                    printf("Ошибка: dx должен быть больше нуля\n");
                    break;
                }
                n = 10;
                for (i = 0; i < n; i++)
                    xs[i] = a + i * dx;
            }
            else
            {
                printf("N, xmin, xmax: ");
                if (scanf("%d %lf %lf", &n, &a, &b) != 3)
                    return 1;
                if (n < 1 || n > MAX_POINTS || a > b)
                {
                    printf("Ошибка: N от 1 до %d, xmin <= xmax\n", MAX_POINTS);
                    break;
                }
                for (i = 0; i < n; i++)
                    xs[i] = a + (b - a) * rand() / (RAND_MAX + 1.0);
            }

            printf("\n%s\n", fname);
            printf("%10s %15s\n", "x", fname);
            for (i = 0; i < n; i++)
            {
                y = calc(f, xs[i], &reason);
                if (isnan(y))
                    printf("%10.4f %15s  %s\n", xs[i], "---", reason);
                else
                    printf("%10.4f %15.6g\n", xs[i], y);
            }
            break;

        case 10:
            /* добавил ПЗ3: сортирую массив по близости к целым */
            printf("Сколько чисел? ");
            if (scanf("%d", &n) != 1 || n < 1 || n > MAX_POINTS)
            {
                printf("Ошибка: от 1 до %d чисел\n", MAX_POINTS);
                break;
            }
            printf("Введите числа: ");
            for (i = 0; i < n; i++)
                if (scanf("%lf", &xs[i]) != 1)
                    return 1;

            printf("\nДо сортировки:\n");
            for (i = 0; i < n; i++)
                printf("%10.4f", xs[i]);
            printf("\n");

            sort_by_int(xs, n);

            printf("\nПосле сортировки:\n");
            for (i = 0; i < n; i++)
                printf("%10.4f", xs[i]);
            printf("\n");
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

/* вывожу приветствие в рамке */
void name(void)
{
    puts("************************************************************");
    puts("*                                                          *");
    puts("*                     КУРСОВОЙ ПРОЕКТ                      *");
    puts("*                                                          *");
    puts("*   тема: Основы программирования и алгоритмизации         *");
    puts("*   Y(x) = e^x + 5 + cos(0.001x)                           *");
    puts("*   V(x) = 2cos^3(x^2) + sin^2(x^3) - 0.08*phi(x)          *");
    puts("*   phi(x) = x^3 + 0.2 при x < 1, иначе 2x                 *");
    puts("*                                                          *");
    puts("*   Вариант 8                                              *");
    puts("*   Выполнил: Еркимбеков Д.А., группа бИД-261              *");
    puts("*                                                          *");
    puts("************************************************************");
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
/* переделал: вместо is_valid с флагом теперь строка с причиной */
const char *check_x(TFun f, double x)
{
    if (!isfinite(x))
        return "x не является числом";
    if (f == func_y && x > MAX_X_Y)
        return "x > 700: e^x не помещается в double";
    if (f == func_v && fabs(x) > MAX_X_V)
        return "|x| > 1000: sin и cos теряют точность";
    return NULL;
}

/* считаю f(x) через указатель, при отказе возвращаю NAN */
/* переделал: раньше был func_value с выбором по номеру функции */
double calc(TFun f, double x, const char **reason)
{
    double y;

    *reason = check_x(f, x);
    if (*reason != NULL)
        return NAN;

    y = f(x);
    if (!isfinite(y))
    {
        *reason = "результат не помещается в double";
        return NAN;
    }
    return y;
}

/* проверяю, входит ли x в промежуток типа type */
int in_interval(double x, double a, double b, int type)
{
    double eps = EPS * (fabs(a) + fabs(b) + 1);
    int left = (type == 1 || type == 4) ? (x >= a - eps) : (x > a + eps);
    int right = (type == 1 || type == 3) ? (x <= b + eps) : (x < b - eps);

    return left && right;
}

/* заполняю xs точками промежутка, возвращаю количество */
int form_x(double a, double b, double dx, int type, double *xs)
{
    int i, n = 0, steps = (int)((b - a) / dx + EPS) + 1;

    for (i = 0; i < steps; i++)
    {
        double x = a + i * dx;
        if (in_interval(x, a, b, type))
            xs[n++] = x;
    }
    return n;
}

/* sort_by_int: вход a, n; сортирую по возрастанию близости к целым */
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
