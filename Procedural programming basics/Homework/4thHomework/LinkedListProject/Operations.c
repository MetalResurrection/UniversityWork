#include "Operations.h"
#include "Student.h"

int RemoveStudentWithSmallestID(List *students) {

    if (students == NULL || ListCount(students) == 0) {
        return 0;
    }

    Student currentStudent;
    Student smallestStudent;

    if (!ListGet(students, 0, &smallestStudent)) {
        return 0;
    }

    size_t smallestPosition = 0;

    for (size_t i = 1; i < ListCount(students); i++) {

        if (!ListGet(students, i, &currentStudent)) {
            return 0;
        }

        if (currentStudent.studentID < smallestStudent.studentID) {
            smallestStudent = currentStudent;
            smallestPosition = i;
        }
    }

    return ListDelete(students, smallestPosition);
}
