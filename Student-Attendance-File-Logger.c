#include <stdio.h>

#define MAX_STUDENTS 100

struct Attendance {
    int rollNo;
    char name[50];
    int present;
    int totalClasses;
    int attendedClasses;
};

int loadRoster(struct Attendance students[]) {
    FILE *file = fopen("roster.txt", "r");
    int count = 0;

    if (file == NULL) {
        printf("Cannot open roster.txt.\n");
        return 0;
    }

    while (count < MAX_STUDENTS &&
           fscanf(file, "%d %49s %d %d",
                  &students[count].rollNo,
                  students[count].name,
                  &students[count].totalClasses,
                  &students[count].attendedClasses) == 4) {
        students[count].present = 0;
        count++;
    }

    fclose(file);
    return count;
}

void markAttendance(struct Attendance students[], int count) {
    int i;
    char answer;

    for (i = 0; i < count; i++) {
        printf("%d %s present? (P/A): ",
               students[i].rollNo, students[i].name);
        scanf(" %c", &answer);

        students[i].totalClasses++;
        if (answer == 'P' || answer == 'p') {
            students[i].present = 1;
            students[i].attendedClasses++;
        } else {
            students[i].present = 0;
        }
    }
}

float attendancePercent(struct Attendance *student) {
    if (student->totalClasses == 0)
        return 0;

    return (float)student->attendedClasses * 100 /
           student->totalClasses;
}

void saveRoster(struct Attendance students[], int count) {
    FILE *file = fopen("roster.txt", "w");
    int i;

    if (file == NULL) {
        printf("Cannot save roster.txt.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(file, "%d %s %d %d\n",
                students[i].rollNo,
                students[i].name,
                students[i].totalClasses,
                students[i].attendedClasses);
    }

    fclose(file);
}

void saveReport(struct Attendance students[], int count, char date[]) {
    FILE *file = fopen("attendance_report.txt", "w");
    int i;

    if (file == NULL) {
        printf("Cannot save attendance_report.txt.\n");
        return;
    }

    fprintf(file, "Attendance Report - %s\n\n", date);
    fprintf(file, "Roll No  Name  Status  Percentage\n");

    for (i = 0; i < count; i++) {
        fprintf(file, "%d  %s  %s  %.2f%%\n",
                students[i].rollNo,
                students[i].name,
                students[i].present ? "Present" : "Absent",
                attendancePercent(&students[i]));
    }

    fclose(file);
}

int main() {
    struct Attendance students[MAX_STUDENTS];
    char date[20];
    int count;
    int i;

    count = loadRoster(students);
    if (count == 0) {
        printf("No students loaded. Check roster.txt.\n");
        return 1;
    }

    printf("Enter date (DD-MM-YYYY): ");
    scanf("%19s", date);

    markAttendance(students, count);

    printf("\nAttendance summary for %s\n", date);
    for (i = 0; i < count; i++) {
        printf("%d %s: %s, %.2f%% overall\n",
               students[i].rollNo,
               students[i].name,
               students[i].present ? "Present" : "Absent",
               attendancePercent(&students[i]));
    }

    saveRoster(students, count);
    saveReport(students, count, date);

    printf("Saved roster.txt and attendance_report.txt.\n");
    return 0;
}