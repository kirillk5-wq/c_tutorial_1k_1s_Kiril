#include "app.h"

int main(void)
{
    char species[max_length];

    printf("Enter species to search: ");

    if (!readline(species, max_length)) {
        printf("Species name is too long!\n");
        return 1;
    }

    if (!validtext(species)) {
        printf("Invalid species!\n");
        return 1;
    }

    if (!processfiles(species))
        return 1;

    return 0;
}