#include "app.h"

int main(void)
{
    plant plants[max_plants];
    plant selected[max_plants];

    char species[max_length];

    int n;
    int i;
    int selectedCount;

    printf("Enter number of plants (1-100): ");

    if (!readint(&n) || n < 1 || n > max_plants) {
        printf("Invalid number!\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("\nPlant %d:\n", i + 1);

        if (!readplant(&plants[i])) {
            printf("Invalid plant data!\n");
            return 1;
        }
    }

    printf("\nEnter species to search: ");

    if (!readline(species, max_length)) {
        printf("Species name is too long!\n");
        return 1;
    }

    if (!validtext(species)) {
        printf("Invalid species!\n");
        return 1;
    }

    selectplants(plants, n, species,
        selected, &selectedCount);

    sortplants(selected, selectedCount);

    printplants(selected, selectedCount);

    return 0;
}