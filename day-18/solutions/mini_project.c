#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 10

typedef struct {
    char name[50];
    int id;
    double grade;
} Student;

int addStudent(Student *students, int *count, const char *name, int id, double grade) {
    if (*count == MAX_STUDENTS) {
        return 0;
    }

    strncpy(students[*count].name, name, sizeof(students[*count].name) - 1);
    students[*count].name[sizeof(students[*count].name) - 1] = '\0';
    students[*count].id = id;
    students[*count].grade = grade;
    (*count)++;

    return 1;
}

void printStudents(const Student *students, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s (id %d, grade %.2f)\n", students[i].name, students[i].id, students[i].grade);
    }
}

Student *findStudentByName(Student *students, int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].name, name) == 0) {
            return &students[i];
        }
    }
    return NULL;
}

int main(void) {
    Student students[MAX_STUDENTS];
    int count = 0;

    addStudent(students, &count, "Amara", 101, 3.8);
    addStudent(students, &count, "Boris", 102, 3.4);
    addStudent(students, &count, "Chidi", 103, 3.9);

    printf("All students:\n");
    printStudents(students, count);

    Student *result = findStudentByName(students, count, "Boris");
    if (result != NULL) {
        printf("Found: %s (id %d, grade %.2f)\n", result->name, result->id, result->grade);
    } else {
        printf("Student not found.\n");
    }

    return 0;
}
