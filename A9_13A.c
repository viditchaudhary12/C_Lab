#include <stdio.h>

int main() {
    int x = 25;
    int *p = &x;
    int **q = &p;

    printf("Initial values:\n");
    printf("x = %d, *p = %d, **q = %d\n", x, *p, **q);

    *p = 40;
    printf("\nAfter *p = 40:\n");
    printf("x = %d (x gets modified directly through single pointer)\n", x);

    **q = 75;
    printf("\nAfter **q = 75:\n");
    printf("x = %d (x gets modified through pointer-to-pointer)\n", x);

    return 0;
}