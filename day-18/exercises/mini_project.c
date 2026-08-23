/*
 * Day 18 - Mini Project: Student Record System
 *
 * Define a Student struct with: name (char array), id (int), grade (double).
 * Store up to MAX_STUDENTS of them in an array and implement:
 *
 *   int addStudent(Student *students, int *count, const char *name, int id, double grade);
 *       - adds a new student to the array if there's room, increments *count,
 *         returns 1 on success, 0 if the array is full
 *
 *   void printStudents(const Student *students, int count);
 *       - prints every student's name, id, and grade
 *
 *   Student *findStudentByName(Student *students, int count, const char *name);
 *       - returns a pointer to the matching student, or NULL if not found
 *
 * main() should add a few students, print them all, then search for one
 * by name and print the result (or "not found").
 */

#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 10

typedef struct {
    char name[50];
    int id;
    double grade;
} Student;

int addStudent(Student *students, int *count, const char *name, int id, double grade) {
    // TODO: if *count == MAX_STUDENTS, return 0 (no room)
    // TODO: otherwise, fill in students[*count] with name/id/grade,
    //       increment *count, return 1
    return 0;
}

void printStudents(const Student *students, int count) {
    // TODO: loop over the array and printf each student's name, id, grade
}

Student *findStudentByName(Student *students, int count, const char *name) {
    // TODO: loop over the array, using strcmp to compare names;
    //       return &students[i] on a match, NULL if none found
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
