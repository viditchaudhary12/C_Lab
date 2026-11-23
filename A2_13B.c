#include <stdio.h>

int main() {
    int rows, cols;
    printf("Enter number of rows and columns: ");
    fflush(stdout);
    if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0) {
        printf("Invalid matrix dimensions.\n");
        return 1;
    }

    int mat[rows][cols];
    printf("Enter %d elements:\n", rows * cols);
    fflush(stdout);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", (*(mat + i) + j));
        }
    }

    printf("\nRow Sums:\n");
    for (int i = 0; i < rows; i++) {
        int row_sum = 0;
        for (int j = 0; j < cols; j++) {
            row_sum += *(*(mat + i) + j);
        }
        printf("Row %d sum: %d\n", i + 1, row_sum);
    }

    printf("\nColumn Sums:\n");
    for (int j = 0; j < cols; j++) {
        int col_sum = 0;
        for (int i = 0; i < rows; i++) {
            col_sum += *(*(mat + i) + j);
        }
        printf("Column %d sum: %d\n", j + 1, col_sum);
    }

    return 0;
}