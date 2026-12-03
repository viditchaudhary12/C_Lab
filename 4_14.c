#include <stdio.h>
#include <stdlib.h>

void find_min_max(const int *arr, int n, int *smallest, int *largest) {
    *smallest = *arr;
    *largest = *arr;
    for (int i = 1; i < n; i++) {
        int val = *(arr + i);
        if (val > *largest) *largest = val;
        if (val < *smallest) *smallest = val;
    }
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

    printf("Enter %d integers:\n", n);
    fflush(stdout);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", arr + i) != 1) {
            printf("Invalid input.\n");
            free(arr);
            arr = NULL;
            return 1;
        }
    }

    int smallest, largest;
    find_min_max(arr, n, &smallest, &largest);

    printf("Largest element: %d\n", largest);
    printf("Smallest element: %d\n", smallest);

    free(arr);
    arr = NULL;
    return 0;
}