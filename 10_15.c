#include <stdio.h>

typedef struct {
    int roll;
    char name[100];
    float marks;
} Student;

int main(void) {
    int target_roll, found = 0;
    printf("Enter roll number to search: ");
    fflush(stdout);
    if (scanf("%d", &target_roll) != 1) {
        printf("Invalid roll number.\n");
        return 1;
    }

    FILE *fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        perror("Error opening students.dat");
        return 1;
    }

    Student st;
    while (fread(&st, sizeof(Student), 1, fp) == 1) {
        if (st.roll == target_roll) {
            printf("\nRecord Found:\nRoll: %d | Name: %s | Marks: %.2f\n",
                   st.roll, st.name, st.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nNo student found with roll number %d.\n", target_roll);
    }

    fclose(fp);
    return 0;
}