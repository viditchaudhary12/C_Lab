#include <stdio.h>

typedef struct {
    int id;
    char name[100];
    char dept[100];
    float salary;
} Employee;

int main(void) {
    int n;
    printf("Enter number of employees to append: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid count.\n");
        return 1;
    }

    FILE *fp = fopen("employees.dat", "ab");
    if (fp == NULL) {
        perror("Error opening employees.dat for appending");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        Employee emp;
        printf("Enter ID, Name, Department, Salary for employee %d: ", i + 1);
        fflush(stdout);
        if (scanf("%d %99s %99s %f", &emp.id, emp.name, emp.dept, &emp.salary) != 4) {
            printf("Invalid employee input.\n");
            fclose(fp);
            return 1;
        }
        if (fwrite(&emp, sizeof(Employee), 1, fp) != 1) {
            printf("Error writing employee record.\n");
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    fp = fopen("employees.dat", "rb");
    if (fp == NULL) {
        perror("Error opening employees.dat for reading");
        return 1;
    }

    printf("\n--- All Employee Records ---\n");
    Employee temp;
    while (fread(&temp, sizeof(Employee), 1, fp) == 1) {
        printf("ID: %d | Name: %s | Dept: %s | Salary: %.2f\n",
               temp.id, temp.name, temp.dept, temp.salary);
    }
    fclose(fp);
    return 0;
}