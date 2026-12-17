#ifndef FUNCS_H
#define FUNCS_H

#define max_size 100
#define line_size 256

int readint(int* number);

void mergearrays(const int* a, int n1,
    const int* b, int n2,
    int* result);

void printarray(const int* arr, int n);

int issorted(const int* arr, int n);

#endif