#include <stdio.h>
#include "Student.h"

void StudentDisplay(const Student *student) {
    printf("First name: %s\n", student->firstName);
    printf("Last name: %s\n", student->lastName);
    printf("Student ID: %d\n", student->studentID);
    printf("Course: %d\n", student->courseNo);
    printf("Group: %d\n", student->groupNo);
}

void StudentInput(Student *student) {
    printf("Enter first name: ");
    scanf("%49s", student->firstName);

    printf("Enter last name: ");
    scanf("%49s", student->lastName);

    printf("Enter student ID: ");
    scanf("%d", &student->studentID);

    printf("Enter course number: ");
    scanf("%d", &student->courseNo);

    printf("Enter group number: ");
    scanf("%d", &student->groupNo);
}
