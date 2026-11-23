#include <stdio.h>

int string_compare(const char *s1, const char *s2) {
    while (*s1 != '\0' && *s2 != '\0') {
        if (*s1 != *s2) {
            return (unsigned char)(*s1) - (unsigned char)(*s2);
        }
        s1++;
        s2++;
    }
    return (unsigned char)(*s1) - (unsigned char)(*s2);
}

int main() {
    char s1[200], s2[200];
    printf("Enter first string: ");
    fflush(stdout);
    if (scanf(" %199[^\n]", s1) != 1) {
        s1[0] = '\0';
    }

    printf("Enter second string: ");
    fflush(stdout);
    if (scanf(" %199[^\n]", s2) != 1) {
        s2[0] = '\0';
    }

    int diff = string_compare(s1, s2);
    if (diff == 0) {
        printf("Strings are equal (difference = 0).\n");
    } else if (diff < 0) {
        printf("First string is smaller than second string (difference = %d).\n", diff);
    } else {
        printf("First string is greater than second string (difference = %d).\n", diff);
    }

    return 0;
}