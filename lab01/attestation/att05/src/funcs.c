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

int readplantfile(FILE* file, plant* p)
{
    char line[line_size];

    char* name;
    char* species;
    char* height;

    char* separator1;
    char* separator2;
    char* end;

    double value;
    int ch;

    if (fgets(line, sizeof(line), file) == NULL)
        return 0;

    if (strchr(line, '\n') == NULL && !feof(file)) {
        ch = fgetc(file);

        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF)
                ch = fgetc(file);

            return -1;
        }
    }

    line[strcspn(line, "\r\n")] = '\0';

    separator1 = strchr(line, ';');

    if (separator1 == NULL)
        return -1;

    separator2 = strchr(separator1 + 1, ';');

    if (separator2 == NULL)
        return -1;

    if (strchr(separator2 + 1, ';') != NULL)
        return -1;

    *separator1 = '\0';
    *separator2 = '\0';

    name = line;
    species = separator1 + 1;
    height = separator2 + 1;

    if (strlen(name) > 80 || strlen(species) > 80)
        return -1;

    if (!validtext(name) || !validtext(species))
        return -1;

    value = strtod(height, &end);

    while (*end == ' ' || *end == '\t' ||
        *end == '\n' || *end == '\r')
        end++;

    if (height == end || *end != '\0' || !isfinite(value))
        return -1;

    if (value < 0)
        return -1;

    strcpy(p->name, name);
    strcpy(p->species, species);

    p->height = value;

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

int processfiles(const char* species)
{
    FILE* input;
    FILE* output;

    plant plants[max_plants];
    plant selected[max_plants];
    plant temp;

    int count = 0;
    int selectedCount = 0;
    int status;
    int lineNumber = 0;
    int i;

    input = fopen("C:\\Users\\kiril\\Desktop\\input.txt", "r");

    if (input == NULL) {
        printf("Error opening input.txt!\n");
        return 0;
    }

    while (1) {
        status = readplantfile(input, &temp);

        if (status == 0)
            break;

        lineNumber++;

        if (status == -1) {
            printf("Invalid record at line %d. Skipped.\n",
                lineNumber);
            continue;
        }

        if (count >= max_plants) {
            printf("Maximum number of records exceeded. "
                "Record at line %d skipped.\n", lineNumber);
            continue;
        }

        plants[count] = temp;
        count++;
    }

    if (ferror(input)) {
        printf("Error reading input.txt!\n");
        fclose(input);
        return 0;
    }

    if (fclose(input) != 0) {
        printf("Error closing input.txt!\n");
        return 0;
    }

    selectplants(plants, count, species,
        selected, &selectedCount);

    sortplants(selected, selectedCount);

    output = fopen("C:\\Users\\kiril\\Desktop\\output.txt", "w");

    if (output == NULL) {
        printf("Error opening output.txt!\n");
        return 0;
    }

    for (i = 0; i < selectedCount; i++) {
        if (fprintf(output, "%s;%s;%.6f\n",
            selected[i].name,
            selected[i].species,
            selected[i].height) < 0) {
            printf("Error writing output.txt!\n");
            fclose(output);
            return 0;
        }
    }

    if (fprintf(output, "%d\n", selectedCount) < 0) {
        printf("Error writing result count!\n");
        fclose(output);
        return 0;
    }

    if (fclose(output) != 0) {
        printf("Error closing output.txt!\n");
        return 0;
    }

    if (selectedCount == 0)
        printf("No matching plants found.\n");
    else
        printf("Found %d matching plants.\n", selectedCount);

    printf("Results saved to output.txt.\n");

    return 1;
}