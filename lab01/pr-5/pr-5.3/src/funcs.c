#include "app.h"
#include "funcs.h"

double f(double x)
{
    return exp(x / 2.0) * sin(4.0 * x);
}

static double left(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0;

    for (int i = 0; i < n; i++)
        sum += f(a + i * h);

    return sum * h;
}

static double right(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0;

    for (int i = 1; i <= n; i++)
        sum += f(a + i * h);

    return sum * h;
}

static double middle(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0;

    for (int i = 0; i < n; i++)
        sum += f(a + (i + 0.5) * h);

    return sum * h;
}

static double trapezoid(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = (f(a) + f(b)) / 2.0;

    for (int i = 1; i < n; i++)
        sum += f(a + i * h);

    return sum * h;
}

static double parabola(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = f(a) + f(b);

    for (int i = 1; i < n; i++)
    {
        if (i % 2 == 0)
            sum += 2 * f(a + i * h);
        else
            sum += 4 * f(a + i * h);
    }

    return sum * h / 3.0;
}

typedef double (*IntegrationFunction)(double, double, int);

static double calculate(
    double a, double b,
    double eps, int* n,
    IntegrationFunction method,
    int order)
{
    *n = 2;

    double previous = method(a, b, *n);

    while (*n < 16777216)
    {
        *n *= 2;

        double current = method(a, b, *n);

        double error = fabs(current - previous) /
            (pow(2.0, order) - 1.0);

        if (error <= eps)
            return current;

        previous = current;
    }

    return previous;
}

double leftRectangles(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, left, 1);
}

double rightRectangles(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, right, 1);
}

double middleRectangles(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, middle, 2);
}

double trapezoids(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, trapezoid, 2);
}

double simpson(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, parabola, 4);
}

double exactIntegral(double a, double b)
{
    double fb = exp(b / 2.0) *
        (2 * sin(4 * b) - 16 * cos(4 * b)) / 65.0;

    double fa = exp(a / 2.0) *
        (2 * sin(4 * a) - 16 * cos(4 * a)) / 65.0;

    return fb - fa;
}