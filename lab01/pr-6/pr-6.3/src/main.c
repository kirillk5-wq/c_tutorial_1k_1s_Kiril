#include "app.h"

int main() {
    int choice;

    do {
        printf("\n========== Client Base ==========\n");
        printf("1. Add New Client\n");
        printf("2. Clients with Purchases of Over 1000$\n");
        printf("3. Most Frequent Customer(s)\n");
        printf("0. Exit\n");
        printf("Your Choice: ");

        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addClient();
            break;

        case 2:
            showExpensiveClients();
            break;

        case 3:
            showFrequentClients();
            break;

        case 0:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 0);

    return 0;
}
