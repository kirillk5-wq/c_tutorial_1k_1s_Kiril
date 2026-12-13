#include "app.h"
#include "pref.h"

int main()
{
    char str1[100], str2[100];
    int n;

    printf("Enter first string: ");
    scanf("%99s", str1);

    printf("Enter second string: ");
    scanf("%99s", str2);

    printf("Enter prefix length: ");
    scanf("%d", &n);

    if (n < 0)
    {
        printf("Invalid length!\n");

        return 1;
    }

    if (Pref(str1, str2, n))
    {
        printf("Prefixes are equal.\n");
    }

    else
    {
       printf("Prefixes are different.\n");
    }

    return 0;
}