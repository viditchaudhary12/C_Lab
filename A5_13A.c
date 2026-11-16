#include <stdio.h>

void remove_duplicates(int *arr, int n, int *result, int *new_size) {
    *new_size = 0;
    for (int i = 0; i < n; i++) {
        int is_duplicate = 0;
        for (int j = 0; j < *new_size; j++) {
            if (*(arr + i) == *(result + j)) {
                is_duplicate = 1;
                break;
            }
        }
        if (!is_duplicate) {
            *(result + (*new_size)) = *(arr + i);
            (*new_size)++;
        }
    }
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n], result[n];
    int new_size = 0;

    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    remove_duplicates(arr, n, result, &new_size);

    printf("\nOriginal Array: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);

    printf("\nArray after removing duplicates: ");
    for (int i = 0; i < new_size; i++) printf("%d ", result[i]);
    printf("\nNew Size: %d\n", new_size);

    return 0;
}