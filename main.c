#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define FILE_NAME "students.dat"

typedef struct {
    int roll;
    char name[50];
    char course[30];
    float marks;
} Student;

Student students[MAX_STUDENTS];
int count = 0;

void loadData(void);
void saveData(void);
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

int main(void) {
    int choice;
    loadData();

    do {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n') {}
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Thank you for using the program!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void loadData(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) return;

    count = (int)fread(students, sizeof(Student), MAX_STUDENTS, fp);
    fclose(fp);
}

void saveData(void) {
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL) {
        printf("Error: Could not save data.\n");
        return;
    }

    fwrite(students, sizeof(Student), count, fp);
    fclose(fp);
}

void addStudent(void) {
    Student s;

    if (count >= MAX_STUDENTS) {
        printf("Student list is full.\n");
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &s.roll);

    for (int i = 0; i < count; i++) {
        if (students[i].roll == s.roll) {
            printf("This roll number already exists.\n");
            return;
        }
    }

    printf("Enter name (use underscores instead of spaces): ");
    scanf("%49s", s.name);

    printf("Enter course: ");
    scanf("%29s", s.course);

    printf("Enter marks: ");
    scanf("%f", &s.marks);

    students[count] = s;
    count++;

    saveData();
    printf("Student added successfully!\n");
}

void displayStudents(void) {
    if (count == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n%-10s %-20s %-15s %-10s\n",
           "Roll", "Name", "Course", "Marks");

    printf("-------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-10d %-20s %-15s %-10.2f\n",
               students[i].roll,
               students[i].name,
               students[i].course,
               students[i].marks);
    }
}

void searchStudent(void) {
    int roll, found = 0;

    printf("Enter roll number to search: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            printf("Record found:\n");
            printf("Roll: %d\n", students[i].roll);
            printf("Name: %s\n", students[i].name);
            printf("Course: %s\n", students[i].course);
            printf("Marks: %.2f\n", students[i].marks);

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found.\n");
    }
}

void updateStudent(void) {
    int roll, found = 0;

    printf("Enter roll number to update: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            printf("Enter new name (use underscores instead of spaces): ");
            scanf("%49s", students[i].name);

            printf("Enter new course: ");
            scanf("%29s", students[i].course);

            printf("Enter new marks: ");
            scanf("%f", &students[i].marks);

            saveData();
            printf("Record updated successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found.\n");
    }
}

void deleteStudent(void) {
    int roll, found = 0;

    printf("Enter roll number to delete: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {

            for (int j = i; j < count - 1; j++) {
                students[j] = students[j + 1];
            }

            count--;
            saveData();
            printf("Record deleted successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found.\n");
    }
}
