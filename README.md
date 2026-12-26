# Student Attendance File Logger in C

A C program for tracking student attendance using structures, pointers, and file handling.

## What It Does
- Loads student roll numbers, names, and previous class counts from `roster.txt`.
- Lets the instructor mark each student Present (`P`) or Absent (`A`) for a given date.
- Calculates each student's overall attendance percentage using a pointer function.
- Updates `roster.txt` to save cumulative attendance across multiple days.
- Generates a dated attendance report in `attendance_report.txt`.

## Files
- `Student-Attendance-File-Logger.c` — Main C source code
- `roster.txt` — Input student list (`rollNo name totalClasses attendedClasses`)

## How to Run
```bash
gcc Student-Attendance-File-Logger.c -o attendance
./attendance
