#include "app.h"

int main(void)
{
    char str1[max_length];
    char str2[max_length];
    char result[27];

    printf("Enter first string: ");

    if (!readstring(str1)) {
        printf("String is too long!\n");
        return 1;
    }

    printf("Enter second string: ");

    if (!readstring(str2)) {
        printf("String is too long!\n");
        return 1;
    }

    findcommonletters(str1, str2, result);

    if (result[0] == '\0')
        printf("No common letters found.\n");
    else
        printf("Common letters: %s\n", result);

    return 0;
}