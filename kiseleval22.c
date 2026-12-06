#include <stdio.h>
#include <math.h>
#include <locale.h>

#define MAX_N 100
typedef double (*TFun)(double);

int main()
{
    setlocale(LC_ALL, "RUS");
    int item, i, n, k;
    double x, a, b, h;
    double xs[100];
    double mas[MAX_N][2];
    TFun f;

    do
    {
        printf("\n\tМЕНЮ\n"
               "1 - вычислить значение функции\n"
               "2 - табулировать функцию\n"
               "3 - выполнить операцию (инд. задание, вариант 7:\n"
               "    найти аргумент, в котором функция меняет знак)\n"
               "4 - выход\n> ");
        if (scanf("%d", &item) != 1)
            item = 0;
        if (item == 4){
            break; 
        }            
        else if ((item < 1) || (item > 3))
        {
            printf("Недопустимое значение\n");
        }
        else
        {
            printf("Выберите функцию: 1 - S(x), 2 - V(x), 3 - Y(x): ");
            scanf("%d", &k);
            if (k == 1)
            {
                f = fun_S;
            }
            else if (k == 2)
            {
                f = fun_V;
            }
            else if (k == 3)
            {
                f = fun_Y;
            }
            else
            {
                printf("Неверный выбор функции\n");
                item = 0;
            }


            switch (item)
            {  
            case 1:
                printf("Задайте значение x:");
                scanf("%lf", &x);
                printf("f(%g) = %lf\n", x, f(x));
                break;

            case 2:
                printf("Задайте интервал (a b) и шаг h:");
                scanf("%lf%lf%lf", &a, &b, &h);
                Out_Rez(f, a, b, h);
                n = Tab_Mas(f, a, b, h, mas);
                printf("Двумерный массив аргументов и значений:\n");
                Out_Mas(mas, n);
                break;

            case 3:
                printf("Сколько значений x ввести (1..100):");
                scanf("%d", &n);
                if (n < 1)
                    n = 1;
                if (n > 100)
                    n = 100;
                for (i = 0; i < n; i++)
                {
                    printf("x[%d]:", i + 1);
                    scanf("%lf", &xs[i]);
                }
                x = calculate(f, xs, n);
                if (x != 0.0)
                    printf("Функция меняет знак при x = %lf\n", x);
                else
                    printf("Смена знака не обнаружена, результат: 0\n");
                break;      
            case 4:
                break;
            }
        }
    } while (item != 4);

    printf("Программа завершена.\n");
    return 0;
}

double fun_S(double x)
{
    double q = (x - 1.0) / (x + 1.0);
    return q + pow(q, 3) / 3.0 + pow(q, 5) / 5.0 + pow(q, 7) / 7.0;
}

double fun_V(double x)
{
    if (x > 1.0)
        return sqrt(tan(x * x - 1.0));
    if (x >= 0.0)
        return -2.0 * x;
    return exp(cos(x));
}

double fun_Y(double x)
{
    if (x <= 0.0)
        return 0.0;
    return log(fabs(sqrt(pow(x, 3))));
}

void Out_Rez(TFun f, double xn, double xk, double h)
{
    double x;
    printf("+---------+-----------+\n");
    printf("|    x    |    f(x)   |\n");
    printf("+---------+-----------+\n");
    for (x = xn; x <= xk + h / 2; x += h)
    {
        printf("| %7.2lf | %9.4lf |\n", x, f(x));
    }
    printf("+---------+-----------+\n");
}

double calculate(TFun fy, double *x, int n)
{
    int d_z = 0;
    double d_z1 = 0.0;
    int i;

    for (i = 0; i < n; i++)
    {
        double y = fy(x[i]);
        if (y == 0.0)
            return x[i];
        if (d_z && d_z1 * y < 0.0)
            return x[i];
        d_z1 = (y > 0.0) ? 1.0 : -1.0;
        d_z = 1;
    }
    return 0.0;
}

int Tab_Mas(TFun f, double a, double b, double h, double mas[][2])
{
    int i = 0;
    double x;
    if (h <= 0.0)          /* защита от неверного шага */
        return 0;
    for (x = a; x <= b + h / 2.0 && i < MAX_N; x += h, i++)
    {
        mas[i][0] = x;
        mas[i][1] = f(x);
    }
    return i;
}

void Out_Mas(double mas[][2], int n)
{
    int i;
    printf("+---------+-----------+\n");
    printf("|    x    |    f(x)   |\n");
    printf("+---------+-----------+\n");
    for (i = 0; i < n; i++)
        printf("| %7.2lf | %9.4lf |\n", mas[i][0], mas[i][1]);
    printf("+---------+-----------+\n");
}

