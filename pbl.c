#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "student_records.txt"

// Student structure
struct Student {
    int rollNo;
    char name[60];
    char department[40];
    int semester;
    float cgpa;
    float attendance;
    struct Student *next;
};

struct Student *head = NULL;
int nextRollNo = 1;

// Save records in file
void saveRecords() {
    FILE *fp;
    struct Student *temp;

    fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("File opening error!\n");
        return;
    }

    temp = head;

    while (temp != NULL) {
        fprintf(fp, "%d|%s|%s|%d|%.2f|%.2f\n",
                temp->rollNo, temp->name,
                temp->department, temp->semester,
                temp->cgpa, temp->attendance);

        temp = temp->next;
    }

    fclose(fp);
}

// Load records from file
void loadRecords() {
    FILE *fp;
    struct Student *temp, *last = NULL;

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
        return;

    while (1) {
        temp = (struct Student *)malloc(sizeof(struct Student));

        if (temp == NULL)
            break;

        if (fscanf(fp, "%d|%59[^|]|%39[^|]|%d|%f|%f",
                   &temp->rollNo, temp->name,
                   temp->department, &temp->semester,
                   &temp->cgpa, &temp->attendance) != 6) {
            free(temp);
            break;
        }

        if (temp->rollNo <= 0 || temp->semester < 1 ||
            temp->semester > 8 || temp->cgpa < 0 ||
            temp->cgpa > 10 || temp->attendance < 0 ||
            temp->attendance > 100) {
            free(temp);
            break;
        }

        temp->next = NULL;

        if (head == NULL)
            head = temp;
        else
            last->next = temp;

        last = temp;

        if (temp->rollNo >= nextRollNo)
            nextRollNo = temp->rollNo + 1;

        // Move to next line
        while (fgetc(fp) != '\n' && !feof(fp)) {
        }
    }

    fclose(fp);
}

// Count total students
int countStudents() {
    int count = 0;
    struct Student *temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    return count;
}

// Add student
void addStudent() {
    struct Student *newStudent, *temp;

    newStudent = (struct Student *)malloc(sizeof(struct Student));

    if (newStudent == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("\n--- Add Student ---\n");

    newStudent->rollNo = nextRollNo++;

    printf("Enter Name: ");
    scanf(" %59[^\n]", newStudent->name);

    printf("Enter Department: ");
    scanf(" %39[^\n]", newStudent->department);

    do {
        printf("Enter Semester (1-8): ");
        scanf("%d", &newStudent->semester);
    } while (newStudent->semester < 1 || newStudent->semester > 8);

    do {
        printf("Enter CGPA (0-10): ");
        scanf("%f", &newStudent->cgpa);
    } while (newStudent->cgpa < 0 || newStudent->cgpa > 10);

    do {
        printf("Enter Attendance (0-100): ");
        scanf("%f", &newStudent->attendance);
    } while (newStudent->attendance < 0 ||
             newStudent->attendance > 100);

    newStudent->next = NULL;

    if (head == NULL) {
        head = newStudent;
    } else {
        temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newStudent;
    }

    saveRecords();

    printf("\nStudent added successfully!");
    printf("\nAssigned Roll Number: %d\n", newStudent->rollNo);
}

// Display all students
void displayStudents() {
    struct Student *temp = head;

    if (head == NULL) {
        printf("\nNo student records available!\n");
        return;
    }

    printf("\n%-7s %-25s %-18s %-5s %-6s %-10s\n",
           "ROLL", "NAME", "DEPARTMENT", "SEM", "CGPA", "ATTENDANCE");

    printf("--------------------------------------------------------------------------\n");

    while (temp != NULL) {
        printf("%-7d %-25s %-18s %-5d %-6.2f %-9.2f%%\n",
               temp->rollNo, temp->name, temp->department,
               temp->semester, temp->cgpa, temp->attendance);

        temp = temp->next;
    }

    printf("\nTotal Students: %d\n", countStudents());
}

// Search student
void searchStudent() {
    int roll;
    struct Student *temp = head;

    printf("\nEnter Roll Number: ");
    scanf("%d", &roll);

    while (temp != NULL) {
        if (temp->rollNo == roll) {
            printf("\n--- Student Record ---\n");
            printf("Roll Number: %d\n", temp->rollNo);
            printf("Name: %s\n", temp->name);
            printf("Department: %s\n", temp->department);
            printf("Semester: %d\n", temp->semester);
            printf("CGPA: %.2f\n", temp->cgpa);
            printf("Attendance: %.2f%%\n", temp->attendance);
            return;
        }

        temp = temp->next;
    }

    printf("\nRecord not found!\n");
}

// Update student
void updateStudent() {
    int roll;
    struct Student *temp = head;

    printf("\nEnter Roll Number to Update: ");
    scanf("%d", &roll);

    while (temp != NULL) {
        if (temp->rollNo == roll) {
            printf("\nEnter New Details\n");

            printf("Enter Name: ");
            scanf(" %59[^\n]", temp->name);

            printf("Enter Department: ");
            scanf(" %39[^\n]", temp->department);

            do {
                printf("Enter Semester (1-8): ");
                scanf("%d", &temp->semester);
            } while (temp->semester < 1 || temp->semester > 8);

            do {
                printf("Enter CGPA (0-10): ");
                scanf("%f", &temp->cgpa);
            } while (temp->cgpa < 0 || temp->cgpa > 10);

            do {
                printf("Enter Attendance (0-100): ");
                scanf("%f", &temp->attendance);
            } while (temp->attendance < 0 ||
                     temp->attendance > 100);

            saveRecords();

            printf("\nRecord updated successfully!\n");
            return;
        }

        temp = temp->next;
    }

    printf("\nRecord not found!\n");
}

// Delete student
void deleteStudent() {
    int roll;
    struct Student *temp = head;
    struct Student *prev = NULL;

    printf("\nEnter Roll Number to Delete: ");
    scanf("%d", &roll);

    while (temp != NULL && temp->rollNo != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nRecord not found!\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    saveRecords();

    printf("\nRecord deleted successfully!\n");
}

// Merit list
void meritList() {
    int n, i, j;
    struct Student *temp;
    struct Student **arr;

    n = countStudents();

    if (n == 0) {
        printf("\nNo student records available!\n");
        return;
    }

    arr = (struct Student **)malloc(n * sizeof(struct Student *));

    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    temp = head;

    for (i = 0; i < n; i++) {
        arr[i] = temp;
        temp = temp->next;
    }

    // Bubble sort by CGPA
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j]->cgpa < arr[j + 1]->cgpa) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("\n--- Merit List ---\n");
    printf("%-7s %-7s %-25s %-6s\n",
           "RANK", "ROLL", "NAME", "CGPA");

    for (i = 0; i < n; i++) {
        printf("%-7d %-7d %-25s %-6.2f\n",
               i + 1, arr[i]->rollNo,
               arr[i]->name, arr[i]->cgpa);
    }

    free(arr);
}

// Eligibility list
void eligibilityList() {
    float minCgpa, minAttendance;
    int found = 0;
    struct Student *temp = head;

    printf("\nEnter Minimum CGPA: ");
    scanf("%f", &minCgpa);

    printf("Enter Minimum Attendance: ");
    scanf("%f", &minAttendance);

    printf("\n--- Eligible Students ---\n");

    while (temp != NULL) {
        if (temp->cgpa >= minCgpa &&
            temp->attendance >= minAttendance) {

            printf("\nRoll Number: %d", temp->rollNo);
            printf("\nName: %s", temp->name);
            printf("\nCGPA: %.2f", temp->cgpa);
            printf("\nAttendance: %.2f%%\n", temp->attendance);

            found = 1;
        }

        temp = temp->next;
    }

    if (found == 0)
        printf("\nNo eligible students found!\n");
}

// Academic statistics
void statistics() {
    struct Student *temp = head;

    float totalCgpa = 0;
    float totalAttendance = 0;
    float highest = 0;
    float lowest = 10;

    int count = 0;
    int atRisk = 0;

    if (head == NULL) {
        printf("\nNo data available!\n");
        return;
    }

    while (temp != NULL) {
        totalCgpa += temp->cgpa;
        totalAttendance += temp->attendance;

        if (temp->cgpa > highest)
            highest = temp->cgpa;

        if (temp->cgpa < lowest)
            lowest = temp->cgpa;

        if (temp->attendance < 75)
            atRisk++;

        count++;
        temp = temp->next;
    }

    printf("\n--- Academic Statistics ---\n");

    printf("Total Students: %d\n", count);
    printf("Average CGPA: %.2f\n", totalCgpa / count);
    printf("Highest CGPA: %.2f\n", highest);
    printf("Lowest CGPA: %.2f\n", lowest);
    printf("Average Attendance: %.2f%%\n",
           totalAttendance / count);
    printf("Below 75%% Attendance: %d\n", atRisk);
}

// Sort students by name
void sortByName() {
    int n, i, j;
    struct Student *temp;
    struct Student **arr;

    n = countStudents();

    if (n == 0) {
        printf("\nNo student records available!\n");
        return;
    }

    arr = (struct Student **)malloc(n * sizeof(struct Student *));

    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    temp = head;

    for (i = 0; i < n; i++) {
        arr[i] = temp;
        temp = temp->next;
    }

    // Bubble sort by name
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (strcmp(arr[j]->name, arr[j + 1]->name) > 0) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("\n--- Students Sorted By Name ---\n");

    for (i = 0; i < n; i++) {
        printf("\nRoll: %d", arr[i]->rollNo);
        printf("\nName: %s", arr[i]->name);
        printf("\nDepartment: %s", arr[i]->department);
        printf("\nSemester: %d", arr[i]->semester);
        printf("\nCGPA: %.2f", arr[i]->cgpa);
        printf("\nAttendance: %.2f%%\n", arr[i]->attendance);
    }

    free(arr);
}

// Free allocated memory
void freeMemory() {
    struct Student *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Main function
int main() {
    int choice;

    loadRecords();

    do {
        printf("\n====================================");
        printf("\n     STUDENT RECORD MANAGEMENT");
        printf("\n====================================");

        printf("\n1. Add Student");
        printf("\n2. Display All Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Merit List");
        printf("\n7. Eligibility List");
        printf("\n8. Academic Statistics");
        printf("\n9. Sort Students By Name");
        printf("\n0. Save and Exit");

        printf("\n\nEnter Your Choice: ");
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
                meritList();
                break;

            case 7:
                eligibilityList();
                break;

            case 8:
                statistics();
                break;

            case 9:
                sortByName();
                break;

            case 0:
                saveRecords();
                printf("\nRecords Saved Successfully!");
                printf("\nThank You!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 0);

    freeMemory();

    return 0;
}
