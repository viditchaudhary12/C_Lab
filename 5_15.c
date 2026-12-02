#include <stdio.h>
#include <string.h>

int main(void) {
    FILE *fp = fopen("story.txt", "r");
    if (fp == NULL) {
        perror("Error opening story.txt");
        return 1;
    }

    char line[512];
    char longest[512] = "";
    size_t max_len = 0;
    int line_no = 0, longest_line_no = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line_no++;
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        printf("Line %d: %s\n", line_no, line);
        if (len > max_len) {
            max_len = len;
            longest_line_no = line_no;
            strcpy(longest, line);
        }
    }

    if (ferror(fp)) {
        printf("Error reading story.txt.\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    if (line_no > 0) {
        printf("\nLongest Line (Line %d, length %zu): %s\n", longest_line_no, max_len, longest);
    } else {
        printf("\nstory.txt is empty.\n");
    }
    return 0;
}