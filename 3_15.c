#include <stdio.h>

int main(void) {
    FILE *src = fopen("source.txt", "r");
    if (src == NULL) {
        perror("Error opening source.txt");
        return 1;
    }

    FILE *dst = fopen("destination.txt", "w");
    if (dst == NULL) {
        perror("Error opening destination.txt");
        fclose(src);
        return 1;
    }

    int ch;
    long copied = 0;

    while ((ch = fgetc(src)) != EOF) {
        if (fputc(ch, dst) == EOF) {
            printf("Error writing to destination.txt.\n");
            fclose(src);
            fclose(dst);
            return 1;
        }
        copied++;
    }

    if (ferror(src)) {
        printf("Error reading source.txt.\n");
        fclose(src);
        fclose(dst);
        return 1;
    }

    fclose(src);
    fclose(dst);
    printf("Copied %ld characters from source.txt to destination.txt.\n", copied);
    return 0;
}