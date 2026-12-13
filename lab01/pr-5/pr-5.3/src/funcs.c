#include "app.h"
#include "funcs.h"

double f(double x)
{
    return exp(x / 2.0) * sin(4.0 * x);
}

enum Method
{
    LEFT,
    RIGHT,
    MIDDLE,
    TRAPEZOID,
    SIMPSON
};

static double integrate(double a, double b, int n, enum Method method)
{
    double h = (b - a) / n;
    double sum = 0.0;

    if (method == LEFT)
    {
        for (int i = 0; i < n; i++)
            sum += f(a + i * h);

        return sum * h;
    }

    if (method == RIGHT)
    {
        for (int i = 1; i <= n; i++)
            sum += f(a + i * h);

        return sum * h;
    }

    if (method == MIDDLE)
    {
        for (int i = 0; i < n; i++)
            sum += f(a + (i + 0.5) * h);

        return sum * h;
    }

    if (method == TRAPEZOID)
    {
        sum = (f(a) + f(b)) / 2.0;

        for (int i = 1; i < n; i++)
            sum += f(a + i * h);

        return sum * h;
    }

    if (method == SIMPSON)
    {
        sum = f(a) + f(b);

        for (int i = 1; i < n; i++)
        {
            if (i % 2 == 0)
                sum += 2.0 * f(a + i * h);
            else
                sum += 4.0 * f(a + i * h);
        }

        return sum * h / 3.0;
    }

    return 0.0;
}

static double calculate(double a, double b, double eps,
    int* nUsed, enum Method method, int order)
{
    int n = 2;

    double previous = integrate(a, b, n, method);
    double previousExtrapolated = 0.0;
    int hasExtrapolated = 0;

    while (n < 16777216)
    {
        n *= 2;

        double current = integrate(a, b, n, method);
        double result;
        double error;

        if (order == 1)
        {
            result = 2.0 * current - previous;

            if (hasExtrapolated)
            {
                error = fabs(result - previousExtrapolated) / 3.0;

                if (error <= eps)
                {
                    *nUsed = n;
                    return result;
                }
            }

            previousExtrapolated = result;
            hasExtrapolated = 1;
        }
        else
        {
            error = fabs(current - previous) /
                (pow(2.0, order) - 1.0);

            if (error <= eps)
            {
                *nUsed = n;
                return current;
            }
        }

        previous = current;
    }

    *nUsed = n;
    return integrate(a, b, n, method);
}

double leftRectangles(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, LEFT, 1);
}

double rightRectangles(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, RIGHT, 1);
}

double middleRectangles(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, MIDDLE, 2);
}

double trapezoids(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, TRAPEZOID, 2);
}

double simpson(double a, double b, double eps, int* n)
{
    return calculate(a, b, eps, n, SIMPSON, 4);
}

double exactIntegral(double a, double b)
{
    double fb = exp(b / 2.0) *
        (2.0 * sin(4.0 * b) - 16.0 * cos(4.0 * b)) / 65.0;

    double fa = exp(a / 2.0) *
        (2.0 * sin(4.0 * a) - 16.0 * cos(4.0 * a)) / 65.0;

    return fb - fa;
}