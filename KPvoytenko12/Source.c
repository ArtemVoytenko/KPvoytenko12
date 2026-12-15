#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <locale.h>

/* Указатель на функцию: принимает x и признак ok (ok = 0, если x вне ОДЗ),
   возвращает значение функции */
typedef double (*TFun)(double, int*);

/* Прототипы функций */
double Y(double x, int* ok);
double V(double x, int* ok);

int main(void)
{
    int choice, fn, type, n, i, j, found, ok;
    double x, y, xn, xk, h, ymin, ymax, hx, hy, xz, yz;
    char ch;
    TFun f;

    setlocale(LC_ALL, ".UTF-8");
    srand((unsigned)time(NULL));

    /* приветственный экран */
    printf("==============================================\n");
    printf("  Лабораторная работа: табулирование функций\n");
    printf("==============================================\n");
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

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода!\n");
            while (getchar() != '\n');
            choice = -1;
            continue;
        }

        /* пункты 1, 3 - Y; пункты 2, 4 - V; для пунктов 5-8 функцию выбирает пользователь */
        f = Y;
        if (choice == 2 || choice == 4)
            f = V;
        if (choice >= 5 && choice <= 8)
        {
            printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
            if (scanf("%d", &fn) != 1 || (fn != 1 && fn != 2))
            {
                printf("Ошибка: нужно выбрать 1 или 2!\n");
                while (getchar() != '\n');
                continue;
            }
            if (fn == 2)
                f = V;
        }

        switch (choice)
        {
        case 1:
        case 2:
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1)
            {
                printf("Ошибка ввода числа!\n");
                while (getchar() != '\n');
                break;
            }
            y = f(x, &ok);
            if (ok)
                printf("Значение: %.6e\n", y);
            else
                printf("x вне ОДЗ\n");
            break;

        case 3:
        case 4:
            printf("Введите x_n, x_k, шаг h: ");
            if (scanf("%lf %lf %lf", &xn, &xk, &h) != 3 || xn >= xk || h <= 0.0)
            {
                printf("Ошибка: нужно три числа, x_n < x_k, h > 0!\n");
                while (getchar() != '\n');
                break;
            }
            printf("Тип промежутка (1 - (xn,xk)  2 - [xn,xk)  3 - (xn,xk]  4 - [xn,xk]): ");
            if (scanf("%d", &type) != 1 || type < 1 || type > 4)
            {
                printf("Ошибка: тип промежутка от 1 до 4!\n");
                while (getchar() != '\n');
                break;
            }

            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            /* левая граница не входит (типы 1, 3) - начинаем с xn + h */
            i = 0;
            if (type == 1 || type == 3)
                i = 1;
            for (; ; i++)
            {
                /* округление до 9 знаков убирает ошибку накопления:
                   без него -1.9 + 2*2.2 даёт 2.5000000000000004 вместо 2.5 */
                x = floor((xn + i * h) * 1e9 + 0.5) / 1e9;
                /* правая граница входит только в типах 3 и 4 */
                if ((type <= 2 && x >= xk) || (type >= 3 && x > xk))
                    break;
                y = f(x, &ok);
                if (ok)
                    printf("| %10.4lf | %15.6e |\n", x, y);
                else
                    printf("| %10.4lf |   вне ОДЗ       |\n", x);
            }
            printf("--------------------------------\n");
            break;

        case 5:
            printf("Введите x_n, x_k: ");
            if (scanf("%lf %lf", &xn, &xk) != 2 || xn >= xk)
            {
                printf("Ошибка: нужно два числа, x_n < x_k!\n");
                while (getchar() != '\n');
                break;
            }

            /* график 60 x 20 символов; сначала ищем наименьшее и наибольшее значение */
            hx = (xk - xn) / 59.0;
            found = 0;
            ymin = 0.0;
            ymax = 0.0;
            for (i = 0; i < 60; i++)
            {
                y = f(xn + i * hx, &ok);
                if (ok)
                {
                    if (found == 0 || y < ymin)
                        ymin = y;
                    if (found == 0 || y > ymax)
                        ymax = y;
                    found = 1;
                }
            }
            if (found == 0)
            {
                printf("Нет допустимых точек для построения графика!\n");
                break;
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

                    y = f(xn + i * hx, &ok);
                    if (ok && floor((ymax - y) / hy + 0.5) == j)
                        ch = '*';
                    putchar(ch);
                }
                putchar('\n');
            }
            printf("ymin = %e\n", ymin);
            printf("x от %.3lf до %.3lf\n", xn, xk);
            break;

        case 6:
            printf("Сколько значений x будете вводить: ");
            if (scanf("%d", &n) != 1 || n < 1)
            {
                printf("Ошибка: нужно положительное число!\n");
                while (getchar() != '\n');
                break;
            }
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            for (i = 1; i <= n; i++)
            {
                printf("x%d = ", i);
                if (scanf("%lf", &x) != 1)
                {
                    printf("Ошибка ввода числа, повторите!\n");
                    while (getchar() != '\n');
                    i--;
                    continue;
                }
                y = f(x, &ok);
                if (ok)
                    printf("| %10.4lf | %15.6e |\n", x, y);
                else
                    printf("| %10.4lf |   вне ОДЗ       |\n", x);
            }
            printf("--------------------------------\n");
            break;

        case 7:
            printf("Введите x_min и шаг dx: ");
            if (scanf("%lf %lf", &xn, &h) != 2 || h <= 0.0)
            {
                printf("Ошибка: нужно два числа, dx > 0!\n");
                while (getchar() != '\n');
                break;
            }
            printf("\n--------------------------------\n|     X      |    Результат    |\n--------------------------------\n");
            for (i = 0; i < 10; i++)
            {
                x = floor((xn + i * h) * 1e9 + 0.5) / 1e9;   /* округление, как в таблице */
                y = f(x, &ok);
                if (ok)
                    printf("| %10.4lf | %15.6e |\n", x, y);
                else
                    printf("| %10.4lf |   вне ОДЗ       |\n", x);
            }
            printf("--------------------------------\n");
            break;

        case 8:
            printf("Введите x_min, x_max, количество значений N: ");
            if (scanf("%lf %lf %d", &xn, &xk, &n) != 3 || xn >= xk || n < 1)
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
                y = f(x, &ok);
                if (ok)
                    printf("| %10.4lf | %15.6e |\n", x, y);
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
        }
    } while (choice != 9);

    system("pause");
    return 0;
}

/* Y(x) = sin(x^2 + 1/x + x^(1/3)) / tg(e^cos(sqrt(x))) * 10^-6.
   ОДЗ: x > 0, так как есть sqrt(x) и 1/x.
   Знаменатель tg(e^cos(sqrt(x))) в нуль не обращается: аргумент тангенса
   лежит в [1/e; e] ~ [0.37; 2.72], а нули тангенса - это 0 и pi ~ 3.14. */
double Y(double x, int* ok)
{
    *ok = 1;
    if (x <= 0.0)
    {
        *ok = 0;
        return 0.0;
    }
    return sin(x * x + 1.0 / x + pow(x, 1.0 / 3.0)) / tan(exp(cos(sqrt(x)))) * 1e-6;
}

/* V(x) - три ветки. ОДЗ: x != 1 (в ветке 0..2.5 логарифм нуля). */
double V(double x, int* ok)
{
    *ok = 1;
    if (x > 2.5)
        return sin(2.3 * x - 1.0);
    if (x >= 0.0)
    {
        if (x == 1.0)
        {
            *ok = 0;
            return 0.0;
        }
        return 1.0 - 3.0 * log(fabs(1.0 - x));
    }
    return 2.0 - x;
}
