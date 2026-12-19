#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED

typedef struct {
    char firstName[50];
    char lastName[50];
    int studentID;
    int courseNo;
    int groupNo;
} Student;

void StudentDisplay(const Student *student);
void StudentInput(Student *student);
int ReadPositiveNumber(const char *message);

#endif // STUDENT_H_INCLUDED
