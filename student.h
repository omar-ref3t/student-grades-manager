#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS 100
#define NAME_LEN 50
#define NUM_GRADES 3

typedef struct {
    int id;
    char name[NAME_LEN];
    float grades[NUM_GRADES];
    float average;
} Student;

void add_student(Student *list, int *count);
float compute_average(const Student *s);
void print_student(const Student *s);
void print_all(const Student *list, int count);
Student *find_student(Student *list, int count, int id);
void swap_students(Student *a, Student *b);
void sort_by_average(Student *list, int count);
void update_grades(Student *s);
int delete_student(Student *list, int *count, int id);
void print_stats(const Student *list, int count);
float read_grade(int number);
/* Shared input helpers: 0 means end of input. */
int read_line(char *buffer, int size);
int read_int(const char *prompt, int *value);

#endif
