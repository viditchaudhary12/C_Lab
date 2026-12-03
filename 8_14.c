#include <stdio.h>
#include <stdlib.h>

int allocate_and_init(int **dptr, int n) {
    *dptr = (int *)malloc((size_t)n * sizeof(int));
    if (*dptr == NULL) {
        return 0;
    }
    for (int i = 0; i < n; i++) {
        *(*dptr + i) = (i + 1) * 10;
    }
    return 1;
}

int main(void) {
    int n;
    printf("Enter array size: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid size.\n");
        return 1;
    }

    int *arr = NULL;
    if (!allocate_and_init(&arr, n)) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Initialized array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");

    free(arr);
    arr = NULL;
    return 0;
}