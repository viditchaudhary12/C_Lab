#include <stdio.h>
#include <ctype.h>

int main(void) {
    FILE *fp = fopen("notes.txt", "r");
    if (fp == NULL) {
        perror("Error opening notes.txt");
        return 1;
    }

    int ch;
    long chars = 0, words = 0, lines = 0;
    int in_word = 0;

    printf("--- File Contents ---\n");
    while ((ch = fgetc(fp)) != EOF) {
        putchar(ch);
        chars++;
        if (ch == '\n') {
            lines++;
        }
        if (isspace((unsigned char)ch)) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            words++;
        }
    }

    if (ferror(fp)) {
        printf("\nError reading notes.txt.\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    printf("\n--- Counts ---\n");
    printf("Characters: %ld\nWords: %ld\nLines: %ld\n", chars, words, lines);
    return 0;
}