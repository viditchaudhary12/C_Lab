#include <stdio.h>

int main() {
    int num;

    printf("Enter an integer value: ");
    scanf("%d", &num);

    int *ptr = &num;

    printf("Original value: %d\n", *ptr);

    
    *ptr += 10;

    printf("Modified value (increased by 10): %d\n", num);

    return 0;
}