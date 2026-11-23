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
    int trans[cols][rows];
    int (*pMat)[cols] = mat;
    int (*pTrans)[rows] = trans;

    printf("Enter %d elements:\n", rows * cols);
    fflush(stdout);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &(*(pMat + i))[j]);
        }
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            (*(pTrans + j))[i] = (*(pMat + i))[j];
        }
    }

    printf("\nTranspose Matrix (%dx%d):\n", cols, rows);
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            printf("%d ", (*(pTrans + i))[j]);
        }
        printf("\n");
    }

    return 0;
}