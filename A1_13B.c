#include <stdio.h>

int main() {
    int n;
    printf("Enter number of elements: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid array size.\n");
        return 1;
    }

    int arr[n];
    printf("Enter %d integers:\n", n);
    fflush(stdout);
    for (int i = 0; i < n; i++) {
        scanf("%d", arr + i);
    }

    int *ptr = arr;
    int largest = *ptr;
    int smallest = *ptr;

    for (int i = 1; i < n; i++) {
        int val = *(ptr + i);
        if (val > largest) {
            largest = val;
        }
        if (val < smallest) {
            smallest = val;
        }
    }

    printf("Largest element: %d\n", largest);
    printf("Smallest element: %d\n", smallest);

    return 0;
}