# Student GPA System

## 1. Problem Statement
This project extends Assignment #1 (**9. GPA**) into a console application that manages multiple students (ID, name, credits, and GPA), supports searching and sorting, computes total credits recursively, and saves/loads records using a text file (`bd2/data/students.txt`).

## 2. What Was Added Since Assignment #1
- Expanded from a single calculation into an interactive menu-driven console program (`while` + `switch`) managing an array of `Student` records.
- Added file persistence (`load_students` on start, `save_students` on exit) using `bd2/data/students.txt`.
- Added search by ID (`find_student_by_id`), sort by GPA (`sort_by_gpa`), and a recursive function (`sum_credits_recursive`) to calculate total credits.

## 3. Build and Run
Compile and run from the repository root using GCC:

```bash
gcc -Wall -Wextra -std=c11 bd2/main.c -o bd2/student_gpa
./bd2/student_gpa
