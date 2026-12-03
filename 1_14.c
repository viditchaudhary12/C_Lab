#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *ptr = (int *)malloc(sizeof(int));
    if (ptr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter an integer: ");
    fflush(stdout);
    if (scanf("%d", ptr) != 1) {
        printf("Invalid input.\n");
        free(ptr);
        ptr = NULL;
        return 1;
    }

    printf("Stored value: %d\n", *ptr);

    free(ptr);
    ptr = NULL;
    return 0;
}