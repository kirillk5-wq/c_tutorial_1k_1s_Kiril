#include "app.h"
#include "funcs.h"

int main()
{
    STUDENT students[] = {
        { "Kiril Korolov", "22610512", 17, 66.5, 105, 'M' },
        { "Danylo Ilnytskiy", "22610509", 18, 72.3, 105, 'M' },
        { "Maksym Zebnitskiy", "22610508", 17, 82.1, 105, 'M' },
        { "Andriy Merinov", "22610513", 17, 69.5, 105, 'M' },
        { "Bohdan Resler", "22610517", 18, 96.0, 105, 'M' },
        { "Nazar Rybka", "22610518", 18, 88.5, 105, 'M' },
    };

    int size = sizeof(students) / sizeof(students[0]);

    printf("Original list:\n");
    print_students(students, size);

    qsort(students, size, sizeof(STUDENT),
        student_compare_ascending);

    printf("\n=================================\n");
    printf("Sorted by ascending average score:\n");
    print_students(students, size);

    qsort(students, size, sizeof(STUDENT),
        student_compare_descending);

    printf("\n==================================\n");
    printf("Sorted by descending average score:\n");
    print_students(students, size);

    return 0;
}
