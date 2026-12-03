#include <stdio.h>
#include <stdlib.h>

void display_array(const int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}

int main(void) {
    int n;
    printf("Enter number of elements: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid array size.\n");
        return 1;
    }

    int *arr = (int *)calloc((size_t)n, sizeof(int));
    if (arr == NULL) {
        printf("calloc() failed.\n");
        return 1;
    }

    printf("Initially stored values (calloc): ");
    display_array(arr, n);
    printf("Effect: calloc() allocates contiguous memory for %d elements and initializes every byte to 0, preventing garbage values.\n", n);

    free(arr);
    arr = NULL;
    return 0;
}