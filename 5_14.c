#include <stdio.h>
#include <stdlib.h>

struct Student {
    int roll;
    char name[100];
    float marks;
};

void display_student(const struct Student *s) {
    printf("\nStudent Details:\n");
    printf("Roll Number: %d\n", s->roll);
    printf("Name: %s\n", s->name);
    printf("Marks: %.2f\n", s->marks);
}

int main(void) {
    struct Student *s = (struct Student *)malloc(sizeof(struct Student));
    if (s == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter roll number: ");
    fflush(stdout);
    if (scanf("%d", &s->roll) != 1) {
        printf("Invalid roll number.\n");
        free(s);
        s = NULL;
        return 1;
    }

    printf("Enter name: ");
    fflush(stdout);
    if (scanf(" %99[^\n]", s->name) != 1) {
        printf("Invalid name.\n");
        free(s);
        s = NULL;
        return 1;
    }

    printf("Enter marks: ");
    fflush(stdout);
    if (scanf("%f", &s->marks) != 1) {
        printf("Invalid marks.\n");
        free(s);
        s = NULL;
        return 1;
    }

    display_student(s);

    free(s);
    s = NULL;
    return 0;
}