#include <stdio.h>

long long calc_square(int n) {
    return (long long)n * n;
}

long long calc_cube(int n) {
    return (long long)n * n * n;
}

long long calc_factorial(int n) {
    if (n < 0) {
        return -1;
    }
    long long fact = 1;
    for (int i = 2; i <= n; i++) {
        fact *= i;
    }
    return fact;
}

int main() {
    long long (*ops[3])(int) = {calc_square, calc_cube, calc_factorial};
    int num;

    printf("Enter an integer: ");
    fflush(stdout);
    if (scanf("%d", &num) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    printf("Square: %lld\n", ops[0](num));
    printf("Cube: %lld\n", ops[1](num));

    long long fact = ops[2](num);
    if (fact < 0) {
        printf("Factorial: Undefined for negative numbers.\n");
    } else {
        printf("Factorial: %lld\n", fact);
    }

    return 0;
}