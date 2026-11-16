#include <stdio.h>

int main() {
    int var = 25;
    int *ptr = &var;

    printf("Value of variable (var): %d\n", var);
    printf("Address of variable (&var): %p\n", (void*)&var);
    printf("Value stored in pointer (ptr): %p\n", (void*)ptr);
    printf("Dereferenced value (*ptr): %d\n", *ptr);

    return 0;
}