#include "app.h"

#define FILE_NAME "clients.dat"

void addClient() {
    Client client;

    FILE* file = fopen(FILE_NAME, "ab");

    if (file == NULL) {
        printf("Failed to open file!\n");
        return;
    }

    printf("\nEnter client's name: ");
    getchar();
    fgets(client.name, NAME_SIZE, stdin);
    client.name[strcspn(client.name, "\n")] = '\0';

    printf("Enter phone number: ");
    fgets(client.phone, PHONE_SIZE, stdin);
    client.phone[strcspn(client.phone, "\n")] = '\0';

    printf("Enter visit date: ");
    fgets(client.date, DATE_SIZE, stdin);
    client.date[strcspn(client.date, "\n")] = '\0';

    printf("Enter number of products: ");
    scanf("%d", &client.productCount);

    if (client.productCount < 0 ||
        client.productCount > MAX_PRODUCTS) {
        printf("Invalid number of products!\n");
        fclose(file);
        return;
    }

    for (int i = 0; i < client.productCount; i++) {
        printf("\nProduct name %d: ", i + 1);
        getchar();
        fgets(client.products[i], PRODUCT_SIZE, stdin);
        client.products[i][strcspn(client.products[i], "\n")] = '\0';

        printf("Price of product: ");
        scanf("%lf", &client.prices[i]);
    }

    fwrite(&client, sizeof(Client), 1, file);

    fclose(file);

    printf("\nClient added successfully!\n");
}

void showExpensiveClients() {
    Client client;

    FILE* file = fopen(FILE_NAME, "rb");

    if (file == NULL) {
        printf("Client base is empty!\n");
        return;
    }

    int found = 0;

    printf("\nClients with purchases of over 1000 dollars:\n");

    while (fread(&client, sizeof(Client), 1, file)) {
        double total = 0;

        for (int i = 0; i < client.productCount; i++) {
            total += client.prices[i];
        }

        if (total > 1000) {
            printf("\nName: %s\n", client.name);
            printf("Phone: %s\n", client.phone);
            printf("Date: %s\n", client.date);
            printf("Total amount: %.2lf $\n", total);

            found = 1;
        }
    }

    if (!found) {
        printf("No such clients found.\n");
    }

    fclose(file);
}

void showFrequentClients() {
    Client client;

    FILE* file = fopen(FILE_NAME, "rb");

    if (file == NULL) {
        printf("Client base is empty!\n");
        return;
    }

    int capacity = 10;
    int count = 0;

    Client* clients = malloc(capacity * sizeof(Client));
    int* visits = malloc(capacity * sizeof(int));

    if (clients == NULL || visits == NULL) {
        printf("Error allocating memory!\n");
        free(clients);
        free(visits);
        fclose(file);
        return;
    }

    while (fread(&client, sizeof(Client), 1, file) == 1) {

        int found = 0;

        for (int i = 0; i < count; i++) {
            if (strcmp(clients[i].phone, client.phone) == 0) {
                visits[i]++;
                found = 1;
                break;
            }
        }

        if (!found) {

            if (count == capacity) {
                capacity *= 2;

                Client* tempClients = realloc(
                    clients, capacity * sizeof(Client));

                if (tempClients == NULL) {
                    printf("Memory fail!\n");
                    free(clients);
                    free(visits);
                    fclose(file);
                    return;
                }

                clients = tempClients;

                int* tempVisits = realloc(
                    visits, capacity * sizeof(int));

                if (tempVisits == NULL) {
                    printf("Memory fail!\n");
                    free(clients);
                    free(visits);
                    fclose(file);
                    return;
                }

                visits = tempVisits;
            }

            clients[count] = client;
            visits[count] = 1;
            count++;
        }
    }

    fclose(file);

    if (count == 0) {
        printf("Client base is empty!\n");
        free(clients);
        free(visits);
        return;
    }

    int maxVisits = 0;

    for (int i = 0; i < count; i++) {
        if (visits[i] > maxVisits) {
            maxVisits = visits[i];
        }
    }

    printf("\nMost frequent customer(s):\n");

    for (int i = 0; i < count; i++) {
        if (visits[i] == maxVisits) {
            printf("\nName: %s\n", clients[i].name);
            printf("Phone: %s\n", clients[i].phone);
            printf("Number of visits: %d\n", visits[i]);
        }
    }

    free(clients);
    free(visits);
}
