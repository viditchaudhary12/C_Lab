#include <stdio.h>

int ascending(int a, int b) {
    return a > b;
}

int descending(int a, int b) {
    return a < b;
}

void sort_array(int *arr, int n, int (*cmp)(int, int)) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (cmp(*(arr + j), *(arr + j + 1))) {
                int temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
            }
        }
    }
}

void print_array(const int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}

int main() {
    int n, choice;
    printf("Enter number of elements: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid size.\n");
        return 1;
    }

    int arr[n];
    printf("Enter %d elements:\n", n);
    fflush(stdout);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Choose order (1 for Ascending, 2 for Descending): ");
    fflush(stdout);
    scanf("%d", &choice);

    int (*cmp_fp)(int, int) = (choice == 2) ? descending : ascending;
    sort_array(arr, n, cmp_fp);

    printf("Sorted array: ");
    print_array(arr, n);

    return 0;
}