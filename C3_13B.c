#include <stdio.h>

int linear_search(const int *arr, int n, int target) {
    for (int i = 0; i < n; i++) {
        if (*(arr + i) == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    int n, target;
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

    printf("Enter element to search: ");
    fflush(stdout);
    scanf("%d", &target);

    int (*search_fp)(const int *, int, int) = linear_search;
    int index = search_fp(arr, n, target);

    if (index != -1) {
        printf("Element %d found at index %d (position %d).\n", target, index, index + 1);
    } else {
        printf("Element %d not found in the array.\n", target);
    }

    return 0;
}