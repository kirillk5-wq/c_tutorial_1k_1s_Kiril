#ifndef FUNCS_H
#define FUNCS_H

#define NAME_SIZE 100
#define PHONE_SIZE 20
#define DATE_SIZE 20
#define MAX_PRODUCTS 20
#define PRODUCT_SIZE 50

typedef struct {
    char name[NAME_SIZE];
    char phone[PHONE_SIZE];
    char date[DATE_SIZE];

    int productCount;

    char products[MAX_PRODUCTS][PRODUCT_SIZE];
    double prices[MAX_PRODUCTS];
} Client;

void addClient();
void showExpensiveClients();
void showFrequentClients();

#endif
