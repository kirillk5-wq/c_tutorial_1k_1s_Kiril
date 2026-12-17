#include "app.h"

int main(void)
{
    int a[max_size], b[max_size];
    int result[max_size * 2];

    int n1, n2;
    int i;

    printf("Enter size of first array (1-100): ");

    if (!readint(&n1) || n1 < 1 || n1 > max_size) {
        printf("Invalid size!\n");
        return 1;
    }

    printf("Enter first sorted array:\n");

    for (i = 0; i < n1; i++) {
        if (!readint(&a[i])) {
            printf("Invalid input!\n");
            return 1;
        }
    }

    if (!issorted(a, n1)) {
        printf("Array must be sorted!\n");
        return 1;
    }

    printf("Enter size of second array (1-100): ");

    if (!readint(&n2) || n2 < 1 || n2 > max_size) {
        printf("Invalid size!\n");
        return 1;
    }

    printf("Enter second sorted array:\n");

    for (i = 0; i < n2; i++) {
        if (!readint(&b[i])) {
            printf("Invalid input!\n");
            return 1;
        }
    }

    if (!issorted(b, n2)) {
        printf("Array must be sorted!\n");
        return 1;
    }

    mergearrays(a, n1, b, n2, result);

    printf("First array: ");
    printarray(a, n1);

    printf("Second array: ");
    printarray(b, n2);

    printf("Merged array: ");
    printarray(result, n1 + n2);

    return 0;
}