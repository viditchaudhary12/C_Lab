#include <stdio.h>
#include <stdlib.h>

struct Student {
    int roll;
    char name[100];
    float marks;
};

int top_student_index(const struct Student *list, int n) {
    int best = 0;
    for (int i = 1; i < n; i++) {
        if ((list + i)->marks > (list + best)->marks) {
            best = i;
        }
    }
    return best;
}

int main(void) {
    int n;
    printf("Enter number of students: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid student count.\n");
        return 1;
    }

    struct Student *list = (struct Student *)malloc((size_t)n * sizeof(struct Student));
    if (list == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\nStudent %d:\n", i + 1);
        printf("Roll number: ");
        fflush(stdout);
        scanf("%d", &(list + i)->roll);

        printf("Name: ");
        fflush(stdout);
        scanf(" %99[^\n]", (list + i)->name);

        printf("Marks: ");
        fflush(stdout);
        scanf("%f", &(list + i)->marks);
    }

    printf("\n--- All Student Records ---\n");
    for (int i = 0; i < n; i++) {
        printf("Roll: %d | Name: %s | Marks: %.2f\n",
               (list + i)->roll, (list + i)->name, (list + i)->marks);
    }

    int top = top_student_index(list, n);
    printf("\nHighest Marks: %s (Roll: %d) with %.2f marks\n",
           (list + top)->name, (list + top)->roll, (list + top)->marks);

    free(list);
    list = NULL;
    return 0;
}