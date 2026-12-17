#include "app.h"

int readstring(char* str)
{
    size_t len;
    int ch;

    if (fgets(str, max_length, stdin) == NULL)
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

void findcommonletters(const char* str1,
    const char* str2,
    char* result)
{
    int letters1[26] = { 0 };
    int letters2[26] = { 0 };

    int i;
    int index;
    int k = 0;

    for (i = 0; str1[i] != '\0'; i++) {
        if (str1[i] >= 'A' && str1[i] <= 'Z') {
            index = str1[i] - 'A';
            letters1[index] = 1;
        }
        else if (str1[i] >= 'a' && str1[i] <= 'z') {
            index = str1[i] - 'a';
            letters1[index] = 1;
        }
    }

    for (i = 0; str2[i] != '\0'; i++) {
        if (str2[i] >= 'A' && str2[i] <= 'Z') {
            index = str2[i] - 'A';
            letters2[index] = 1;
        }
        else if (str2[i] >= 'a' && str2[i] <= 'z') {
            index = str2[i] - 'a';
            letters2[index] = 1;
        }
    }

    for (i = 0; i < 26; i++) {
        if (letters1[i] && letters2[i]) {
            result[k] = 'a' + i;
            k++;
        }
    }

    result[k] = '\0';
}