#include <stdio.h>

int main() {
    int x = 100;
    int *p = &x;
    int **pp = &p;

    printf("Value of x using x: %d\n", x);
    printf("Value of x using *p: %d\n", *p);
    printf("Value of x using **pp: %d\n", **pp);

    printf("\nAddresses:\n");
    printf("Address of x (&x): %p\n", (void*)&x);
    printf("Value of p (Address stored in p): %p\n", (void*)p);
    printf("Address of p (&p): %p\n", (void*)&p);
    printf("Value of pp (Address stored in pp): %p\n", (void*)pp);

    return 0;
}