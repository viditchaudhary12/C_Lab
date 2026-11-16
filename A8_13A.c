#include <stdio.h>

void update_pointer(int **p, int *new_address) {
    *p = new_address;
}

int main() {
    int a = 10, b = 20;
    int *ptr = &a;

    printf("Initial pointer ptr points to variable 'a' with value: %d (Address: %p)\n", *ptr, (void*)ptr);

    // Update pointer to point to 'b'
    update_pointer(&ptr, &b);

    printf("After update, pointer ptr points to variable 'b' with value: %d (Address: %p)\n", *ptr, (void*)ptr);

    return 0;
}