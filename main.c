/*
 * GradeMate - Student SGPA and CGPA Calculator
 * A beginner-friendly C99 console application.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEMESTERS 10
#define MAX_SUBJECTS 20
#define NAME_LENGTH 60
#define INPUT_LENGTH 100
#define MAX_CREDITS 1000

/* Each subject keeps the entered information and its converted grade points. */
typedef struct {
    char name[NAME_LENGTH];
    int credits;
    char grade[3];
    int gradePoints;
} Subject;

/* One semester contains a name, a subject list, and its calculated totals. */
typedef struct {
    char name[NAME_LENGTH];
    int subjectCount;
    Subject subjects[MAX_SUBJECTS];
    int totalCredits;
    int weightedGradePoints;
    float sgpa;
} Semester;

Semester semesters[MAX_SEMESTERS];
int semesterCount = 0;

void displayMenu(void);
int readLine(const char prompt[], char text[], int size);
int readInteger(const char prompt[], int minimum, int maximum);
void trimSpaces(char text[]);
int hasText(const char text[]);
void readName(const char prompt[], char name[], int size);
int getGradePoint(char grade[], int *gradePoints);
void enterSemesterDetails(void);
void calculateSGPA(Semester *semester);
float calculateCGPA(int *totalCredits, int *weightedGradePoints);
float calculatePercentage(float cgpa);
void displaySemesterSGPAs(void);
void displayOverallResults(void);
int countBacklogs(void);
void displayBacklogs(void);
void displayAcademicReport(void);

/* Read one complete line. A long line is discarded so it cannot affect the next prompt. */
int readLine(const char prompt[], char text[], int size) {
    int length;
    int character;

    printf("%s", prompt);
    if (fgets(text, size, stdin) == NULL) {
        printf("\nInput ended. Goodbye!\n");
        exit(0);
    }

    length = (int)strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    } else if (!feof(stdin)) {
        while ((character = getchar()) != '\n' && character != EOF) {
            /* Discard the rest of an overlong input line. */
        }
        printf("Input is too long. Please try again.\n");
        return 0;
    }

    return 1;
}

/* Read an integer in a requested range and keep asking until it is valid. */
int readInteger(const char prompt[], int minimum, int maximum) {
    char input[INPUT_LENGTH];
    char extraCharacter;
    int value;

    while (1) {
        if (!readLine(prompt, input, INPUT_LENGTH)) {
            continue;
        }

        if (sscanf(input, "%d %c", &value, &extraCharacter) != 1) {
            printf("Please enter a whole number.\n");
        } else if (value < minimum || value > maximum) {
            printf("Enter a value from %d to %d.\n", minimum, maximum);
        } else {
            return value;
        }
    }
}

/* Remove spaces at the beginning and end of a string. */
void trimSpaces(char text[]) {
    int first = 0;
    int last = (int)strlen(text) - 1;
    int index;

    while (text[first] != '\0' && isspace((unsigned char)text[first])) {
        first++;
    }
    while (last >= first && isspace((unsigned char)text[last])) {
        last--;
    }

    for (index = 0; first + index <= last; index++) {
        text[index] = text[first + index];
    }
    text[index] = '\0';
}

/* Return 1 if a string contains something other than whitespace. */
int hasText(const char text[]) {
    int index;

    for (index = 0; text[index] != '\0'; index++) {
        if (!isspace((unsigned char)text[index])) {
            return 1;
        }
    }
    return 0;
}

/* Ask for a name and reject blank or whitespace-only entries. */
void readName(const char prompt[], char name[], int size) {
    while (1) {
        if (!readLine(prompt, name, size)) {
            continue;
        }
        trimSpaces(name);
        if (!hasText(name)) {
            printf("Name cannot be empty. Please try again.\n");
        } else {
            return;
        }
    }
}

/* Convert a letter grade to points. Grades are accepted in either case. */
int getGradePoint(char grade[], int *gradePoints) {
    int index;

    for (index = 0; grade[index] != '\0'; index++) {
        grade[index] = (char)toupper((unsigned char)grade[index]);
    }

    if (strcmp(grade, "O") == 0) {
        *gradePoints = 10;
    } else if (strcmp(grade, "A+") == 0) {
        *gradePoints = 9;
    } else if (strcmp(grade, "A") == 0) {
        *gradePoints = 8;
    } else if (strcmp(grade, "B+") == 0) {
        *gradePoints = 7;
    } else if (strcmp(grade, "B") == 0) {
        *gradePoints = 6;
    } else if (strcmp(grade, "C") == 0) {
        *gradePoints = 5;
    } else if (strcmp(grade, "P") == 0) {
        *gradePoints = 4;
    } else if (strcmp(grade, "F") == 0) {
        *gradePoints = 0;
    } else {
        return 0;
    }

    return 1;
}

/* Calculate one semester's credit total, weighted points, and SGPA. */
void calculateSGPA(Semester *semester) {
    int index;

    semester->totalCredits = 0;
    semester->weightedGradePoints = 0;

    for (index = 0; index < semester->subjectCount; index++) {
        semester->totalCredits += semester->subjects[index].credits;
        semester->weightedGradePoints +=
            semester->subjects[index].credits * semester->subjects[index].gradePoints;
    }

    if (semester->totalCredits > 0) {
        semester->sgpa = (float)semester->weightedGradePoints / semester->totalCredits;
    } else {
        semester->sgpa = 0.0f;
    }
}

/* Calculate CGPA from every subject, not by averaging semester SGPAs. */
float calculateCGPA(int *totalCredits, int *weightedGradePoints) {
    int semesterIndex;
    int subjectIndex;

    *totalCredits = 0;
    *weightedGradePoints = 0;

    for (semesterIndex = 0; semesterIndex < semesterCount; semesterIndex++) {
        for (subjectIndex = 0;
             subjectIndex < semesters[semesterIndex].subjectCount;
             subjectIndex++) {
            Subject subject = semesters[semesterIndex].subjects[subjectIndex];
            *totalCredits += subject.credits;
            *weightedGradePoints += subject.credits * subject.gradePoints;
        }
    }

    if (*totalCredits == 0) {
        return 0.0f;
    }
    return (float)*weightedGradePoints / *totalCredits;
}

/* Convert CGPA to percentage using the multiplier required by the project. */
float calculatePercentage(float cgpa) {
    return cgpa * 9.5f;
}

/* Add one or more semesters. The user may call this menu item again later. */
void enterSemesterDetails(void) {
    int remainingSemesters = MAX_SEMESTERS - semesterCount;
    int semestersToEnter;
    int semesterOffset;

    if (remainingSemesters == 0) {
        printf("\nThe maximum of %d semesters has already been reached.\n", MAX_SEMESTERS);
        return;
    }

    printf("\nThere is room for %d more semester(s).\n", remainingSemesters);
    semestersToEnter = readInteger("How many semesters would you like to enter? ", 1, remainingSemesters);

    for (semesterOffset = 0; semesterOffset < semestersToEnter; semesterOffset++) {
        int semesterIndex = semesterCount;
        int subjectIndex;
        Semester *semester = &semesters[semesterIndex];

        printf("\n--- Semester %d of this entry ---\n", semesterOffset + 1);
        readName("Enter semester name (example: Semester 1): ", semester->name, NAME_LENGTH);
        semester->subjectCount = readInteger("Number of subjects: ", 1, MAX_SUBJECTS);

        for (subjectIndex = 0; subjectIndex < semester->subjectCount; subjectIndex++) {
            Subject *subject = &semester->subjects[subjectIndex];
            char gradeInput[INPUT_LENGTH];
            int validGrade;

            printf("\nSubject %d of %d\n", subjectIndex + 1, semester->subjectCount);
            readName("Subject name: ", subject->name, NAME_LENGTH);
            subject->credits = readInteger("Credits (positive whole number): ", 1, MAX_CREDITS);

            do {
                if (!readLine("Letter grade (O, A+, A, B+, B, C, P, F): ", gradeInput, INPUT_LENGTH)) {
                    validGrade = 0;
                    continue;
                }
                trimSpaces(gradeInput);
                validGrade = getGradePoint(gradeInput, &subject->gradePoints);
                if (!validGrade) {
                    printf("Invalid grade. Please enter O, A+, A, B+, B, C, P, or F.\n");
                }
            } while (!validGrade);

            strcpy(subject->grade, gradeInput);
        }

        calculateSGPA(semester);
        semesterCount++;
        printf("Saved %s. SGPA: %.4f\n", semester->name, semester->sgpa);
    }
}

/* Display one row for each semester that has been entered. */
void displaySemesterSGPAs(void) {
    int index;

    if (semesterCount == 0) {
        printf("\nNo semester data yet. Choose option 1 to enter subjects.\n");
        return;
    }

    printf("\n+----------------------+--------------+-----------------+----------+\n");
    printf("| %-20s | %-12s | %-15s | %-8s |\n", "SEMESTER", "CREDITS", "WEIGHTED POINTS", "SGPA");
    printf("+----------------------+--------------+-----------------+----------+\n");
    for (index = 0; index < semesterCount; index++) {
        printf("| %-20.20s | %12d | %15d | %8.4f |\n",
               semesters[index].name,
               semesters[index].totalCredits,
               semesters[index].weightedGradePoints,
               semesters[index].sgpa);
    }
    printf("+----------------------+--------------+-----------------+----------+\n");
}

/* Display credit-weighted CGPA and its percentage conversion. */
void displayOverallResults(void) {
    int totalCredits;
    int weightedGradePoints;
    float cgpa;

    if (semesterCount == 0) {
        printf("\nNo subjects entered yet. Results are not available.\n");
        return;
    }

    cgpa = calculateCGPA(&totalCredits, &weightedGradePoints);
    if (totalCredits == 0) {
        printf("\nNo valid credits are available for calculation.\n");
        return;
    }

    printf("\n================ OVERALL RESULTS ================\n");
    printf("Semesters entered       : %d\n", semesterCount);
    printf("Cumulative credits      : %d\n", totalCredits);
    printf("Weighted grade points   : %d\n", weightedGradePoints);
    printf("CGPA                    : %.4f\n", cgpa);
    printf("Percentage (CGPA x 9.5): %.2f%%\n", calculatePercentage(cgpa));
    printf("==================================================\n");
}

/* Count all F grades across all entered semesters. */
int countBacklogs(void) {
    int semesterIndex;
    int subjectIndex;
    int backlogCount = 0;

    for (semesterIndex = 0; semesterIndex < semesterCount; semesterIndex++) {
        for (subjectIndex = 0;
             subjectIndex < semesters[semesterIndex].subjectCount;
             subjectIndex++) {
            if (strcmp(semesters[semesterIndex].subjects[subjectIndex].grade, "F") == 0) {
                backlogCount++;
            }
        }
    }
    return backlogCount;
}

/* Print the name and semester for every subject with grade F. */
void displayBacklogs(void) {
    int semesterIndex;
    int subjectIndex;
    int backlogCount = countBacklogs();

    printf("\n================ BACKLOG REPORT ================\n");
    printf("Active backlog count: %d\n", backlogCount);
    if (backlogCount == 0) {
        printf("No F grades found. Great work!\n");
    } else {
        printf("%-30s %-24s %s\n", "SUBJECT", "SEMESTER", "CREDITS");
        printf("---------------------------------------------------------------\n");
        for (semesterIndex = 0; semesterIndex < semesterCount; semesterIndex++) {
            for (subjectIndex = 0;
                 subjectIndex < semesters[semesterIndex].subjectCount;
                 subjectIndex++) {
                Subject subject = semesters[semesterIndex].subjects[subjectIndex];
                if (strcmp(subject.grade, "F") == 0) {
                    printf("%-30.30s %-24.24s %d\n",
                           subject.name, semesters[semesterIndex].name, subject.credits);
                }
            }
        }
    }
    printf("=================================================\n");
}

/* Print subject details first, followed by all semester and overall results. */
void displayAcademicReport(void) {
    int semesterIndex;
    int subjectIndex;

    if (semesterCount == 0) {
        printf("\nNo academic data yet. Choose option 1 to enter semester details.\n");
        return;
    }

    printf("\n===============================================================\n");
    printf("                    GRADEMATE ACADEMIC REPORT                  \n");
    printf("===============================================================\n");

    for (semesterIndex = 0; semesterIndex < semesterCount; semesterIndex++) {
        Semester semester = semesters[semesterIndex];
        printf("\n%s\n", semester.name);
        printf("%-30s %-8s %-8s %-12s\n", "SUBJECT", "CREDITS", "GRADE", "POINTS");
        printf("---------------------------------------------------------------\n");
        for (subjectIndex = 0; subjectIndex < semester.subjectCount; subjectIndex++) {
            Subject subject = semester.subjects[subjectIndex];
            printf("%-30.30s %-8d %-8s %-12d\n",
                   subject.name, subject.credits, subject.grade, subject.gradePoints);
        }
        printf("Semester credits: %d | Weighted points: %d | SGPA: %.4f\n",
               semester.totalCredits, semester.weightedGradePoints, semester.sgpa);
    }

    displayOverallResults();
    displayBacklogs();
    printf("\nFormula reminder: SGPA/CGPA use credit-weighted grade points.\n");
}

/* Show the menu and direct the user's choice to the matching function. */
void displayMenu(void) {
    int choice;

    do {
        printf("\n+--------------------------------------------------+\n");
        printf("|       GRADEMATE - SGPA & CGPA CALCULATOR        |\n");
        printf("+--------------------------------------------------+\n");
        printf("| 1. Enter Semester Details                       |\n");
        printf("| 2. View Semester-wise SGPA                      |\n");
        printf("| 3. View Overall CGPA and Percentage             |\n");
        printf("| 4. View Backlog Report                          |\n");
        printf("| 5. View Complete Academic Report                |\n");
        printf("| 6. Exit                                         |\n");
        printf("+--------------------------------------------------+\n");

        choice = readInteger("Choose an option (1-6): ", 1, 6);

        switch (choice) {
            case 1:
                enterSemesterDetails();
                break;
            case 2:
                displaySemesterSGPAs();
                break;
            case 3:
                displayOverallResults();
                break;
            case 4:
                displayBacklogs();
                break;
            case 5:
                displayAcademicReport();
                break;
            case 6:
                printf("\nThank you for using GradeMate. Goodbye!\n");
                break;
        }
    } while (choice != 6);
}

int main(void) {
    printf("Welcome to GradeMate - Student SGPA & CGPA Calculator\n");
    printf("Store semester results and calculate your academic progress.\n");
    displayMenu();
    return 0;
}
