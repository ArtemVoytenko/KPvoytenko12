#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <locale.h>

   /* Указатель на функцию и указатель на проверку ОДЗ */
typedef double (*TFun)(double);
typedef int (*TOdz)(double);

/* Прототипы функций */
double Y(double x);
int Y_odz(double x);
double V(double x);
int V_odz(double x);
void Out_Rez(TFun f, TOdz odz, double x);
void Table(TFun f, TOdz odz, double xn, double xk, double h, int type);
void Plot(TFun f, TOdz odz, double xn, double xk);

int main(void)
{
    int choice, fn, type, n, i, r;
    double x, xn, xk, h;
    TFun f;
    TOdz odz;

    setlocale(LC_ALL, ".UTF-8");
    srand((unsigned)time(NULL));

    /* приветственный экран */
    printf("==================================================\n");
    printf("  Курсовой проект: разработка программы анализа функций\n");
    printf("==================================================\n");
    printf("Программа вычисляет значения функций Y(x) и V(x):\n");
    printf("в точке, в таблице, для набора значений x,\n");
    printf("а также строит график функции.\n");
    printf("Если x не входит в ОДЗ, выводится \"вне ОДЗ\".\n");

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

        r = scanf("%d", &choice);
        if (r != 1)
        {
            printf("Ошибка ввода!\n");
            while (getchar() != '\n');
            choice = -1;
            continue;
        }

        /* пункты 1, 3 - Y; пункты 2, 4 - V; для пунктов 5-8 функцию выбирает пользователь */
        f = Y;
        odz = Y_odz;
        if (choice == 2 || choice == 4)
        {
            f = V;
            odz = V_odz;
        }
        if (choice >= 5 && choice <= 8)
        {
            printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
            r = scanf("%d", &fn);
            if (r != 1 || (fn != 1 && fn != 2))
            {
                printf("Ошибка: нужно выбрать 1 или 2!\n");
                while (getchar() != '\n');
                continue;
            }
            if (fn == 2)
            {
                f = V;
                odz = V_odz;
            }
        }

        switch (choice)
        {
        case 1:
        case 2:
            printf("Введите x: ");
            r = scanf("%lf", &x);
            if (r != 1)
            {
                printf("Ошибка ввода числа!\n");
                while (getchar() != '\n');
                break;
            }
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            Out_Rez(f, odz, x);
            printf("--------------------------------\n");
            break;

        case 3:
        case 4:
            printf("Введите x_n, x_k, шаг h: ");
            r = scanf("%lf %lf %lf", &xn, &xk, &h);
            if (r != 3 || xn >= xk || h <= 0.0)
            {
                printf("Ошибка: нужно три числа, x_n < x_k, h > 0!\n");
                while (getchar() != '\n');
                break;
            }
            printf("Тип промежутка (1 - (xn,xk)  2 - [xn,xk)  3 - (xn,xk]  4 - [xn,xk]): ");
            r = scanf("%d", &type);
            if (r != 1 || type < 1 || type > 4)
            {
                printf("Ошибка: тип промежутка от 1 до 4!\n");
                while (getchar() != '\n');
                break;
            }
            Table(f, odz, xn, xk, h, type);
            break;

        case 5:
            printf("Введите x_n, x_k: ");
            r = scanf("%lf %lf", &xn, &xk);
            if (r != 2 || xn >= xk)
            {
                printf("Ошибка: нужно два числа, x_n < x_k!\n");
                while (getchar() != '\n');
                break;
            }
            Plot(f, odz, xn, xk);
            break;

        case 6:
            printf("Сколько значений x будете вводить: ");
            r = scanf("%d", &n);
            if (r != 1 || n < 1)
            {
                printf("Ошибка: нужно положительное число!\n");
                while (getchar() != '\n');
                break;
            }
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            for (i = 1; i <= n; i++)
            {
                printf("x%d = ", i);
                r = scanf("%lf", &x);
                if (r != 1)
                {
                    printf("Ошибка ввода числа, повторите!\n");
                    while (getchar() != '\n');
                    i--;
                    continue;
                }
                Out_Rez(f, odz, x);
            }
            printf("--------------------------------\n");
            break;

        case 7:
            printf("Введите x_min и шаг dx: ");
            r = scanf("%lf %lf", &xn, &h);
            if (r != 2 || h <= 0.0)
            {
                printf("Ошибка: нужно два числа, dx > 0!\n");
                while (getchar() != '\n');
                break;
            }
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            for (i = 0; i < 10; i++)
                Out_Rez(f, odz, xn + i * h);
            printf("--------------------------------\n");
            break;

        case 8:
            printf("Введите x_min, x_max, количество значений N: ");
            r = scanf("%lf %lf %d", &xn, &xk, &n);
            if (r != 3 || xn >= xk || n < 1)
            {
                printf("Ошибка: нужно x_min < x_max и N >= 1!\n");
                while (getchar() != '\n');
                break;
            }
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            for (i = 0; i < n; i++)
            {
                /* случайное x строго внутри (x_min, x_max) */
                x = xn + (xk - xn) * (rand() % 9999 + 1) / 10000.0;
                Out_Rez(f, odz, x);
            }
            printf("--------------------------------\n");
            break;

        case 9:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: выберите пункт от 1 до 9!\n");
        }
    } while (choice != 9);

    system("pause");
    return 0;
}

/* Y(x) = sin(x^2 + 1/x + x^(1/3)) / tg(e^cos(sqrt(x))) * 10^-6 */
double Y(double x)
{
    return sin(x * x + 1.0 / x + pow(x, 1.0 / 3.0)) / tan(exp(cos(sqrt(x)))) * 1e-6;
}

/* ОДЗ для Y: x > 0; исключаем точки, где тангенс не определён. */
int Y_odz(double x)
{
    return x > 0.0 && cos(exp(cos(sqrt(x)))) != 0.0;
}

/* V(x) - три ветки */
double V(double x)
{
    if (x > 2.5)
        return sin(2.3 * x - 1.0);
    if (x >= 0.0)
        return 1.0 - 3.0 * log(fabs(1.0 - x));
    return 2.0 - x;
}

/* ОДЗ для V: x != 1 (логарифм нуля в ветке 0..2.5). */
int V_odz(double x)
{
    return x != 1.0;
}

/* Вывод одной строки таблицы: функция и проверка ОДЗ передаются по указателю */
void Out_Rez(TFun f, TOdz odz, double x)
{
    if (odz(x))
        printf("| %10.4lf | %15.6e |\n", x, f(x));
    else
        printf("| %10.4lf |   вне ОДЗ       |\n", x);
}

/* Таблица значений; type: 1 - (xn,xk)  2 - [xn,xk)  3 - (xn,xk]  4 - [xn,xk] */
void Table(TFun f, TOdz odz, double xn, double xk, double h, int type)
{
    int i;
    double x;

    printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
    /* левая граница не входит (типы 1, 3) - начинаем с xn + h */
    i = 0;
    if (type == 1 || type == 3)
        i = 1;
    x = xn + i * h;
    /* правая граница входит только в типах 3 и 4 */
    while ((type >= 3 && x <= xk) || (type <= 2 && x < xk))
    {
        Out_Rez(f, odz, x);
        i++;
        x = xn + i * h;
    }
    printf("--------------------------------\n");
}

/* График 60 x 20 символов. Каждое значение функции считается один раз
   и запоминается в массиве. */
void Plot(TFun f, TOdz odz, double xn, double xk)
{
    int i, j, found;
    int valid[60];
    double y[60];
    double x, hx, hy, ymin, ymax, xz, yz;
    char ch;

    hx = (xk - xn) / 59.0;
    found = 0;
    ymin = 0.0;
    ymax = 0.0;

    /* считаем значения и находим наименьшее и наибольшее */
    for (i = 0; i < 60; i++)
    {
        x = xn + i * hx;
        valid[i] = odz(x);
        if (valid[i])
        {
            y[i] = f(x);
            if (found == 0 || y[i] < ymin)
                ymin = y[i];
            if (found == 0 || y[i] > ymax)
                ymax = y[i];
            found = 1;
        }
    }
    if (found == 0)
    {
        printf("Нет допустимых точек для построения графика!\n");
        return;
    }
    if (ymax == ymin)
        ymax = ymin + 1.0;

    hy = (ymax - ymin) / 19.0;
    yz = floor(ymax / hy + 0.5);   /* номер строки, где y = 0 */
    xz = floor(-xn / hx + 0.5);    /* номер столбца, где x = 0 */

    printf("\nymax = %e\n", ymax);
    for (j = 0; j < 20; j++)
    {
        for (i = 0; i < 60; i++)
        {
            ch = ' ';
            if (j == yz) ch = '-';
            if (i == xz) ch = '|';
            if (j == yz && i == xz) ch = '+';
            if (valid[i] && floor((ymax - y[i]) / hy + 0.5) == j)
                ch = '*';
            putchar(ch);
        }
        putchar('\n');
    }
    printf("ymin = %e\n", ymin);
    printf("x от %.3lf до %.3lf\n", xn, xk);
}
