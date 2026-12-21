#include <stdio.h>
#include <limits.h>
#include <float.h>

int main(void) {
    printf("%-12s %-6s %s\n", "Type", "Bytes", "Range");
    printf("%-12s %-6zu %d to %d\n", "char", sizeof(char), CHAR_MIN, CHAR_MAX);
    printf("%-12s %-6zu %d to %d\n", "short", sizeof(short), SHRT_MIN, SHRT_MAX);
    printf("%-12s %-6zu %d to %d\n", "int", sizeof(int), INT_MIN, INT_MAX);
    printf("%-12s %-6zu 0 to %u\n", "unsigned", sizeof(unsigned), UINT_MAX);
    printf("%-12s %-6zu %lld to %lld\n", "long long", sizeof(long long), LLONG_MIN, LLONG_MAX);
    printf("%-12s %-6zu %e to %e\n", "float", sizeof(float), FLT_MIN, FLT_MAX);
    printf("%-12s %-6zu %e to %e\n", "double", sizeof(double), DBL_MIN, DBL_MAX);
    return 0;
}
