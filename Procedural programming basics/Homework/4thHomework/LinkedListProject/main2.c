#include <stdio.h>
#include <stdlib.h>

#include "List.h"
#include "Student.h"
#include "Operations.h"

int main() {

    List *students = ListCreate(sizeof(Student));

    if (students == NULL) {
        printf("Failed to create student list.\n");
        return 1;
    }


    int choice;

       do {
        printf("\n===== STUDENT MANAGEMENT =====\n");
        printf("1. Add student\n");
        printf("2. Display students\n");
        printf("3. Remove student with smallest ID\n");
        printf("4. Show number of students\n");
        printf("0. Exit\n");

        printf("Choose an option: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch(choice) {

            case 1: {

            Student newStudent;

            StudentInput(&newStudent);

            if(ListInsert(students, ListCount(students), &newStudent)) {
                printf("Student added successfully!\n");
            }
            else {
                printf("Failed to add student.\n");
            }

            break;
            }

            case 2: {

            if (ListCount(students) == 0) {
                printf("There are no students in the list.\n");
            }
            else {
                Student currentStudent;

                for (size_t i = 0; i < ListCount(students); i++) {

                    printf("\n--- Student %zu ---\n", i + 1);

                    ListGet(students, i, &currentStudent);

                    StudentDisplay(&currentStudent);
                }
            }

            break;

            }

            case 3: {
            if(RemoveStudentWithSmallestID(students)) {
                printf("Student with the smallest ID was removed.\n");
            }
            else {
                printf("The list is empty. No student to remove.\n");
            }

            break;

            }

            case 4:
                printf("Number of students: %zu\n", ListCount(students));
                break;

            case 0:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
                break;
            }

            } while (choice != 0);

            ListDestroy(students);
            students = NULL;

            printf("Program ended.\n");

            return 0;
            }
