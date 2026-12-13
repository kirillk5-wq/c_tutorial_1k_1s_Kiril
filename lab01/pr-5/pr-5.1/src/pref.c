#include "app.h"
#include "pref.h"

int Pref(const char str1[], const char str2[], int n)
{
    for (int i = 0; i < n; i++)
    {
        char a = tolower((unsigned char)str1[i]);
        char b = tolower((unsigned char)str2[i]);

        if (a != b)
            return 0;

        if (str1[i] == '\0' || str2[i] == '\0')
            return str1[i] == str2[i];
    }

    return 1;
}