#include "app.h"
#include "funcs.h"

double f(double x)
{
    return pow(2, x) + 5 * x - 3;
}

double df(double x)
{
    return pow(2, x) * log(2) + 5;
}

double bisection(double a, double b, double eps, int* iterations)
{
    int i = 0;
    double c;

    while ((b - a) / 2 > eps && i < 10000)
    {
        c = (a + b) / 2;

        if (f(a) * f(c) < 0)
            b = c;
        else
            a = c;

        i++;
    }

    *iterations = i;
    return (a + b) / 2;
}

double simpleIteration(double x0, double eps, int* iterations)
{
    double x1;
    int i = 0;

    do
    {
        x1 = (3 - pow(2, x0)) / 5;

        i++;

        if (fabs(x1 - x0) < eps)
            break;

        x0 = x1;

    } while (i < 10000);

    *iterations = i;
    return x1;
}

double chord(double a, double b, double eps, int* iterations)
{
    double x;
    int i = 0;

    do
    {
        x = a - f(a) * (b - a) / (f(b) - f(a));

        if (fabs(f(x)) < eps)
            break;

        if (f(a) * f(x) < 0)
            b = x;
        else
            a = x;

        i++;

    } while (i < 10000);

    *iterations = i;
    return x;
}

double newton(double x0, double eps, int* iterations)
{
    double x1;
    int i = 0;

    do
    {
        x1 = x0 - f(x0) / df(x0);

        i++;

        if (fabs(x1 - x0) < eps)
            break;

        x0 = x1;

    } while (i < 10000);

    *iterations = i;
    return x1;
}

double secant(double x0, double x1, double eps, int* iterations)
{
    double x2;
    int i = 0;

    do
    {
        double denominator = f(x1) - f(x0);

        if (fabs(denominator) < 1e-15)
            break;

        x2 = x1 - f(x1) * (x1 - x0) / denominator;

        i++;

        if (fabs(x2 - x1) < eps)
            break;

        x0 = x1;
        x1 = x2;

    } while (i < 10000);

    *iterations = i;
    return x2;
}