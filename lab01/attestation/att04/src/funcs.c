#include "app.h"

int readline(char* str, int size)
{
    int ch;
    size_t len;

    if (fgets(str, size, stdin) == NULL)
        return 0;

    len = strlen(str);

    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
        return 1;
    }

    if (!feof(stdin)) {
        ch = getchar();

        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF)
                ch = getchar();

            return 0;
        }
    }

    return 1;
}

int readint(int* number)
{
    char line[line_size];
    int i = 0;
    int sign = 1;
    int digit;
    unsigned long long value = 0;
    unsigned long long limit;

    if (!readline(line, line_size))
        return 0;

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

int readdouble(double* number)
{
    char line[line_size];
    char* end;
    double value;

    if (!readline(line, line_size))
        return 0;

    value = strtod(line, &end);

    while (*end == ' ' || *end == '\t' ||
        *end == '\n' || *end == '\r')
        end++;

    if (line == end || *end != '\0' || !isfinite(value))
        return 0;

    *number = value;

    return 1;
}

int validtext(const char* str)
{
    int i;

    if (str[0] == '\0')
        return 0;

    for (i = 0; str[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)str[i];

        if (ch < 32 || ch > 126 || ch == ';')
            return 0;
    }

    return 1;
}

int readplant(plant* p)
{
    printf("Enter plant name: ");

    if (!readline(p->name, max_length))
        return 0;

    if (!validtext(p->name))
        return 0;

    printf("Enter plant species: ");

    if (!readline(p->species, max_length))
        return 0;

    if (!validtext(p->species))
        return 0;

    printf("Enter plant height: ");

    if (!readdouble(&p->height))
        return 0;

    if (p->height < 0)
        return 0;

    return 1;
}

void selectplants(const plant* plants,
    int count,
    const char* species,
    plant* selected,
    int* selectedCount)
{
    int i;

    *selectedCount = 0;

    for (i = 0; i < count; i++) {
        if (strcmp(plants[i].species, species) == 0) {
            selected[*selectedCount] = plants[i];
            (*selectedCount)++;
        }
    }
}

void sortplants(plant* plants, int count)
{
    int i, j;
    plant temp;

    for (i = 1; i < count; i++) {
        temp = plants[i];
        j = i - 1;

        while (j >= 0 && plants[j].height > temp.height) {
            plants[j + 1] = plants[j];
            j--;
        }

        plants[j + 1] = temp;
    }
}

void printplants(const plant* plants, int count)
{
    int i;

    if (count == 0) {
        printf("No plants found.\n");
        return;
    }

    printf("\nSelected plants:\n");

    for (i = 0; i < count; i++) {
        printf("\nName: %s\n", plants[i].name);
        printf("Species: %s\n", plants[i].species);
        printf("Height: %.2f\n", plants[i].height);
    }
}