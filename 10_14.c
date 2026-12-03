#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int initial_n, extra_n;

    printf("Enter initial array size: ");
    fflush(stdout);
    if (scanf("%d", &initial_n) != 1 || initial_n <= 0) {
        printf("Invalid initial size.\n");
        return 1;
    }

    int *arr = (int *)malloc((size_t)initial_n * sizeof(int));
    if (arr == NULL) {
        printf("malloc() failed.\n");
        return 1;
    }

    printf("Enter %d integers:\n", initial_n);
    fflush(stdout);
    for (int i = 0; i < initial_n; i++) {
        if (scanf("%d", arr + i) != 1) {
            printf("Invalid input.\n");
            free(arr);
            arr = NULL;
            return 1;
        }
    }

    printf("Enter how many additional elements to add: ");
    fflush(stdout);
    if (scanf("%d", &extra_n) != 1 || extra_n < 0) {
        printf("Invalid additional count.\n");
        free(arr);
        arr = NULL;
        return 1;
    }

    int total_n = initial_n + extra_n;
    int *resized = (int *)realloc(arr, (size_t)total_n * sizeof(int));
    if (resized == NULL) {
        printf("realloc() failed.\n");
        free(arr);
        arr = NULL;
        return 1;
    }
    arr = resized;

    if (extra_n > 0) {
        printf("Enter %d additional integers:\n", extra_n);
        fflush(stdout);
        for (int i = initial_n; i < total_n; i++) {
            if (scanf("%d", arr + i) != 1) {
                printf("Invalid input.\n");
                free(arr);
                arr = NULL;
                return 1;
            }
        }
    }

    printf("Complete array (%d elements): ", total_n);
    for (int i = 0; i < total_n; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");

    free(arr);
    arr = NULL;
    return 0;
}