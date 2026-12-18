#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.txt"
#define TEMP_FILE "temp.txt"

struct Student
{
    int roll;
    char name[50];
    float marks;
};


int rollExists(int r) {
    FILE *fp = fopen(FILE_NAME, "r");
    struct Student s;
    if (!fp) return 0;
    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == r) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}


void addStudent()
{
    FILE *fp;
    struct Student s;

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    if (rollExists(s.roll)) {
        printf("Roll number already exists!\n");
        return;
    }

    printf("Enter Name (no spaces): ");
    scanf("%s", s.name);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);
    

    if(s.marks < 0 || s.marks > 100) {
        printf("Invalid marks!\n");
        return;
    }

    fp = fopen(FILE_NAME, "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    fclose(fp);
    printf("Student added successfully!\n");
}

void searchStudent()
{
    FILE *fp = fopen(FILE_NAME, "r");
    struct Student s;
    int roll;
    int found = 0;

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == roll) {
            printf("\nStudent Found!\n");
            printf("Name: %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student not found!\n");

    fclose(fp);
}

void displayStudents()
{
    FILE *fp = fopen(FILE_NAME, "r");
    struct Student s;
    int found = 0;

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    printf("\n------ STUDENT RECORDS ------\n");

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        printf("\nRoll Number: %d", s.roll);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f\n", s.marks);
        found = 1;
    }

    if (!found)
        printf("No records available!\n");

    fclose(fp);
}

void updateStudent()
{
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *tmp;
    struct Student s;
    int roll;
    int found = 0;

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    tmp = fopen(TEMP_FILE, "w");
    if (tmp == NULL) {
        printf("Error opening temporary file!\n");
        fclose(fp);
        return;
    }

    printf("Enter Roll Number to update: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == roll) {
            printf("Enter New Name: ");
            scanf("%s", s.name);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            found = 1;
        }
        fprintf(tmp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(tmp);

    if (found) {
        remove(FILE_NAME);
        rename(TEMP_FILE, FILE_NAME);
        printf("Record updated successfully!\n");
    } else {
        remove(TEMP_FILE);
        printf("Student not found!\n");
    }
}

void deleteStudent()
{
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *tmp;
    struct Student s;
    int roll;
    int found = 0;

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    tmp = fopen(TEMP_FILE, "w");
    if (tmp == NULL) {
        printf("Error opening temporary file!\n");
        fclose(fp);
        return;
    }

    printf("Enter Roll Number to delete: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == roll) {
            found = 1;
            continue;
        }
        fprintf(tmp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(tmp);

    if (found) {
        remove(FILE_NAME);
        rename(TEMP_FILE, FILE_NAME);
        printf("Student deleted successfully!\n");
    } else {
        remove(TEMP_FILE);
        printf("Student not found!\n");
    }
}

void calculateAverage()
{
    FILE *fp = fopen(FILE_NAME, "r");
    struct Student s;
    float sum = 0;
    int n = 0;


    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) == 3) {
        sum += s.marks;
        n++;
    }

    int average = sum/n;

    if (n > 0)
        printf("Average Marks: %.2f\n", average);
    else
        printf("No students available!\n");

    fclose(fp);
}

int main()
{
    int choice;

    while (1){
        printf("\n==============================\n");
        printf("   STUDENT MANAGEMENT SYSTEM  \n");
        printf("==============================\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Calculate Average\n");
        printf("7. Exit\n");
        printf("\nEnter your choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                calculateAverage();
                break;
            case 7:
                printf("Exiting program...\n");
                return 0;
            default: printf("Invalid choice!\n");
        }

    }

    return 0;
}