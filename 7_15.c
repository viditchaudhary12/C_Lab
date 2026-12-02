#include <stdio.h>
#include <ctype.h>

int main(void) {
    char fname[128];
    printf("Enter text filename: ");
    fflush(stdout);
    if (scanf("%127s", fname) != 1) {
        printf("Invalid filename.\n");
        return 1;
    }

    FILE *fp = fopen(fname, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    int ch;
    long chars = 0, words = 0, lines = 0, digits = 0, alpha = 0, spaces = 0, special = 0;
    int in_word = 0;

    while ((ch = fgetc(fp)) != EOF) {
        unsigned char uch = (unsigned char)ch;
        chars++;
        if (ch == '\n') lines++;
        if (isspace(uch)) {
            spaces++;
            in_word = 0;
        } else {
            if (!in_word) {
                in_word = 1;
                words++;
            }
            if (isdigit(uch)) digits++;
            else if (isalpha(uch)) alpha++;
            else special++;
        }
    }

    fclose(fp);
    printf("\n--- File Statistics ---\n");
    printf("Characters: %ld\n", chars);
    printf("Words: %ld\n", words);
    printf("Lines: %ld\n", lines);
    printf("Alphabets: %ld\n", alpha);
    printf("Digits: %ld\n", digits);
    printf("Spaces: %ld\n", spaces);
    printf("Special characters: %ld\n", special);
    return 0;
}