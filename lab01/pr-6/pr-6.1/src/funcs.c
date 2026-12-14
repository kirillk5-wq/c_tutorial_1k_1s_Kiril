#include "funcs.h"

void print_student(const STUDENT* student)
{
    printf("Name: %s\n", student->name);
    printf("Student ID: %s\n", student->student_id);
    printf("Age: %d\n", student->age);
    printf("Average Score: %.2f\n", student->avg_score);
    printf("Group ID: %d\n", student->group_id);
    printf("Gender: %c\n", student->gender);
}

void print_students(const STUDENT students[], int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("\nStudent #%d:\n", i + 1);
        print_student(&students[i]);
    }
}

int student_compare_ascending(const void* a, const void* b)
{
    const STUDENT* s1 = (const STUDENT*)a;
    const STUDENT* s2 = (const STUDENT*)b;

    if (s1->avg_score > s2->avg_score)
        return 1;

    if (s1->avg_score < s2->avg_score)
        return -1;

    return 0;
}

int student_compare_descending(const void* a, const void* b)
{
    const STUDENT* s1 = (const STUDENT*)a;
    const STUDENT* s2 = (const STUDENT*)b;

    if (s1->avg_score > s2->avg_score)
        return -1;

    if (s1->avg_score < s2->avg_score)
        return 1;

    return 0;
}
