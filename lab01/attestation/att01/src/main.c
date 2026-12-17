#include "app.h"

int main(void)
{
    double x, y, z;

    printf("Enter x (radians): ");

    if (!readdouble(&x)) {
        printf("Input error!\n");
        return 1;
    }

    printf("Enter y (radians): ");

    if (!readdouble(&y)) {
        printf("Input error!\n");
        return 1;
    }

    if (x == 0.0) {
        printf("Error: division by zero!\n");
        return 1;
    }

    z = calculate(x, y);

    if (!isfinite(z)) {
        printf("Calculation error!\n");
        return 1;
    }

    printf("Result: %.6f\n", z);

    return 0;
}