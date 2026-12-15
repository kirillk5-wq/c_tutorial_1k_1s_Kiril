#include "app.h"
#include "funcs.h"

int main()
{
    FILE* file;
    char text[MAX_TEXT];
    char word[MAX_WORD];

    file = fopen("C:\\Users\\kiril\\Desktop\\txt.txt", "r");

    if (file == NULL)
    {
        printf("Failed to open file!\n");
        return 1;
    }

    fread(text, sizeof(char), MAX_TEXT - 1, file);
    text[MAX_TEXT - 1] = '\0';

    fclose(file);

    printf("Enter a word: ");
    scanf("%99s", word);

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");

    printf("\nSentences without the entered word:\n");

    removeSentences(text, word);

    printf("\n");

    return 0;
}