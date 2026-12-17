#ifndef FUNCS_H
#define FUNCS_H

#define max_plants 100
#define max_length 81
#define line_size 256

typedef struct {
    char name[max_length];
    char species[max_length];
    double height;
} plant;

int readline(char* str, int size);

int readint(int* number);

int readdouble(double* number);

int validtext(const char* str);

int readplant(plant* p);

void selectplants(const plant* plants,
    int count,
    const char* species,
    plant* selected,
    int* selectedCount);

void sortplants(plant* plants, int count);

void printplants(const plant* plants, int count);

#endif