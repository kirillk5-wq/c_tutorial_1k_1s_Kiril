#include "app.h"

SetConsoleCP(65001);
SetConsoleOutputCP(65001);

int main() {
    char sentence[500];
    char longest[100] = "";
    char word[100];

    printf("Enter sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    int maxLength = 0;
    int length = 0, j = 0;

    for (int i = 0; ; i++) {
        if (sentence[i] != ' ' && sentence[i] != '\n' && sentence[i] != '\0') {
            word[j++] = sentence[i];
        }
        else {
            word[j] = '\0';
            length = strlen(word);

            if (length > maxLength) {
                maxLength = length;
                strcpy(longest, word);
            }

            j = 0;
            if (sentence[i] == '\0')
                break;
        }
    }

    printf("Longest word: %s\n", longest);
    printf("Word length: %d\n", maxLength);

    return 0;
}