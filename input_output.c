#include <stdio.h>

int main(void) {
    char name[30];
    int age;
    double cgpa;

    printf("Enter name, age and CGPA: ");
    if (scanf("%29s %d %lf", name, &age, &cgpa) != 3) {
        printf("Invalid input\n");
        return 1;
    }
    printf("\n--- Student Details ---\n");
    printf("Name : %s\n", name);
    printf("Age  : %d\n", age);
    printf("CGPA : %.2f\n", cgpa);
    return 0;
}
