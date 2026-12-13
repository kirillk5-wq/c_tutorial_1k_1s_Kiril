#include "app.h"
#include "funcs.h"

int main()
{
    double a = 2.0;
    double b = 6.0;
    double eps = 1e-7;

    int n;
    double result;
    double exact = exactIntegral(a, b);

    printf("Integral: from 2 to 6 exp(x/2)*sin(4x) dx\n");
    printf("Precision: %.10g\n\n", eps);

    printf("Exact result: %.12lf\n\n", exact);

    result = leftRectangles(a, b, eps, &n);

    printf("Left rectangles:\n");
    printf("Result: %.12lf\n", result);
    printf("Error: %.12lf\n", fabs(result - exact));
    printf("Subintervals: %d\n\n", n);

    result = rightRectangles(a, b, eps, &n);

    printf("Right rectangles:\n");
    printf("Result: %.12lf\n", result);
    printf("Error: %.12lf\n", fabs(result - exact));
    printf("Subintervals: %d\n\n", n);

    result = middleRectangles(a, b, eps, &n);

    printf("Middle rectangles:\n");
    printf("Result: %.12lf\n", result);
    printf("Error: %.12lf\n", fabs(result - exact));
    printf("Subintervals: %d\n\n", n);

    result = trapezoids(a, b, eps, &n);

    printf("Trapezoidal method:\n");
    printf("Result: %.12lf\n", result);
    printf("Error: %.12lf\n", fabs(result - exact));
    printf("Subintervals: %d\n\n", n);

    result = simpson(a, b, eps, &n);

    printf("Simpson's method:\n");
    printf("Result: %.12lf\n", result);
    printf("Error: %.12lf\n", fabs(result - exact));
    printf("Subintervals: %d\n\n", n);

    return 0;
}