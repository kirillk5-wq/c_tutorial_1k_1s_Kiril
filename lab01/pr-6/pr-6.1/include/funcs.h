#ifndef FUNCS_H
#define FUNCS_H

#include "app.h"

#ifdef __linux__
int stricmp(char const* s1, char const* s2);
#endif

typedef struct Student
{
    char name[50];
    char student_id[128];
    int age;
    float avg_score;
    int group_id;
    char gender;
} STUDENT, * PSTUDENT;

void print_student(const STUDENT* student);

void print_students(const STUDENT students[], int size);

int student_compare_ascending(const void* a, const void* b);

int student_compare_descending(const void* a, const void* b);

#endif