#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROWS 500

typedef struct {
    int id;
    char name[100];
    int age;
    char gender[20];
    int has_marks;
    double marks;
    double attendance;
    int valid;
} RawRow;

static char *trim(char *str) {
    while (*str && isspace((unsigned char)*str)) str++;
    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[--len] = '\0';
    }
    return str;
}

static int is_blank(const char *s) {
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (!isspace((unsigned char)s[i])) return 0;
    }
    return 1;
}

int main(void) {
    FILE *fp = fopen("students.csv", "r");
    if (fp == NULL) {
        perror("Error opening students.csv");
        return 1;
    }

    RawRow rows[MAX_ROWS];
    int seen_ids[MAX_ROWS];
    int seen_cnt = 0;

    int original_cnt = 0;
    int duplicate_cnt = 0;
    int invalid_cnt = 0;
    int corrected_cnt = 0;
    int final_cnt = 0;

    char header[512] = "ID,Name,Age,Gender,Marks,Attendance";
    int has_header = 0;
    char line[512];

    while (fgets(line, sizeof(line), fp) != NULL && original_cnt < MAX_ROWS) {
        line[strcspn(line, "\r\n")] = '\0';
        if (is_blank(line)) {
            continue; /* Remove blank lines */
        }

        if (original_cnt == 0 && !has_header &&
            (strncmp(line, "ID,", 3) == 0 || strncmp(line, "id,", 3) == 0)) {
            snprintf(header, sizeof(header), "%s", line);
            has_header = 1;
            continue;
        }

        original_cnt++;

        /* Split preserving empty tokens between commas */
        char copy[512];
        snprintf(copy, sizeof(copy), "%s", line);

        char *fields[6] = {NULL, NULL, NULL, NULL, NULL, NULL};
        int f_idx = 0;
        char *cursor = copy;
        fields[f_idx++] = cursor;
        while (*cursor != '\0' && f_idx < 6) {
            if (*cursor == ',') {
                *cursor = '\0';
                fields[f_idx++] = cursor + 1;
            }
            cursor++;
        }

        if (f_idx < 6) {
            invalid_cnt++;
            continue;
        }

        char *f_id = trim(fields[0]);
        char *f_name = trim(fields[1]);
        char *f_age = trim(fields[2]);
        char *f_gender = trim(fields[3]);
        char *f_marks = trim(fields[4]);
        char *f_att = trim(fields[5]);

        int id = atoi(f_id);
        int is_dup = 0;
        for (int i = 0; i < seen_cnt; i++) {
            if (seen_ids[i] == id) {
                is_dup = 1;
                break;
            }
        }
        if (is_dup) {
            duplicate_cnt++;
            continue;
        }

        int has_m = (f_marks[0] != '\0' && strcasecmp(f_marks, "NA") != 0 && strcasecmp(f_marks, "NULL") != 0);
        int has_a = (f_att[0] != '\0' && strcasecmp(f_att, "NA") != 0 && strcasecmp(f_att, "NULL") != 0);

        double m_val = has_m ? atof(f_marks) : 0.0;
        double a_val = has_a ? atof(f_att) : -1.0;

        if ((has_m && (m_val < 0.0 || m_val > 100.0)) || (!has_a || a_val < 0.0 || a_val > 100.0)) {
            invalid_cnt++;
            continue;
        }

        seen_ids[seen_cnt++] = id;

        RawRow r;
        r.id = id;
        snprintf(r.name, sizeof(r.name), "%s", f_name);
        r.age = atoi(f_age);
        snprintf(r.gender, sizeof(r.gender), "%s", f_gender);
        r.has_marks = has_m;
        r.marks = m_val;
        r.attendance = a_val;
        r.valid = 1;
        rows[final_cnt++] = r;
    }
    fclose(fp);

    /* Compute average of present marks to replace missing marks */
    double sum_present_marks = 0.0;
    int present_cnt = 0;
    for (int i = 0; i < final_cnt; i++) {
        if (rows[i].has_marks) {
            sum_present_marks += rows[i].marks;
            present_cnt++;
        }
    }
    double avg_marks = (present_cnt > 0) ? (sum_present_marks / present_cnt) : 0.0;

    for (int i = 0; i < final_cnt; i++) {
        if (!rows[i].has_marks) {
            rows[i].marks = avg_marks;
            rows[i].has_marks = 1;
            corrected_cnt++;
        }
    }

    FILE *out = fopen("cleaned_students.csv", "w");
    if (out == NULL) {
        perror("Error opening cleaned_students.csv");
        return 1;
    }

    fprintf(out, "%s\n", header);
    for (int i = 0; i < final_cnt; i++) {
        fprintf(out, "%d,%s,%d,%s,%.2f,%.2f\n",
                rows[i].id, rows[i].name, rows[i].age, rows[i].gender,
                rows[i].marks, rows[i].attendance);
    }
    fclose(out);

    FILE *rep = fopen("preprocessing_report.txt", "w");
    if (rep != NULL) {
        fprintf(rep, "Original record count: %d\n", original_cnt);
        fprintf(rep, "Duplicate record count: %d\n", duplicate_cnt);
        fprintf(rep, "Invalid record count: %d\n", invalid_cnt);
        fprintf(rep, "Corrected record count: %d\n", corrected_cnt);
        fprintf(rep, "Final record count: %d\n", final_cnt);
        fclose(rep);
    }

    printf("\n--- Preprocessing Report ---\n");
    printf("Original records: %d\n", original_cnt);
    printf("Duplicate records: %d\n", duplicate_cnt);
    printf("Invalid records: %d\n", invalid_cnt);
    printf("Corrected records (missing marks filled): %d\n", corrected_cnt);
    printf("Final records written to cleaned_students.csv: %d\n", final_cnt);

    return 0;
}