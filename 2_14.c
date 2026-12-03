#include <stdio.h>
#include <stdlib.h>

long long calc_sum(const int *arr, int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += *(arr + i);
    }
    return sum;
}

int main(void) {
    int n;
    printf("Enter number of elements: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid array size.\n");
        return 1;
    }

    int *arr = (int *)malloc((size_t)n * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d integers:\n", n);
    fflush(stdout);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", arr + i) != 1) {
            printf("Invalid element input.\n");
            free(arr);
            arr = NULL;
            return 1;
        }
    }

    long long sum = calc_sum(arr, n);
    double avg = (double)sum / n;

    printf("Sum: %lld\n", sum);
    printf("Average: %.2f\n", avg);

    free(arr);
    arr = NULL;
    return 0;
}