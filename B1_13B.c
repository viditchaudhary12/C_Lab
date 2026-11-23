#include <stdio.h>

int string_length(const char *str) {
    const char *ptr = str;
    while (*ptr != '\0') {
        ptr++;
    }
    return (int)(ptr - str);
}

int main() {
    char str[200];
    printf("Enter a string: ");
    fflush(stdout);
    if (scanf(" %199[^\n]", str) != 1) {
        str[0] = '\0';
    }

    printf("Length of string: %d\n", string_length(str));
    return 0;
}