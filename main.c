/* 
Project Title: Smart Student Performance Analyzer
Student Name: Sarbajeet Pattadar
Register Number: 25BCE1920
Department: SCOPE (School Of Computer Science And Engineering)
Course Name: Structured and Object-Oriented Programming
*/

#include <stdio.h>
#include <string.h>

// structure to store student details
struct Student {
    char regNo[20];
    char name[50];
    float marks[3];
    float total;
    float average;
    char grade;
};

// file name
const char *file = "students.dat";

// function declarations
void addRecord();
void displayRecords();
void searchStudent();
void updateMarks();
void displayTopper();
void classStatistics();
void gradeDistribution();
char determineGrade(float avg);

int main() {
    int choice;

    // menu loop
    while (1) {

        printf("\nSTUDENT PERFORMANCE ANALYZER\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Student\n");
        printf("4. Update Marks\n");
        printf("5. Show Topper\n");
        printf("6. Class Statistics\n");
        printf("7. Grade Distribution\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");

        // input validation
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {

            case 1:
                addRecord();
                break;

            case 2:
                displayRecords();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateMarks();
                break;

            case 5:
                displayTopper();
                break;

            case 6:
                classStatistics();
                break;

            case 7:
                gradeDistribution();
                break;

            case 8:
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}

// function to calculate grade
char determineGrade(float avg) {

    if (avg >= 90)
        return 'A';
    else if (avg >= 75)
        return 'B';
    else if (avg >= 50)
        return 'C';
    else
        return 'F';
}

// function to add record
void addRecord() {

    FILE *fp = fopen(file, "ab");

    if (fp == NULL) {
        printf("Unable to open file.\n");
        return;
    }

    struct Student s;
    s.total = 0;

    printf("Enter Registration Number: ");
    scanf("%s", s.regNo);

    printf("Enter Student Name: ");
    scanf(" %[^\n]", s.name);

    // input marks
    for (int i = 0; i < 3; i++) {

        do {
            printf("Enter marks for subject %d (0-100): ", i + 1);
            scanf("%f", &s.marks[i]);
        } while (s.marks[i] < 0 || s.marks[i] > 100);

        s.total += s.marks[i];
    }

    // calculate average and grade
    s.average = s.total / 3.0;
    s.grade = determineGrade(s.average);

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);

    printf("Record added successfully.\n");
}

// function to display records
void displayRecords() {

    FILE *fp = fopen(file, "rb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    struct Student s;

    printf("\nRegNo\tName\t\tAverage\tGrade\n");

    while (fread(&s, sizeof(struct Student), 1, fp)) {

        printf("%s\t%s\t\t%.2f\t%c\n",
               s.regNo, s.name, s.average, s.grade);
    }

    fclose(fp);
}

// function to search student
void searchStudent() {

    char target[20];
    int found = 0;

    printf("Enter Registration Number to search: ");
    scanf("%s", target);

    FILE *fp = fopen(file, "rb");

    if (fp == NULL) {
        printf("No records available.\n");
        return;
    }

    struct Student s;

    while (fread(&s, sizeof(struct Student), 1, fp)) {

        if (strcmp(s.regNo, target) == 0) {

            printf("\nStudent Found\n");
            printf("Name   : %s\n", s.name);
            printf("Average: %.2f\n", s.average);
            printf("Grade  : %c\n", s.grade);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student not found.\n");

    fclose(fp);
}

// function to update marks
void updateMarks() {

    char target[20];

    printf("Enter Registration Number to update: ");
    scanf("%s", target);

    FILE *fp = fopen(file, "rb+");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    struct Student s;
    int found = 0;

    while (fread(&s, sizeof(struct Student), 1, fp)) {

        if (strcmp(s.regNo, target) == 0) {

            s.total = 0;

            // re-enter marks
            for (int i = 0; i < 3; i++) {

                do {
                    printf("Enter new mark %d: ", i + 1);
                    scanf("%f", &s.marks[i]);
                } while (s.marks[i] < 0 || s.marks[i] > 100);

                s.total += s.marks[i];
            }

            s.average = s.total / 3.0;
            s.grade = determineGrade(s.average);

            // move pointer and overwrite
            fseek(fp, -sizeof(struct Student), SEEK_CUR);
            fwrite(&s, sizeof(struct Student), 1, fp);

            printf("Marks updated successfully.\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student not found.\n");

    fclose(fp);
}

// function to display topper
void displayTopper() {

    FILE *fp = fopen(file, "rb");

    if (fp == NULL) {
        printf("No records available.\n");
        return;
    }

    struct Student s, topper;
    int found = 0;

    while (fread(&s, sizeof(struct Student), 1, fp)) {

        if (!found || s.total > topper.total) {
            topper = s;
            found = 1;
        }
    }

    if (found) {

        printf("\nTop Performer\n");
        printf("Name  : %s\n", topper.name);
        printf("RegNo : %s\n", topper.regNo);
        printf("Total : %.2f\n", topper.total);
    }

    fclose(fp);
}

// function for class statistics
void classStatistics() {

    FILE *fp = fopen(file, "rb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    struct Student s;

    float sum = 0;
    float highest = -1;
    float lowest = 1000;
    int count = 0;

    while (fread(&s, sizeof(struct Student), 1, fp)) {

        sum += s.total;

        if (s.total > highest)
            highest = s.total;

        if (s.total < lowest)
            lowest = s.total;

        count++;
    }

    if (count == 0) {

        printf("No records to analyze.\n");
        fclose(fp);
        return;
    }

    printf("\nClass Statistics\n");
    printf("Average Total : %.2f\n", sum / count);
    printf("Highest Total : %.2f\n", highest);
    printf("Lowest Total  : %.2f\n", lowest);

    fclose(fp);
}

// function for grade distribution
void gradeDistribution() {

    FILE *fp = fopen(file, "rb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    struct Student s;

    int A = 0, B = 0, C = 0, F = 0;

    while (fread(&s, sizeof(struct Student), 1, fp)) {

        if (s.grade == 'A')
            A++;
        else if (s.grade == 'B')
            B++;
        else if (s.grade == 'C')
            C++;
        else
            F++;
    }

    printf("\nGrade Distribution\n");
    printf("A : %d\n", A);
    printf("B : %d\n", B);
    printf("C : %d\n", C);
    printf("F : %d\n", F);

    fclose(fp);
}
