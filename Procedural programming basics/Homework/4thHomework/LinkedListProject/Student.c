#include <stdio.h>
#include "Student.h"

void StudentDisplay(const Student *student) {
    printf("First name: %s\n", student->firstName);
    printf("Last name: %s\n", student->lastName);
    printf("Student ID: %d\n", student->studentID);
    printf("Course: %d\n", student->courseNo);
    printf("Group: %d\n", student->groupNo);
}

int ReadPositiveNumber(const char *message) {
    int number;

    while (1) {
        printf("%s", message);

        if (scanf("%d", &number) != 1) {
            printf("Invalid input. Please enter a number.\n");

            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        if (number <= 0) {
            printf("Number must be positive.\n");
            continue;
        }

        return number;
    }
}

void StudentInput(Student *student) {
    printf("Enter first name: ");
    scanf("%49s", student->firstName);

    printf("Enter last name: ");
    scanf("%49s", student->lastName);

    student->studentID = ReadPositiveNumber("Enter student ID: ");

    student->courseNo = ReadPositiveNumber("Enter course number: ");

    student->groupNo = ReadPositiveNumber("Enter group number: ");
}
