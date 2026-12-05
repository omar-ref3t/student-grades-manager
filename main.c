#include "student.h"
#include <stdio.h>

int main(void)
{
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;
    for (;;) {
        puts("\n===== Student Manager =====\n"
             "1. Add student\n2. Show all students\n3. Find student by ID\n"
             "4. Sort by average\n5. Update student grades\n"
             "6. Delete student\n7. Class statistics\n0. Exit");
        if (!read_int("Choice: ", &choice)) break;
        int id;
        Student *found;
        switch (choice) {
        case 1:
            add_student(students, &count);
            break;
        case 2:
            print_all(students, count);
            break;
        case 3:
            if (!read_int("Enter ID: ", &id)) break;
            found = find_student(students, count, id);
            if (found != NULL) print_student(found);
            else puts("Not found.");
            break;
        case 4:
            sort_by_average(students, count);
            puts("Sorted.");
            print_all(students, count);
            break;
        case 5:
            if (!read_int("Enter ID: ", &id)) break;
            found = find_student(students, count, id);
            if (found != NULL) update_grades(found);
            else puts("Not found.");
            break;
        case 6:
            if (!read_int("Enter ID: ", &id)) break;
            puts(delete_student(students, &count, id) ? "Student deleted." : "Not found.");
            break;
        case 7:
            print_stats(students, count);
            break;
        case 0:
            puts("Bye!");
            return 0;
        default:
            puts("Invalid choice.");
        }
    }
    puts("\nBye!");
    return 0;
}
