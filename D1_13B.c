#include <stdio.h>

struct Student {
    float m1;
    float m2;
    float m3;
};

int main() {
    struct Student st;
    struct Student *ptr = &st;

    printf("Enter marks in 3 subjects: ");
    fflush(stdout);
    if (scanf("%f %f %f", &ptr->m1, &ptr->m2, &ptr->m3) != 3) {
        printf("Invalid input.\n");
        return 1;
    }

    float total = ptr->m1 + ptr->m2 + ptr->m3;
    float avg = total / 3.0f;
    char grade;

    if (avg >= 90.0f) grade = 'A';
    else if (avg >= 75.0f) grade = 'B';
    else if (avg >= 60.0f) grade = 'C';
    else if (avg >= 40.0f) grade = 'D';
    else grade = 'F';

    printf("\nTotal Marks: %.2f\n", total);
    printf("Average Marks: %.2f\n", avg);
    printf("Grade: %c\n", grade);

    return 0;
}