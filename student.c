#include "student.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_line(char *buffer, int size)
{
    for (;;) {
        if (fgets(buffer, size, stdin) == NULL) return 0;
        char *newline = strchr(buffer, '\n');
        if (newline != NULL) {
            *newline = '\0';
            return 1;
        }
        int ch = getchar();
        if (ch == '\n' || ch == EOF) return 1;
        while (ch != '\n' && ch != EOF) ch = getchar();
        printf("Input too long (maximum %d characters). Try again: ", size - 1);
    }
}

int read_int(const char *prompt, int *value)
{
    char line[128];
    for (;;) {
        printf("%s", prompt);
        if (!read_line(line, sizeof line)) return 0;
        char *end;
        errno = 0;
        long number = strtol(line, &end, 10);
        int has_number = end != line;
        while (isspace((unsigned char)*end)) end++;
        if (has_number && *end == '\0' && errno != ERANGE &&
            number >= INT_MIN && number <= INT_MAX) {
            *value = (int)number;
            return 1;
        }
        puts("Please enter a valid integer.");
    }
}

float read_grade(int number)
{
    char line[128];
    for (;;) {
        printf("Grade %d: ", number);
        /* NAN lets the caller cancel an incomplete operation at EOF. */
        if (!read_line(line, sizeof line)) return NAN;
        char *end;
        errno = 0;
        float grade = strtof(line, &end);
        int has_number = end != line;
        while (isspace((unsigned char)*end)) end++;
        if (!has_number || *end != '\0') {
            puts("Please enter a valid number.");
        } else if (errno == ERANGE || !isfinite(grade) || grade < 0 || grade > 100) {
            puts("Grade must be between 0 and 100.");
        } else {
            return grade;
        }
    }
}

float compute_average(const Student *s)
{
    float total = 0;
    for (int i = 0; i < NUM_GRADES; i++) total += s->grades[i];
    return total / NUM_GRADES;
}

Student *find_student(Student *list, int count, int id)
{
    for (Student *p = list; p < list + count; p++)
        if (p->id == id) return p;
    return NULL;
}

void add_student(Student *list, int *count)
{
    if (*count == MAX_STUDENTS) {
        puts("List is full!");
        return;
    }
    Student *s = list + *count;
    int id;
    if (!read_int("ID: ", &id)) return;
    if (find_student(list, *count, id) != NULL) {
        puts("ID already exists!");
        return;
    }
    s->id = id;
    for (;;) {
        printf("Name: ");
        if (!read_line(s->name, NAME_LEN)) return;
        int has_text = 0;
        for (const char *p = s->name; *p; p++)
            if (!isspace((unsigned char)*p)) has_text = 1;
        if (has_text) break;
        puts("Name cannot be empty.");
    }
    for (int i = 0; i < NUM_GRADES; i++) {
        float grade = read_grade(i + 1);
        if (!isfinite(grade)) return;
        s->grades[i] = grade;
    }
    s->average = compute_average(s);
    (*count)++;
    puts("Student added.");
}

void print_student(const Student *s)
{
    printf("%d  %-49s", s->id, s->name);
    for (int i = 0; i < NUM_GRADES; i++) printf("  %.2f", s->grades[i]);
    printf("  avg: %.2f\n", s->average);
}

void print_all(const Student *list, int count)
{
    if (count == 0) {
        puts("No students yet.");
        return;
    }
    for (const Student *p = list; p < list + count; p++) print_student(p);
}

void swap_students(Student *a, Student *b)
{
    Student temp = *a;
    *a = *b;
    *b = temp;
}

void sort_by_average(Student *list, int count)
{
    for (int pass = 0; pass < count - 1; pass++) {
        for (int i = 0; i < count - 1 - pass; i++) {
            if (list[i].average < list[i + 1].average)
                swap_students(list + i, list + i + 1);
        }
    }
}

void update_grades(Student *s)
{
    float grades[NUM_GRADES];
    for (int i = 0; i < NUM_GRADES; i++) {
        grades[i] = read_grade(i + 1);
        if (!isfinite(grades[i])) return;
    }
    for (int i = 0; i < NUM_GRADES; i++) s->grades[i] = grades[i];
    s->average = compute_average(s);
    puts("Grades updated.");
}

int delete_student(Student *list, int *count, int id)
{
    Student *s = find_student(list, *count, id);
    if (s == NULL) return 0;
    for (Student *p = s; p < list + *count - 1; p++) *p = *(p + 1);
    (*count)--;
    return 1;
}

void print_stats(const Student *list, int count)
{
    if (count == 0) {
        puts("No students yet.");
        return;
    }
    const Student *highest = list;
    const Student *lowest = list;
    float total = 0;
    for (const Student *p = list; p < list + count; p++) {
        if (p->average > highest->average) highest = p;
        if (p->average < lowest->average) lowest = p;
        total += p->average;
    }
    printf("Highest average: %.2f (%s)\n", highest->average, highest->name);
    printf("Lowest average: %.2f (%s)\n", lowest->average, lowest->name);
    printf("Class average: %.2f\n", total / count);
}
