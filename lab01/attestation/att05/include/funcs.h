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

int validtext(const char* str);

int readplantfile(FILE* file, plant* p);

void selectplants(const plant* plants,
    int count,
    const char* species,
    plant* selected,
    int* selectedCount);

void sortplants(plant* plants, int count);

int processfiles(const char* species);

#endif