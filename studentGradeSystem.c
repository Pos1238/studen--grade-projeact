#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 50
#define MAX_NAME_LENGTH 50
#define FILENAME "students.dat"

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    float math;
    float english;
    float science;
    float average;
    char grade;
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;

void clearBuffer() {
    int c;
    while ((c = getchar()) == '\n' && c == EOF);
}

char calculateGrade(float avg) {
    if (avg >= 80) return 'A';
    else if (avg >= 70) return 'B';
    else if (avg >= 60) return 'C';
    else if (avg >= 50) return 'D';
    else if (avg >= 49) return 'I';
    else return 'F';
}

void saveToFile() {
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("Cannot save file!\n");
        return;
    }
    fwrite(&studentCount, sizeof(int), 1, file);
    fwrite(students, sizeof(Student), studentCount, file);
    fclose(file);
}

void loadFromFile() {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        return;
    }
    fread(&studentCount, sizeof(int), 1, file);
    fread(students, sizeof(Student), studentCount, file);
    fclose(file);
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Cannot add more students!\n");
        return;
    }
    
    Student s;
    s.id = studentCount + 1;
    
    printf("\n--- Add New Student ---\n");
    printf("Student Name: ");
    fgets(s.name, MAX_NAME_LENGTH, stdin);
    s.name[strcspn(s.name, "\n")] = 0;
    
    printf("Math Score: ");
    scanf("%f", &s.math);
    
    printf("English Score: ");
    scanf("%f", &s.english);
    
    printf("Science Score: ");
    scanf("%f", &s.science);
    clearBuffer();
    
   
   
    
    s.average = (s.math + s.english + s.science  ) / 3.0;
    s.grade = calculateGrade(s.average);
    
    students[studentCount++] = s;
    saveToFile();
    
    printf("\nStudent added successfully!\n");
    printf("ID: %d | Average: %.2f | Grade: %c\n", s.id, s.average, s.grade);
}

void displayAllStudents() {
    int i;
    
    if (studentCount == 0) {
        printf("\nNo students in the system\n");
        return;
    }
    
    printf("\n--- All Students ---\n");
    printf("%-5s %-20s %-8s %-8s %-8s %-8s  %-6s\n", 
           "ID", "Name", "Math", "English", "Science",  "Average", "Grade");
    printf("------------------------------------------------------------------------\n");
    
    for (i = 0; i < studentCount; i++) {
        Student s = students[i];
        printf("%-5d %-20s %-8.2f %-8.2f %-8.2f %-8.2f  %-6c\n",
               s.id, s.name, s.math, s.english, s.science,  s.average, s.grade);
    }
}

void searchStudent() {
    char searchName[MAX_NAME_LENGTH];
    int found = 0;
    int i;
    
    printf("\nEnter student name to search: ");
    fgets(searchName, MAX_NAME_LENGTH, stdin);
    searchName[strcspn(searchName, "\n")] = 0;
    
    printf("\n--- Search Results ---\n");
    
    for (i = 0; i < studentCount; i++) {
        if (strstr(students[i].name, searchName) != NULL) {
            Student s = students[i];
            printf("\nID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Math: %.2f | English: %.2f | Science: %.2f ", 
                   s.math, s.english, s.science  );
            printf("Average: %.2f | Grade: %c\n", s.average, s.grade);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No student found!\n");
    }
}

void displayStatistics() {
    int i;
    float totalAvg = 0;
    int gradeA = 0, gradeB = 0, gradeC = 0, gradeD = 0, gradeI = 0, gradeF = 0;
    float highest;
    float lowest;
    int highestIdx = 0, lowestIdx = 0;
    
    if (studentCount == 0) {
        printf("\nNo data available\n");
        return;
    }
    
    highest = students[0].average;
    lowest = students[0].average;
    
    for (i = 0; i < studentCount; i++) {
        totalAvg += students[i].average;
        
        if (students[i].average > highest) {
            highest = students[i].average;
            highestIdx = i;
        }
        if (students[i].average < lowest) {
            lowest = students[i].average;
            lowestIdx = i;
        }
        
        switch (students[i].grade) {
            case 'A': gradeA++; break;
            case 'B': gradeB++; break;
            case 'C': gradeC++; break;
            case 'D': gradeD++; break;
			case 'F': gradeF++; break;
        }
    }
    
    printf("\n--- Class Statistics ---\n");
    printf("Total Students: %d\n", studentCount);
    printf("Class Average: %.2f\n", totalAvg / studentCount);
    printf("\nHighest Score: %.2f (%s)\n", highest, students[highestIdx].name);
    printf("Lowest Score: %.2f (%s)\n", lowest, students[lowestIdx].name);
    printf("\nGrade Distribution:\n");
    printf("  Grade A: %d students\n", gradeA);
    printf("  Grade B: %d students\n", gradeB);
    printf("  Grade C: %d students\n", gradeC);
    printf("  Grade D: %d students\n", gradeD);
    printf("  Grade F: %d students\n", gradeF);
}

void deleteStudent() {
    int id;
    int found = -1;
    int i;
    char confirm;
    
    printf("\nEnter student ID to delete: ");
    scanf("%d", &id);
    clearBuffer();
    
    for (i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            found = i;
            break;
        }
    }
    
    if (found == -1) {
        printf("Student ID not found!\n");
        return;
    }
    
    printf("Delete student: %s? (y/n): ", students[found].name);
    scanf(" %c", &confirm);
    clearBuffer();
    
    if (confirm == 'y' || confirm == 'Y') {
        for (i = found; i < studentCount - 1; i++) {
            students[i] = students[i + 1];
        }
        studentCount--;
        saveToFile();
        printf("Student deleted successfully!\n");
    } else {
        printf("Deletion cancelled.\n");
    }
}

void displayMenu() {
    printf("\n========================================\n");
    printf("   Student Grade Management System\n");
    printf("========================================\n");
    printf("  1. Add New Student\n");
    printf("  2. View All Students\n");
    printf("  3. Search Student\n");
    printf("  4. View Statistics\n");
    printf("  5. Delete Student\n");
    printf("  6. Exit Program\n");
    printf("----------------------------------------\n");
    printf("Select option: ");
}

void addSampleData() {
    Student s;
    
    /* Sample Student 1 */
    s.id = studentCount + 1;
    strcpy(s.name, "John Smith");
    s.math = 85; s.english = 90; s.science = 88; 
    s.average = (s.math + s.english + s.science ) / 3.0;
    s.grade = calculateGrade(s.average);
    students[studentCount++] = s;
    
    /* Sample Student 2 */
    s.id = studentCount + 1;
    strcpy(s.name, "Sarah Johnson");
    s.math = 78; s.english = 82; s.science = 75;
    s.average = (s.math + s.english + s.science ) / 3.0;
    s.grade = calculateGrade(s.average);
    students[studentCount++] = s;
    
    /* Sample Student 3 */
    s.id = studentCount + 1;
    strcpy(s.name, "Mike Davis");
    s.math = 92; s.english = 88; s.science = 95; 
    s.average = (s.math + s.english + s.science ) / 3.0;
    s.grade = calculateGrade(s.average);
    students[studentCount++] = s;
    
    /* Sample Student 4 */
    s.id = studentCount + 1;
    strcpy(s.name, "Nuk Nik");
    s.math = 92; s.english = 88; s.science = 95; ;
    s.average = (s.math + s.english + s.science ) / 3.0;
    s.grade = calculateGrade(s.average);
    students[studentCount++] = s;
    
    /* Sample Student 5 */
    s.id = studentCount + 1;
    strcpy(s.name, "Pos retrun");
    s.math = 92; s.english = 88; s.science = 95; ;
    s.average = (s.math + s.english + s.science ) / 3.0;
    s.grade = calculateGrade(s.average);
    students[studentCount++] = s;
    
    
    saveToFile();
    printf("Added 5 sample students!\n");
    
}

int main() {
    int choice;
    
    loadFromFile();
    
    printf("\nWelcome to Student Grade Management System\n");
    printf("Loaded %d student(s) from database\n", studentCount);
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        clearBuffer();
        
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayAllStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                displayStatistics();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                printf("\nThank you for using the system. Goodbye!\n");
                return 0;
            default:
                printf("\nInvalid option! Please try again.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
    }
    
    return 0;
}

