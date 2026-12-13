#include "app.h"
#include "funcs.h"

int main()
{
    double a = 0;
    double b = 1;
    double eps = 0.000001;

    int iterations;

    double root;

    printf("Equation: 2^x + 5x - 3 = 0\n");
    printf("Precision: %lf\n\n", eps);

    root = bisection(a, b, eps, &iterations);
    printf("Bisection method:\n");
    printf("Root = %.10lf\n", root);
    printf("Iterations = %d\n\n", iterations);

    root = simpleIteration(0.5, eps, &iterations);
    printf("Simple iteration method:\n");
    printf("Root = %.10lf\n", root);
    printf("Iterations = %d\n\n", iterations);

    root = chord(a, b, eps, &iterations);
    printf("Chord method:\n");
    printf("Root = %.10lf\n", root);
    printf("Iterations = %d\n\n", iterations);

    root = newton(0.5, eps, &iterations);
    printf("Newton method:\n");
    printf("Root = %.10lf\n", root);
    printf("Iterations = %d\n\n", iterations);

    root = secant(0, 1, eps, &iterations);
    printf("Secant method:\n");
    printf("Root = %.10lf\n", root);
    printf("Iterations = %d\n", iterations);

    return 0;
}