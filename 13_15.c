#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[100];
    int age;
    char gender[20];
    double marks;
    double attendance;
} StudentCSV;

int main(void) {
    FILE *fp = fopen("students.csv", "r");
    if (fp == NULL) {
        perror("Error opening students.csv");
        return 1;
    }

    char line[512];
    int count = 0;
    double sum_marks = 0.0, sum_att = 0.0;
    double max_marks = -1e9, min_marks = 1e9;
    StudentCSV top_student;
    int first_line = 1;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        if (first_line) {
            first_line = 0;
            if (strncmp(line, "ID,", 3) == 0 || strncmp(line, "id,", 3) == 0) {
                continue;
            }
        }

        char *tok_id = strtok(line, ",");
        char *tok_name = strtok(NULL, ",");
        char *tok_age = strtok(NULL, ",");
        char *tok_gender = strtok(NULL, ",");
        char *tok_marks = strtok(NULL, ",");
        char *tok_att = strtok(NULL, ",");

        if (!tok_id || !tok_name || !tok_age || !tok_gender || !tok_marks || !tok_att) {
            continue;
        }

        StudentCSV s;
        s.id = atoi(tok_id);
        snprintf(s.name, sizeof(s.name), "%s", tok_name);
        s.age = atoi(tok_age);
        snprintf(s.gender, sizeof(s.gender), "%s", tok_gender);
        s.marks = atof(tok_marks);
        s.attendance = atof(tok_att);

        count++;
        sum_marks += s.marks;
        sum_att += s.attendance;

        if (s.marks > max_marks) {
            max_marks = s.marks;
            top_student = s;
        }
        if (s.marks < min_marks) {
            min_marks = s.marks;
        }
    }

    fclose(fp);

    if (count == 0) {
        printf("No valid student records found in students.csv.\n");
        return 0;
    }

    printf("\n--- Dataset Analysis ---\n");
    printf("Number of records: %d\n", count);
    printf("Average marks: %.2f\n", sum_marks / count);
    printf("Highest marks: %.2f\n", max_marks);
    printf("Lowest marks: %.2f\n", min_marks);
    printf("Average attendance: %.2f\n", sum_att / count);
    printf("Top Student -> ID: %d | Name: %s | Age: %d | Gender: %s | Marks: %.2f | Attendance: %.2f\n",
           top_student.id, top_student.name, top_student.age, top_student.gender,
           top_student.marks, top_student.attendance);

    return 0;
}