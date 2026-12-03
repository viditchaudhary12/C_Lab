#include <stdio.h>
#include <stdlib.h>

int *create_array(int n) {
    int *arr = (int *)malloc((size_t)n * sizeof(int));
    if (arr == NULL) {
        return NULL;
    }
    printf("Enter %d integers:\n", n);
    fflush(stdout);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", arr + i) != 1) {
            free(arr);
            return NULL;
        }
    }
    return arr;
}

int main(void) {
    int n;
    printf("Enter array size: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid size.\n");
        return 1;
    }

    int *arr = create_array(n);
    if (arr == NULL) {
        printf("Allocation or input failed.\n");
        return 1;
    }

    printf("Returned array elements: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");

    free(arr);
    arr = NULL;
    return 0;
}