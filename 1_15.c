#include <stdio.h>

int main(void) {
    char name[100], course[100];
    int roll;
    float m1, m2, m3;

    printf("Enter student name: ");
    fflush(stdout);
    if (scanf(" %99[^\n]", name) != 1) {
        printf("Invalid name input.\n");
        return 1;
    }

    printf("Enter roll number: ");
    fflush(stdout);
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        return 1;
    }

    printf("Enter course name: ");
    fflush(stdout);
    if (scanf(" %99[^\n]", course) != 1) {
        printf("Invalid course input.\n");
        return 1;
    }

    printf("Enter marks in 3 subjects: ");
    fflush(stdout);
    if (scanf("%f %f %f", &m1, &m2, &m3) != 3) {
        printf("Invalid marks input.\n");
        return 1;
    }

    FILE *fp = fopen("notes.txt", "w");
    if (fp == NULL) {
        perror("Error opening notes.txt");
        return 1;
    }

    if (fprintf(fp, "Name: %s\nRoll Number: %d\nCourse: %s\nMarks: %.2f, %.2f, %.2f\n",
                name, roll, course, m1, m2, m3) < 0) {
        printf("Error writing to notes.txt.\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    printf("Details written successfully to notes.txt.\n");
    return 0;
}