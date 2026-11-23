#include <stdio.h>

struct Employee {
    int id;
    char name[100];
    float salary;
};

void update_salary(struct Employee *emp, float new_salary) {
    emp->salary = new_salary;
}

int main() {
    struct Employee emp;
    struct Employee *ptr = &emp;
    float new_sal;

    printf("Enter Employee ID: ");
    fflush(stdout);
    scanf("%d", &ptr->id);

    printf("Enter Employee Name: ");
    fflush(stdout);
    scanf(" %99[^\n]", ptr->name);

    printf("Enter Current Salary: ");
    fflush(stdout);
    scanf("%f", &ptr->salary);

    printf("\nBefore Update -> ID: %d, Name: %s, Salary: %.2f\n", ptr->id, ptr->name, ptr->salary);

    printf("Enter New Salary: ");
    fflush(stdout);
    scanf("%f", &new_sal);

    update_salary(ptr, new_sal);

    printf("After Update  -> ID: %d, Name: %s, Salary: %.2f\n", ptr->id, ptr->name, ptr->salary);

    return 0;
}