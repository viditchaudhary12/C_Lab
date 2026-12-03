#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *arr3 = (int *)calloc(3, sizeof(int));
    if (arr3 == NULL) {
        printf("Initial calloc() failed.\n");
        return 1;
    }

    printf("Enter 3 integers:\n");
    fflush(stdout);
    for (int i = 0; i < 3; i++) {
        if (scanf("%d", arr3 + i) != 1) {
            printf("Invalid input.\n");
            free(arr3);
            arr3 = NULL;
            return 1;
        }
    }

    int *arr5 = (int *)calloc(5, sizeof(int));
    if (arr5 == NULL) {
        printf("Expanded calloc() failed.\n");
        free(arr3);
        arr3 = NULL;
        return 1;
    }

    for (int i = 0; i < 3; i++) {
        *(arr5 + i) = *(arr3 + i);
    }

    printf("Enter 2 additional integers:\n");
    fflush(stdout);
    for (int i = 3; i < 5; i++) {
        if (scanf("%d", arr5 + i) != 1) {
            printf("Invalid input.\n");
            free(arr3);
            arr3 = NULL;
            free(arr5);
            arr5 = NULL;
            return 1;
        }
    }

    printf("Expanded array (5 elements): ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", *(arr5 + i));
    }
    printf("\n");

    free(arr3);
    arr3 = NULL;
    free(arr5);
    arr5 = NULL;
    return 0;
}