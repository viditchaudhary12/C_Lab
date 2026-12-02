#include <stdio.h>
#include <string.h>

int main(void) {
    char target[128], replacement[128];

    printf("Enter word to search: ");
    fflush(stdout);
    if (scanf("%127s", target) != 1 || target[0] == '\0') {
        printf("Invalid search word.\n");
        return 1;
    }

    printf("Enter replacement word: ");
    fflush(stdout);
    if (scanf("%127s", replacement) != 1) {
        printf("Invalid replacement word.\n");
        return 1;
    }

    FILE *in = fopen("input.txt", "r");
    if (in == NULL) {
        perror("Error opening input.txt");
        return 1;
    }

    FILE *out = fopen("output.txt", "w");
    if (out == NULL) {
        perror("Error opening output.txt");
        fclose(in);
        return 1;
    }

    size_t t_len = strlen(target);
    char buf[1024];
    long replacements = 0;

    while (fgets(buf, sizeof(buf), in) != NULL) {
        char *pos = buf;
        char *match;
        while ((match = strstr(pos, target)) != NULL) {
            fwrite(pos, 1, (size_t)(match - pos), out);
            fputs(replacement, out);
            pos = match + t_len;
            replacements++;
        }
        fputs(pos, out);
    }

    fclose(in);
    fclose(out);
    printf("Done. Replaced %ld occurrence(s) into output.txt.\n", replacements);
    return 0;
}