#include "app.h"

int readdouble(double* number)
{
    char line[line_size];
    char* end;
    double value;

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;

    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF) {}

        return 0;
    }

    value = strtod(line, &end);

    while (*end == ' ' || *end == '\t' ||
        *end == '\n' || *end == '\r')
        end++;

    if (line == end || *end != '\0' || !isfinite(value))
        return 0;

    *number = value;

    return 1;
}

double calculate(double x, double y)
{
    return sin(x) / x + cos(y);
}