#include <stdio.h>

int ptr_strlen(const char *s) {
    const char *p = s;
    while (*p != '\0') {
        p++;
    }
    return (int)(p - s);
}

void ptr_strcpy(char *dst, const char *src) {
    while (*src != '\0') {
        *dst++ = *src++;
    }
    *dst = '\0';
}

int ptr_strcmp(const char *a, const char *b) {
    while (*a && (*a == *b)) {
        a++;
        b++;
    }
    return (unsigned char)(*a) - (unsigned char)(*b);
}

int main() {
    int (*len_fp)(const char *) = ptr_strlen;
    void (*cpy_fp)(char *, const char *) = ptr_strcpy;
    int (*cmp_fp)(const char *, const char *) = ptr_strcmp;

    char s1[200], s2[200], copy[200];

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

    printf("Length of first string: %d\n", len_fp(s1));
    printf("Length of second string: %d\n", len_fp(s2));

    cpy_fp(copy, s1);
    printf("Copy of first string: %s\n", copy);

    int cmp_res = cmp_fp(s1, s2);
    if (cmp_res == 0) {
        printf("Comparison: Both strings are equal.\n");
    } else {
        printf("Comparison: Strings differ (diff = %d).\n", cmp_res);
    }

    return 0;
}