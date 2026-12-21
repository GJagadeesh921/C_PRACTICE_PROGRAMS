#include <stdio.h>

int main(void) {
    int a = 7, b = 2;
    printf("a / b            = %d\n", a / b);
    printf("a %% b            = %d\n", a % b);
    printf("(double)a / b    = %.2f\n", (double)a / b);
    printf("a / (double)b    = %.2f\n", a / (double)b);
    printf("(double)(a / b)  = %.2f\n", (double)(a / b));

    double d = 9.99;
    int t = (int)d;                 /* fractional part is dropped */
    printf("(int)9.99        = %d\n", t);

    char c = 'A';
    int sum = c + 1;                /* char promoted to int */
    printf("'A' + 1          = %d -> '%c'\n", sum, sum);

    printf("-7 / 2           = %d\n", -7 / 2);
    printf("-7 %% 2           = %d\n", -7 % 2);
    return 0;
}
