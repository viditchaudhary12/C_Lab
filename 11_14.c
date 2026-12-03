#include <stdio.h>
#include <stdlib.h>

void free_matrix(int ***mat_ptr, int rows) {
    if (mat_ptr == NULL || *mat_ptr == NULL) {
        return;
    }
    for (int i = 0; i < rows; i++) {
        free(*(*mat_ptr + i));
        *(*mat_ptr + i) = NULL;
    }
    free(*mat_ptr);
    *mat_ptr = NULL;
}

int main(void) {
    int rows, cols;
    printf("Enter number of rows and columns: ");
    fflush(stdout);
    if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0) {
        printf("Invalid matrix dimensions.\n");
        return 1;
    }

    int **mat = (int **)malloc((size_t)rows * sizeof(int *));
    if (mat == NULL) {
        printf("Row pointer allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < rows; i++) {
        *(mat + i) = NULL;
    }

    for (int i = 0; i < rows; i++) {
        *(mat + i) = (int *)malloc((size_t)cols * sizeof(int));
        if (*(mat + i) == NULL) {
            printf("Column allocation failed for row %d.\n", i);
            free_matrix(&mat, rows);
            return 1;
        }
    }

    printf("Enter %d elements:\n", rows * cols);
    fflush(stdout);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", *(mat + i) + j) != 1) {
                printf("Invalid element input.\n");
                free_matrix(&mat, rows);
                return 1;
            }
        }
    }

    printf("\nMatrix (%dx%d):\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", *(*(mat + i) + j));
        }
        printf("\n");
    }

    free_matrix(&mat, rows);
    return 0;
}