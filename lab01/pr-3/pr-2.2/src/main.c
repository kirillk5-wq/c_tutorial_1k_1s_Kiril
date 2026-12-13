#include "app.h"

int main()
{

    int matrix1x1[20] = { 1, -16.2, 38, 4, -5, 393, 7, 8, -2, 3.62, 99, 12, 4.9, 14, 32.2, 16, 4, 18, 5, 238 };

    int i, n, temp;

    n = 20;

    for (i = 0; i < n; i++)
    {
        int j;

		for (j = i + 1; j < n; ++j)
		
            if (matrix1x1[i] > matrix1x1[j])
			{
              temp = matrix1x1[i];
              matrix1x1[i] = matrix1x1[j];
              matrix1x1[j] = temp;
			}
        }
    }

    printf("%d\n");

    return 0;
}