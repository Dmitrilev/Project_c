#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_SUBJECT_NAME 50
#define MAX_SUBJECTS 20
#define FILENAME "student_grades.txt"
#define MIN_SCORE 0
#define MAX_SCORE 100

// Function prototypes
void clearInputBuffer(void);
int getValidInteger(int min, int max);
float getValidScore(void);
void getValidString(char* buffer, int maxLength, const char* prompt);
int calculateGrade(float score);
void printReport(const char* studentName, const char subjects[][MAX_SUBJECT_NAME],
    float scores[], int numSubjects, float average);
void writeReportToFile(const char* studentName, const char subjects[][MAX_SUBJECT_NAME],
    float scores[], int numSubjects, float average);

int main() {
    char studentName[MAX_NAME_LENGTH];
    int numSubjects;
    char subjects[MAX_SUBJECTS][MAX_SUBJECT_NAME];
    float scores[MAX_SUBJECTS];
    float totalScore = 0;
    float averageScore;

    printf("========================================\n");
    printf("  Welcome to the Student Grade Calculator!\n");
    printf("========================================\n\n");

    // Get student name
    getValidString(studentName, MAX_NAME_LENGTH, "Please enter your name");

    // Get number of subjects
    printf("\nHow many subjects do you want to calculate grades for? ");
    numSubjects = getValidInteger(1, MAX_SUBJECTS);

    // Get subject names and scores
    for (int i = 0; i < numSubjects; i++) {
        printf("\n--- Subject %d ---\n", i + 1);

        // Get subject name
        char prompt[MAX_SUBJECT_NAME + 20];
        sprintf(prompt, "Enter subject %d name", i + 1);
        getValidString(subjects[i], MAX_SUBJECT_NAME, prompt);

        // Get score
        printf("Enter your score for %s (%d-%d): ", subjects[i], MIN_SCORE, MAX_SCORE);
        scores[i] = getValidScore();

        totalScore += scores[i];
    }

    // Calculate average
    averageScore = totalScore / numSubjects;

    // Print report to screen
    printReport(studentName, subjects, scores, numSubjects, averageScore);

    // Write report to file
    writeReportToFile(studentName, subjects, scores, numSubjects, averageScore);

    printf("\nReport has been saved to '%s'\n", FILENAME);
    printf("\nThank you for using the Student Grade Calculator!\n");

    return 0;
}

/**
 * Clears the input buffer
 */
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * Gets a valid integer within specified range
 */
int getValidInteger(int min, int max) {
    int value;
    char term;

    while (1) {
        if (scanf("%d%c", &value, &term) != 2 || term != '\n') {
            printf("Error: Please enter a valid integer (%d-%d): ", min, max);
            clearInputBuffer();
        }
        else if (value < min || value > max) {
            printf("Error: Please enter a number between %d and %d: ", min, max);
        }
        else {
            return value;
        }
    }
}

/**
 * Gets a valid score between MIN_SCORE and MAX_SCORE
 */
float getValidScore() {
    float score;
    char term;
    int result;

    while (1) {
        result = scanf("%f%c", &score, &term);

        if (result != 2 || term != '\n') {
            printf("Error: Please enter a valid number (%d-%d): ", MIN_SCORE, MAX_SCORE);
            clearInputBuffer();
        }
        else if (score < MIN_SCORE || score > MAX_SCORE) {
            printf("Error: Score must be between %d and %d: ", MIN_SCORE, MAX_SCORE);
        }
        else {
            return score;
        }
    }
}

/**
 * Gets a valid string (not empty, within length limits)
 */
void getValidString(char* buffer, int maxLength, const char* prompt) {
    int valid = 0;

    while (!valid) {
        printf("%s: ", prompt);

        if (fgets(buffer, maxLength, stdin) == NULL) {
            printf("Error reading input. Please try again.\n");
            continue;
        }

        // Remove newline character if present
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
            len--;
        }

        // Check if string is empty or only whitespace
        if (len == 0) {
            printf("Error: Input cannot be empty. Please try again.\n");
            continue;
        }

        // Check if input was truncated (no newline found)
        if (len == maxLength - 1 && buffer[len - 1] != '\n') {
            printf("Error: Input too long (maximum %d characters). Please try again.\n", maxLength - 1);
            clearInputBuffer();
            continue;
        }

        valid = 1;
    }
}

/**
 * Calculates grade based on score using the grading scale
 * 5: 90-100, 4: 80-89, 3: 70-79, 2: 60-69, 1: 50-59, 0: Below 50
 */
int calculateGrade(float score) {
    if (score >= 90 && score <= 100) return 5;
    if (score >= 80 && score < 90) return 4;
    if (score >= 70 && score < 80) return 3;
    if (score >= 60 && score < 70) return 2;
    if (score >= 50 && score < 60) return 1;
    return 0;
}

/**
 * Prints the grade report to screen
 */
void printReport(const char* studentName, const char subjects[][MAX_SUBJECT_NAME],
    float scores[], int numSubjects, float average) {
    printf("\n");
    printf("-----------------------------------------\n");
    printf("Student: %s\n", studentName);
    printf("-----------------------------------------\n");
    printf("%-25s %-10s %-5s\n", "Subject", "Score", "Grade");
    printf("-----------------------------------------\n");

    for (int i = 0; i < numSubjects; i++) {
        int grade = calculateGrade(scores[i]);
        printf("%-25s %6.1f%% %8d\n", subjects[i], scores[i], grade);
    }

    printf("-----------------------------------------\n");
    printf("Average Grade: %.2f\n", average);
    printf("-----------------------------------------\n");
}

/**
 * Writes the grade report to a file
 */
void writeReportToFile(const char* studentName, const char subjects[][MAX_SUBJECT_NAME],
    float scores[], int numSubjects, float average) {
    FILE* file = fopen(FILENAME, "w");

    if (file == NULL) {
        printf("Error: Could not create output file '%s'\n", FILENAME);
        return;
    }

    fprintf(file, "-----------------------------------------\n");
    fprintf(file, "Student: %s\n", studentName);
    fprintf(file, "-----------------------------------------\n");
    fprintf(file, "%-25s %-10s %-5s\n", "Subject", "Score", "Grade");
    fprintf(file, "-----------------------------------------\n");

    for (int i = 0; i < numSubjects; i++) {
        int grade = calculateGrade(scores[i]);
        fprintf(file, "%-25s %6.1f%% %8d\n", subjects[i], scores[i], grade);
    }

    fprintf(file, "-----------------------------------------\n");
    fprintf(file, "Average Grade: %.2f\n", average);
    fprintf(file, "-----------------------------------------\n");

    fclose(file);
}