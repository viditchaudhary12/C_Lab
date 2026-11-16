#include <stdio.h>

void count_elements(int rows, int cols, int matrix[rows][cols], int *positive, int *negative, int *zero, int *even) {
    *positive = 0;
    *negative = 0;
    *zero = 0;
    *even = 0;

    int *ptr = (int *)matrix;
    int total_elements = rows * cols;

    for (int i = 0; i < total_elements; i++) {
        int val = *(ptr + i);
        if (val > 0) (*positive)++;
        else if (val < 0) (*negative)++;
        else (*zero)++;

        if (val % 2 == 0) (*even)++;
    }
}

int main() {
    int rows, cols;
    printf("Enter rows and columns: ");
    scanf("%d %d", &rows, &cols);

    int matrix[rows][cols];
    printf("Enter matrix elements:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    int pos = 0, neg = 0, zer = 0, evn = 0;
    count_elements(rows, cols, matrix, &pos, &neg, &zer, &evn);

    printf("\nMatrix Analysis Results:\n");
    printf("Positive elements: %d\n", pos);
    printf("Negative elements: %d\n", neg);
    printf("Zero elements: %d\n", zer);
    printf("Even elements: %d\n", evn);

    return 0;
}