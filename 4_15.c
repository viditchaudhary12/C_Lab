#include <stdio.h>

int main(void) {
    int n, roll;
    char name[100];
    float marks;

    printf("How many student records to append? ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid count.\n");
        return 1;
    }

    FILE *fp = fopen("students.txt", "a");
    if (fp == NULL) {
        perror("Error opening students.txt in append mode");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter roll number, name, marks for record %d: ", i + 1);
        fflush(stdout);
        if (scanf("%d %99s %f", &roll, name, &marks) != 3) {
            printf("Invalid record input.\n");
            fclose(fp);
            return 1;
        }
        if (fprintf(fp, "%d %s %.2f\n", roll, name, marks) < 0) {
            printf("Error writing record.\n");
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    fp = fopen("students.txt", "r");
    if (fp == NULL) {
        perror("Error reopening students.txt");
        return 1;
    }

    printf("\n--- Complete Contents of students.txt ---\n");
    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    fclose(fp);
    return 0;
}