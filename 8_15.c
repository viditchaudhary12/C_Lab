#include <stdio.h>

typedef struct {
    int roll;
    char name[100];
    float marks;
} Student;

int main(void) {
    Student write_list[5];

    printf("Enter details for 5 students (roll name marks):\n");
    fflush(stdout);
    for (int i = 0; i < 5; i++) {
        printf("Student %d: ", i + 1);
        fflush(stdout);
        if (scanf("%d %99s %f", &write_list[i].roll, write_list[i].name, &write_list[i].marks) != 3) {
            printf("Invalid input.\n");
            return 1;
        }
    }

    FILE *fp = fopen("students.dat", "wb");
    if (fp == NULL) {
        perror("Error opening students.dat for writing");
        return 1;
    }

    size_t written = fwrite(write_list, sizeof(Student), 5, fp);
    if (written != 5) {
        printf("Error writing all 5 student records (wrote %zu).\n", written);
        fclose(fp);
        return 1;
    }
    fclose(fp);

    fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        perror("Error opening students.dat for reading");
        return 1;
    }

    Student read_list[5];
    size_t read_cnt = fread(read_list, sizeof(Student), 5, fp);
    fclose(fp);

    printf("\n--- Retrieved %zu Student Record(s) ---\n", read_cnt);
    for (size_t i = 0; i < read_cnt; i++) {
        printf("Roll: %d | Name: %s | Marks: %.2f\n",
               read_list[i].roll, read_list[i].name, read_list[i].marks);
    }
    return 0;
}