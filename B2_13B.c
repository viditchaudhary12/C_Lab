#include <stdio.h>

void string_copy(char *dest, const char *src) {
    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
}

int main() {
    char src[200], dest[200];
    printf("Enter source string: ");
    fflush(stdout);
    if (scanf(" %199[^\n]", src) != 1) {
        src[0] = '\0';
    }

    string_copy(dest, src);

    printf("Source string: %s\n", src);
    printf("Copied string: %s\n", dest);
    return 0;
}