/*
* Автор: Войтенко А.
* Основы программирования и алгоритмизация
* Тема КП: "Разработка программы анализа функций"
* Программа считает значения функций Y(x) и V(x): в точке, таблицей
* на промежутке, графиком и для набора аргументов
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <locale.h>

#define EPS 1e-9      /* маленькое число, используемое как допуск при сравнении вещественных чисел */
#define KOL_10 10     /* в пункте 7 нужно ровно 10 значений */
#define G_W 60        /* ширина графика в символах, как в работе 22 */
#define G_H 40        /* высота графика в строках */

/* Указатель на функцию */
typedef double (*TFun)(double x);

/* Прототипы функций */
double Y(double x); // Функция вычисления первой функции Y(x)
double V(double x); // Функция вычисления второй функции V(x)
int func_odz(TFun f, double x); // Проверка, входит ли аргумент x в область допустимых значений функции
double func_znach(TFun f, double x); // Вычисление значения выбранной функции в точке x
int func_posl_nomer(double xn, double xk, double h, int type); // Определение номера последней точки таблицы с учётом типа промежутка
int func_stolb(double x, double x0, double x1); // Определение столбца точки на графике
int func_stroka(double y, double ymin, double ymax); // Определение строки точки на графике
double func_rand(double xmin, double xmax); // Генерация случайного вещественного числа в заданном диапазоне

int main(void)
{
    int choice;                /* пункт меню */
    int fn;                    /* выбор функции в пунктах 5-8: 1 - Y, 2 - V */
    int type;                  /* тип промежутка 1-4 */
    int n;                     /* сколько значений x */
	int i, j;                  /* счетчики циклов */
    int i_start, i_end;        /* номера первой и последней точки таблицы */
    double x, xn, xk, h;       /* аргумент, границы, шаг */
    TFun f;                    /* выбранная функция */
    double y[G_W];             /* значения функции в столбцах графика */
    int valid[G_W];            /* 1 - точка графика в ОДЗ, 0 - нет */
    double ymin, ymax;         /* границы графика по y */
    int found;                 /* 1 - уже была точка из ОДЗ */
    int c0, r0;                /* столбец и строка осей графика, -1 - оси не видно */

    setlocale(LC_CTYPE, ".UTF-8");
    srand((unsigned)time(NULL));

    /* приветственный экран */
    printf("==================================================\n");
    printf("  Курсовой проект: разработка программы анализа функций\n");
    printf("==================================================\n");
    printf("Программа вычисляет значения функций Y(x) и V(x):\n");
    printf("в точке, в таблице, для набора значений x,\n");
    printf("а также строит график функции.\n");
    printf("Если x не входит в ОДЗ, выводится \"вне ОДЗ\".\n");
    printf("Дробные числа вводите через точку, например: 0.5\n");

    do
    {
        printf("\n=========== МЕНЮ ===========\n");
        printf("Y(x) = sin(x^2 + 1/x + x^(1/3)) / tg(e^cos(sqrt(x))) * 10^-6\n");
        printf("V(x) = sin(2.3x - 1),     x > 2.5\n");
        printf("       1 - 3*ln|1 - x|,   0 <= x <= 2.5\n");
        printf("       2 - x,             x < 0\n");
        printf("--------------------------------\n");
        printf("1. Значение Y(x) в точке\n");
        printf("2. Значение V(x) в точке\n");
        printf("3. Таблица значений Y(x)\n");
        printf("4. Таблица значений V(x)\n");
        printf("5. График функции\n");
        printf("6. Значения для заданного набора x\n");
        printf("7. Значения от x_min с шагом dx (10 значений)\n");
        printf("8. Значения для N случайных x из (x_min, x_max)\n");
        printf("9. Завершение работы\n");
        printf("Ваш выбор: ");
        scanf("%d", &choice);

        /* пункты 1, 3 - Y; пункты 2, 4 - V; для пунктов 5-8 функцию выбирает пользователь */
        f = Y;
        if (choice == 2 || choice == 4)
        {
            f = V;
        }
        if (choice >= 5 && choice <= 8)
        {
            printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
            scanf("%d", &fn);
            if (fn != 1 && fn != 2)
            {
                printf("Ошибка: нужно выбрать 1 или 2!\n");
                continue;
            }
            if (fn == 2)
            {
                f = V;
            }
        }

        switch (choice)
        {
        case 1:
        case 2:
            printf("Введите x: ");
            scanf("%lf", &x);
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            if (func_odz(f, x) == 1)
                printf("| %10.4lf | %15.6e |\n", x, func_znach(f, x));
            else
                printf("| %10.4lf |   вне ОДЗ       |\n", x);
            printf("--------------------------------\n");
            break;

        case 3:
        case 4:
            printf("Введите x_n, x_k, шаг h: ");
            scanf("%lf %lf %lf", &xn, &xk, &h);
            printf("Тип промежутка (1 - (xn,xk)  2 - [xn,xk)  3 - (xn,xk]  4 - [xn,xk]): ");
            scanf("%d", &type);
            if (xn >= xk || h <= 0 || type < 1 || type > 4)
            {
                printf("Ошибка: нужно x_n < x_k, h > 0, тип от 1 до 4!\n");
                break;
            }
            /* левая граница не входит (типы 1, 3) - начинаем со второй точки */
            i_start = 0;
            if (type == 1 || type == 3)
                i_start = 1;
            i_end = func_posl_nomer(xn, xk, h, type);
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            for (i = i_start; i <= i_end; i++)
            {
                x = xn + i * h;
                if (func_odz(f, x) == 1)
                    printf("| %10.4lf | %15.6e |\n", x, func_znach(f, x));
                else
                    printf("| %10.4lf |   вне ОДЗ       |\n", x);
            }
            printf("--------------------------------\n");
            break;

        case 5:
            {
                int SCREENW = G_W, SCREENH = G_H; // размер поля вывода в символах
                char screen[G_W][G_H];
                double hx, hy;
                int xz, yz;

                printf("Введите x_n, x_k: ");
                scanf("%lf %lf", &xn, &xk);

                if (xn >= xk)
                {
                    printf("Ошибка: нужно x_n < x_k!\n");
                    break;
                }

                /* расчет значений функции и поиск минимального и максимального */
                found = 0;
                ymin = 0;
                ymax = 0;
                hx = (xk - xn) / (SCREENW - 1);

                for (j = 0, x = xn; j < SCREENW; ++j, x += hx)
                {
                    valid[j] = func_odz(f, x);

                    if (valid[j] == 1)
                    {
                        y[j] = func_znach(f, x);

                        if (y[j] < ymin)
                            ymin = y[j];

                        if (y[j] > ymax)
                            ymax = y[j];

                        found = 1;
                    }
                }

                if (found == 0)
                {
                    printf("Нет допустимых точек для построения графика!\n");
                    break;
                }

                /* защита от деления на ноль для постоянной функции */
                if (fabs(ymax - ymin) < EPS)
                {
                    ymin -= 1.0;
                    ymax += 1.0;
                }

                hy = (ymax - ymin) / (SCREENH - 1);

                /* положение осей; -1 означает, что ось не попадает в поле */
                xz = -1;
                if (xn <= 0.0 && xk >= 0.0)
                    xz = (int)floor((0.0 - xn) / hx + 0.5);

                yz = -1;
                if (ymin <= 0.0 && ymax >= 0.0)
                    yz = (int)floor(ymax / hy + 0.5);

                /* построение осей и заполнение массива пробелами */
                for (j = 0; j < SCREENH; ++j)
                {
                    for (i = 0; i < SCREENW; ++i)
                    {
                        if (j == yz && i == xz)
                            screen[i][j] = '+';
                        else if (j == yz)
                            screen[i][j] = '-';
                        else if (i == xz)
                            screen[i][j] = '|';
                        else
                            screen[i][j] = ' ';
                    }
                }

                /* определение положения значений функции на поле вывода */
                for (i = 0; i < SCREENW; ++i)
                {
                    if (valid[i] == 1)
                    {
                        j = (int)floor((ymax - y[i]) / hy + 0.5);

                        if (j < 0)
                            j = 0;
                        if (j >= SCREENH)
                            j = SCREENH - 1;

                        screen[i][j] = '*';
                    }
                }

                /* печать массива символов */
                printf("\nymax = %e\n", ymax);

                for (j = 0; j < SCREENH; ++j)
                {
                    for (i = 0; i < SCREENW; ++i)
                        putchar(screen[i][j]);

                    putchar('\n');
                }

                printf("ymin = %e\n", ymin);
                printf("x от %.3lf до %.3lf\n", xn, xk);
                break;
            }
        case 6:
            printf("Сколько значений x будете вводить: ");
            scanf("%d", &n);
            if (n < 1)
            {
                printf("Ошибка: нужно положительное число!\n");
                break;
            }
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            for (i = 1; i <= n; i++)
            {
                printf("x%d = ", i);
                scanf("%lf", &x);
                if (func_odz(f, x) == 1)
                    printf("| %10.4lf | %15.6e |\n", x, func_znach(f, x));
                else
                    printf("| %10.4lf |   вне ОДЗ       |\n", x);
            }
            printf("--------------------------------\n");
            break;

        case 7:
            printf("Введите x_min и шаг dx: ");
            scanf("%lf %lf", &xn, &h);
            if (h <= 0)
            {
                printf("Ошибка: нужно dx > 0!\n");
                break;
            }
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            for (i = 0; i < KOL_10; i++)
            {
                x = xn + i * h;
                if (func_odz(f, x) == 1)
                    printf("| %10.4lf | %15.6e |\n", x, func_znach(f, x));
                else
                    printf("| %10.4lf |   вне ОДЗ       |\n", x);
            }
            printf("--------------------------------\n");
            break;

        case 8:
            printf("Введите x_min, x_max, количество значений N: ");
            scanf("%lf %lf %d", &xn, &xk, &n);
            if (xn >= xk || n < 1)
            {
                printf("Ошибка: нужно x_min < x_max и N >= 1!\n");
                break;
            }
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            for (i = 0; i < n; i++)
            {
                x = func_rand(xn, xk);
                if (func_odz(f, x) == 1)
                    printf("| %10.4lf | %15.6e |\n", x, func_znach(f, x));
                else
                    printf("| %10.4lf |   вне ОДЗ       |\n", x);
            }
            printf("--------------------------------\n");
            break;

        case 9:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: выберите пункт от 1 до 9!\n");
            break;
        }
    } while (choice != 9);

    return 0;
}

double Y(double x)
{
    return sin(x * x + 1.0 / x + pow(x, 1.0 / 3.0)) / tan(exp(cos(sqrt(x)))) * 1e-6;
}

double V(double x)
{
    if (x > 2.5 + EPS)
        return sin(2.3 * x - 1.0);
    if (x >= -EPS)
        return 1.0 - 3.0 * log(fabs(1.0 - x));
    return 2.0 - x;
}

int func_odz(TFun f, double x)
{
    if (f == Y && (x < EPS || fabs(cos(exp(cos(sqrt(fabs(x)))))) < EPS))
        return 0;
    if (f == V && fabs(x - 1.0) < EPS)
        return 0;
    return 1;
}

double func_znach(TFun f, double x)
{
    return f(x);
}

int func_posl_nomer(double xn, double xk, double h, int type)
{
    double s = (xk - xn) / h;          /* сколько шагов помещается, дробное */
    int m = (int)floor(s + EPS);       /* целое число шагов */

    if ((type == 1 || type == 2) && fabs(s - m) < EPS)
        m = m - 1;
    return m;
}

int func_stolb(double x, double x0, double x1)
{
    return (int)((x - x0) / (x1 - x0) * (G_W - 1) + 0.5);
}

int func_stroka(double y, double ymin, double ymax)
{
    if (ymax - ymin < EPS)
        return G_H / 2;
    return (int)((ymax - y) / (ymax - ymin) * (G_H - 1) + 0.5);
}

double func_rand(double xmin, double xmax)
{
    return xmin + (xmax - xmin) * (rand() + 1.0) / (RAND_MAX + 2.0);
}
