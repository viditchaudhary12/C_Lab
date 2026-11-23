#include <stdio.h>

int add(int a, int b) {
    return a + b;
}

int main() {
    int (*fp)(int, int) = add;
    int x, y;

    printf("Enter two integers: ");
    fflush(stdout);
    if (scanf("%d %d", &x, &y) != 2) {
        printf("Invalid input.\n");
        return 1;
    }

    printf("Sum using function pointer: %d\n", fp(x, y));
    return 0;
}