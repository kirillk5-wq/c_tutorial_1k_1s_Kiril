#include "app.h"

int readint(int* number)
{
    char line[line_size];
    int i = 0;
    int sign = 1;
    int digit;
    unsigned long long value = 0;
    unsigned long long limit;

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;

    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF) {}

        return 0;
    }

    while (line[i] == ' ' || line[i] == '\t')
        i++;

    if (line[i] == '-') {
        sign = -1;
        i++;
    }
    else if (line[i] == '+') {
        i++;
    }

    if (line[i] < '0' || line[i] > '9')
        return 0;

    limit = (sign < 0) ? 2147483648ULL : 2147483647ULL;

    while (line[i] >= '0' && line[i] <= '9') {
        digit = line[i] - '0';

        if (value > (limit - digit) / 10)
            return 0;

        value = value * 10 + digit;
        i++;
    }

    while (line[i] == ' ' || line[i] == '\t' ||
        line[i] == '\n' || line[i] == '\r')
        i++;

    if (line[i] != '\0')
        return 0;

    if (sign < 0) {
        if (value == 2147483648ULL)
            *number = -2147483647 - 1;
        else
            *number = -(int)value;
    }
    else {
        *number = (int)value;
    }

    return 1;
}

void mergearrays(const int* a, int n1,
    const int* b, int n2,
    int* result)
{
    int i = 0, j = 0, k = 0;

    while (i < n1 && j < n2) {
        if (*(a + i) <= *(b + j))
            *(result + k++) = *(a + i++);
        else
            *(result + k++) = *(b + j++);
    }

    while (i < n1)
        *(result + k++) = *(a + i++);

    while (j < n2)
        *(result + k++) = *(b + j++);
}

void printarray(const int* arr, int n)
{
    int i;

    for (i = 0; i < n; i++)
        printf("%d ", *(arr + i));

    printf("\n");
}

int issorted(const int* arr, int n)
{
    int i;

    for (i = 1; i < n; i++) {
        if (*(arr + i) < *(arr + i - 1))
            return 0;
    }

    return 1;
}