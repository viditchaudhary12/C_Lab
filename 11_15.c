#include <stdio.h>

typedef struct {
    int roll;
    char name[100];
    float marks;
} Student;

int main(void) {
    int target_roll, found = 0;
    float new_marks;

    printf("Enter roll number to update: ");
    fflush(stdout);
    if (scanf("%d", &target_roll) != 1) {
        printf("Invalid roll number.\n");
        return 1;
    }

    printf("Enter new marks: ");
    fflush(stdout);
    if (scanf("%f", &new_marks) != 1) {
        printf("Invalid marks.\n");
        return 1;
    }

    FILE *fp = fopen("students.dat", "r+b");
    if (fp == NULL) {
        perror("Error opening students.dat for read/update");
        return 1;
    }

    Student st;
    while (fread(&st, sizeof(Student), 1, fp) == 1) {
        if (st.roll == target_roll) {
            st.marks = new_marks;
            if (fseek(fp, -(long)sizeof(Student), SEEK_CUR) != 0) {
                printf("Error seeking in file.\n");
                fclose(fp);
                return 1;
            }
            if (fwrite(&st, sizeof(Student), 1, fp) != 1) {
                printf("Error rewriting record.\n");
                fclose(fp);
                return 1;
            }
            fflush(fp);
            found = 1;
            printf("Updated marks for roll %d (%s) to %.2f.\n", st.roll, st.name, st.marks);
            break;
        }
    }

    if (!found) {
        printf("Student with roll number %d not found.\n", target_roll);
    }

    fclose(fp);
    return 0;
}