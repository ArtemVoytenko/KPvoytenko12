#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <locale.h>

/* ---------- математические функции ---------- */

/* F1: Y(x) = sin(x^2 + 1/x + x^(1/3)) / tg(e^cos(sqrt(x))) * 10^-6 */
double Y(double x)
{
    return sin(x * x + 1.0 / x + pow(x, 1.0 / 3.0)) / tan(exp(cos(sqrt(x)))) * 1e-6;
}

/* F2: V(x) - три ветки */
double V(double x)
{
    if (x > 2.5)
    {
        return sin(2.3 * x - 1.0);
    }
    else if (x >= 0.0)
    {
        return 1.0 - 3.0 * log(fabs(1.0 - x));
    }
    else
    {
        return 2.0 - x;
    }
}

/* ---------- проверки ОДЗ ---------- */

/* Y: x > 0 (корень, 1/x, корень 3-й степени), tg не равен 0, ограничение по точности */
int check_Y(double x)
{
    if (x <= 1e-9)
    {
        return 0;
    }
    if (x > 1e6)
    {
        return 0;
    }
    if (fabs(tan(exp(cos(sqrt(x))))) < 1e-9)
    {
        return 0;
    }
    return 1;
}

/* V: в ветке 0..2.5 нельзя x = 1 (ln 0), ограничение по точности */
int check_V(double x)
{
    if (fabs(x) > 1e6)
    {
        return 0;
    }
    if (x >= 0.0 && x <= 2.5 && fabs(1.0 - x) < 1e-9)
    {
        return 0;
    }
    return 1;
}

/* f = 1 -> Y, f = 2 -> V */
int check_odz(int f, double x)
{
    if (f == 1)
    {
        return check_Y(x);
    }
    return check_V(x);
}

double calc(int f, double x)
{
    if (f == 1)
    {
        return Y(x);
    }
    return V(x);
}

/* ---------- проверки введенных параметров ---------- */

int check_interval(double a, double b)
{
    if (a < b)
    {
        return 1;
    }
    return 0;
}

int check_step(double h)
{
    if (h > 0.0)
    {
        return 1;
    }
    return 0;
}

int check_count(int n)
{
    if (n >= 1 && n <= 1000)
    {
        return 1;
    }
    return 0;
}

int check_type(int t)
{
    if (t >= 1 && t <= 4)
    {
        return 1;
    }
    return 0;
}

/* ---------- ввод / вывод ---------- */

void clear_input(void)
{
    while (getchar() != '\n');
}

/* возвращает 1 или 2, при ошибке 0 */
int input_func(void)
{
    int f;
    printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
    if (scanf("%d", &f) != 1)
    {
        clear_input();
        return 0;
    }
    if (f != 1 && f != 2)
    {
        return 0;
    }
    return f;
}

void print_header(void)
{
    printf("\n--------------------------------\n");
    printf("|     X      |    Результат    |\n");
    printf("--------------------------------\n");
}

void print_value(int f, double x)
{
    if (check_odz(f, x) == 0)
    {
        printf("| %10.4lf |   вне ОДЗ       |\n", x);
    }
    else
    {
        printf("| %10.4lf | %15.6e |\n", x, calc(f, x));
    }
}

/* табуляция; type: 1 - (a,b)  2 - [a,b)  3 - (a,b]  4 - [a,b] */
void print_table(int f, double xn, double xk, double h, int type)
{
    int i, right_closed;
    double x;

    right_closed = 0;
    if (type == 3 || type == 4)
    {
        right_closed = 1;
    }

    i = 0;
    if (type == 1 || type == 3)
    {
        i = 1;
    }

    print_header();
    x = xn + i * h;
    while ((right_closed == 1 && x <= xk + 1e-9) || (right_closed == 0 && x < xk - 1e-9))
    {
        print_value(f, x);
        i++;
        x = xn + i * h;
    }
    printf("--------------------------------\n");
}

/* ---------- график (60 x 20 символов) ---------- */

void plot(int f, double xn, double xk)
{
    int i, j, xz, yz, found, row;
    double hx, hy, x, y, ymin, ymax, t;
    char ch;

    hx = (xk - xn) / 59.0;
    found = 0;
    ymin = 0.0;
    ymax = 0.0;

    for (i = 0; i < 60; i++)
    {
        x = xn + i * hx;
        if (check_odz(f, x) == 1)
        {
            y = calc(f, x);
            if (found == 0)
            {
                ymin = y;
                ymax = y;
                found = 1;
            }
            else
            {
                if (y < ymin) ymin = y;
                if (y > ymax) ymax = y;
            }
        }
    }

    if (found == 0)
    {
        printf("Нет допустимых точек для построения графика!\n");
        return;
    }

    if (ymax == ymin)
    {
        ymax = ymin + 1.0;
    }

    hy = (ymax - ymin) / 19.0;

    /* положение осей (-1, если ось за пределами экрана) */
    t = floor(ymax / hy + 0.5);
    yz = -1;
    if (t >= 0.0 && t <= 19.0)
    {
        yz = (int)t;
    }
    t = floor(-xn / hx + 0.5);
    xz = -1;
    if (t >= 0.0 && t <= 59.0)
    {
        xz = (int)t;
    }

    printf("\nymax = %e\n", ymax);
    for (j = 0; j < 20; j++)
    {
        for (i = 0; i < 60; i++)
        {
            ch = ' ';
            if (j == yz) ch = '-';
            if (i == xz) ch = '|';
            if (j == yz && i == xz) ch = '+';

            x = xn + i * hx;
            if (check_odz(f, x) == 1)
            {
                y = calc(f, x);
                row = (int)floor((ymax - y) / hy + 0.5);
                if (row == j)
                {
                    ch = '*';
                }
            }
            putchar(ch);
        }
        putchar('\n');
    }
    printf("ymin = %e\n", ymin);
    printf("x от %.3lf до %.3lf\n\n", xn, xk);
}

/* ---------- главная функция ---------- */

int main(void)
{
    int choice, f, type, n, i;
    double x, xn, xk, h;

    setlocale(LC_ALL, ".UTF-8");
    srand((unsigned)time(NULL));

    choice = -1;
    do
    {
        printf("\n=========== МЕНЮ ===========\n");
        printf("1. Значение Y(x) в точке\n");
        printf("2. Значение V(x) в точке\n");
        printf("3. Таблица значений Y(x)\n");
        printf("4. Таблица значений V(x)\n");
        printf("5. График функции\n");
        printf("6. Завершение работы\n");
        printf("7. Значения для заданного набора x\n");
        printf("8. Значения от x_min с шагом dx (10 значений)\n");
        printf("9. Значения для N случайных x из (x_min, x_max)\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода!\n");
            clear_input();
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
        case 2:
            f = choice;
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1)
            {
                printf("Ошибка ввода числа!\n");
                clear_input();
                break;
            }
            print_header();
            print_value(f, x);
            printf("--------------------------------\n");
            break;

        case 3:
        case 4:
            f = choice - 2;
            printf("Введите x_n, x_k: ");
            if (scanf("%lf %lf", &xn, &xk) != 2)
            {
                printf("Ошибка ввода!\n");
                clear_input();
                break;
            }
            if (check_interval(xn, xk) == 0)
            {
                printf("Ошибка: x_n должно быть меньше x_k!\n");
                break;
            }
            printf("Введите шаг h: ");
            if (scanf("%lf", &h) != 1)
            {
                printf("Ошибка ввода!\n");
                clear_input();
                break;
            }
            if (check_step(h) == 0)
            {
                printf("Ошибка: шаг должен быть больше 0!\n");
                break;
            }
            printf("Тип промежутка (1 - (xn,xk)  2 - [xn,xk)  3 - (xn,xk]  4 - [xn,xk]): ");
            if (scanf("%d", &type) != 1)
            {
                printf("Ошибка ввода!\n");
                clear_input();
                break;
            }
            if (check_type(type) == 0)
            {
                printf("Ошибка: тип промежутка от 1 до 4!\n");
                break;
            }
            print_table(f, xn, xk, h, type);
            break;

        case 5:
            f = input_func();
            if (f == 0)
            {
                printf("Ошибка: нужно выбрать 1 или 2!\n");
                break;
            }
            printf("Введите x_n, x_k: ");
            if (scanf("%lf %lf", &xn, &xk) != 2)
            {
                printf("Ошибка ввода!\n");
                clear_input();
                break;
            }
            if (check_interval(xn, xk) == 0)
            {
                printf("Ошибка: x_n должно быть меньше x_k!\n");
                break;
            }
            plot(f, xn, xk);
            break;

        case 6:
            printf("Завершение работы.\n");
            break;

        case 7:
            f = input_func();
            if (f == 0)
            {
                printf("Ошибка: нужно выбрать 1 или 2!\n");
                break;
            }
            printf("Сколько значений x будете вводить: ");
            if (scanf("%d", &n) != 1)
            {
                printf("Ошибка ввода!\n");
                clear_input();
                break;
            }
            if (check_count(n) == 0)
            {
                printf("Ошибка: количество от 1 до 1000!\n");
                break;
            }
            print_header();
            for (i = 1; i <= n; i++)
            {
                printf("x%d = ", i);
                if (scanf("%lf", &x) != 1)
                {
                    printf("Ошибка ввода числа, повторите!\n");
                    clear_input();
                    i--;
                    continue;
                }
                print_value(f, x);
            }
            printf("--------------------------------\n");
            break;

        case 8:
            f = input_func();
            if (f == 0)
            {
                printf("Ошибка: нужно выбрать 1 или 2!\n");
                break;
            }
            printf("Введите x_min и шаг dx: ");
            if (scanf("%lf %lf", &xn, &h) != 2)
            {
                printf("Ошибка ввода!\n");
                clear_input();
                break;
            }
            if (check_step(h) == 0)
            {
                printf("Ошибка: шаг должен быть больше 0!\n");
                break;
            }
            print_header();
            for (i = 0; i < 10; i++)
            {
                print_value(f, xn + i * h);
            }
            printf("--------------------------------\n");
            break;

        case 9:
            f = input_func();
            if (f == 0)
            {
                printf("Ошибка: нужно выбрать 1 или 2!\n");
                break;
            }
            printf("Введите x_min, x_max: ");
            if (scanf("%lf %lf", &xn, &xk) != 2)
            {
                printf("Ошибка ввода!\n");
                clear_input();
                break;
            }
            if (check_interval(xn, xk) == 0)
            {
                printf("Ошибка: x_min должно быть меньше x_max!\n");
                break;
            }
            printf("Введите количество значений N: ");
            if (scanf("%d", &n) != 1)
            {
                printf("Ошибка ввода!\n");
                clear_input();
                break;
            }
            if (check_count(n) == 0)
            {
                printf("Ошибка: количество от 1 до 1000!\n");
                break;
            }
            print_header();
            for (i = 0; i < n; i++)
            {
                x = xn + (xk - xn) * (rand() % 9999 + 1) / 10000.0;
                print_value(f, x);
            }
            printf("--------------------------------\n");
            break;

        default:
            printf("Ошибка: выберите пункт от 1 до 9!\n");
        }
    } while (choice != 6);

    system("pause");
    return 0;
}
