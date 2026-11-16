#include <stdio.h>

int main() {
    int arr[5] = {10, 20, 30, 40, 50};
    int *p = arr;

    printf("Initial pointer p points to address %p with value %d\n", (void*)p, *p);

    // p++
    p++;
    printf("After p++: address = %p, value = %d\n", (void*)p, *p);

    // p--
    p--;
    printf("After p--: address = %p, value = %d\n", (void*)p, *p);

    // p + 2
    printf("Pointer p + 2: address = %p, value = %d\n", (void*)(p + 2), *(p + 2));

    // p - 1 (Note: applying relative to current p, or absolute demonstration)
    p = p + 2;
    printf("Moved p to index 2 (address %p, value %d)\n", (void*)p, *p);
    p--;
    printf("After p - 1: address = %p, value = %d\n", (void*)p, *p);

    printf("\nExplanation: Pointer scaling ensures that arithmetic operations like p++ advance the pointer by sizeof(datatype) bytes (e.g., 4 bytes for int), allowing seamless traversal through arrays.\n");

    return 0;
}