#include <stdio.h>

int main(void) {
    int n = 255;
    double pi = 3.14159265;
    char ch = 'C';

    printf("Decimal     : %d\n", n);
    printf("Octal       : %o\n", n);
    printf("Hex (lower) : %x\n", n);
    printf("Hex (upper) : %#X\n", n);
    printf("Char & code : %c = %d\n", ch, ch);
    printf("Right align : [%6d]\n", n);
    printf("Left align  : [%-6d]\n", n);
    printf("Zero pad    : [%06d]\n", n);
    printf("Default     : %f\n", pi);
    printf("2 decimals  : %.2f\n", pi);
    printf("Width+prec  : [%10.3f]\n", pi);
    printf("Scientific  : %e\n", pi * 1e6);
    printf("Percent sign: 100%%\n");
    return 0;
}
