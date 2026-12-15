#include "app.h"
#include "funcs.h"

void removeSentences(const char* text, const char* word)
{
    char sentence[MAX_TEXT];
    char lowerSentence[MAX_TEXT];
    char lowerWord[MAX_WORD];

    int j = 0;

    int i;
    for (i = 0; word[i] != '\0'; i++)
        lowerWord[i] = tolower((unsigned char)word[i]);

    lowerWord[i] = '\0';

    for (int i = 0; ; i++)
    {
        if (text[i] == '.' || text[i] == '!' ||
            text[i] == '?' || text[i] == '\0')
        {
            sentence[j] = '\0';

            for (int k = 0; k <= j; k++)
                lowerSentence[k] =
                tolower((unsigned char)sentence[k]);

            if (strstr(lowerSentence, lowerWord) == NULL)
            {
                if (j > 0)
                    printf("%s%c ", sentence, text[i]);
            }

            j = 0;

            if (text[i] == '\0')
                break;
        }
        else
        {
            if (j < MAX_TEXT - 1)
                sentence[j++] = text[i];
        }
    }
}