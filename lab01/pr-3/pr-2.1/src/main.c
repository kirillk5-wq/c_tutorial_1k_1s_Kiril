#include "app.h"



int main()
{
	int sum1 = 0;
	int sum2 = 0;

    int matrix5x5[5][5] = {
        {-1, 0, 4, 0, 5},
        {0, 5, -2, 6, 1},
        {3, -1, 0, 4, 0},
        {5, -2, 6, 1, 3},
        {-1, 0, 4, 0, 5}
    };


    int i;

    for (i = 1; i < 5; i++)
    {
        int j;

        for (j = 0; j < i; ++j)
        {
			if (matrix5x5[i][j] < 0)
			{
                sum1 += matrix5x5[i][j];
			}
        }
    }

    int j;

    for (j = 1; j < 5; j++)
    {
        int i;

        for (i = 0; i < j; ++i)
        {
            if (matrix5x5[i][j] < 0)
            {
                sum2 += matrix5x5[i][j];
            }
        }
    }

    printf("Sum of negative elements below main diagonal: %d\n", sum1);
    printf("\nSum of negative elements above main diagonal: %d\n", sum2);

    return 0;
}