/*
 * CodeAlpha C Programming Internship
 * Task 3: High - Student Management System
 *
 * Menu-driven C program to Add, Display, Search, Update, and Delete
 * student records using structures and binary file handling.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "students.dat"
#define TEMP_FILE "students.tmp"
#define MAX_STR 64

typedef struct {
    int roll_no;
    char name[MAX_STR];
    int age;
    char course[MAX_STR];
    float marks;
} Student;

static int read_line(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (!fgets(buffer, (int)size, stdin)) {
        return 0;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    return 1;
}

static int read_int(const char *prompt, int *out) {
    char buf[64];
    char extra;
    while (1) {
        if (!read_line(prompt, buf, sizeof(buf))) {
            return 0;
        }
        if (sscanf(buf, " %d %c", out, &extra) == 1) {
            return 1;
        }
        printf("Invalid input. Please enter a whole number.\n");
    }
}

static int read_float(const char *prompt, float *out) {
    char buf[64];
    char extra;
    while (1) {
        if (!read_line(prompt, buf, sizeof(buf))) {
            return 0;
        }
        if (sscanf(buf, " %f %c", out, &extra) == 1) {
            return 1;
        }
        printf("Invalid input. Please enter a valid number.\n");
    }
}

static int read_nonempty_string(const char *prompt, char *out, size_t size) {
    while (1) {
        if (!read_line(prompt, out, size)) {
            return 0;
        }
        if (out[0] != '\0') {
            return 1;
        }
        printf("This field cannot be empty.\n");
    }
}

static int student_exists(int roll_no) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        return 0;
    }
    Student s;
    int found = 0;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll_no == roll_no) {
            found = 1;
            break;
        }
    }
    fclose(fp);
    return found;
}

static int add_student(void) {
    Student s;
    memset(&s, 0, sizeof(s));

    printf("\n--- Add Student Record ---\n");
    if (!read_int("Enter Roll Number: ", &s.roll_no)) {
        return 0;
    }
    if (s.roll_no <= 0) {
        printf("Error: Roll number must be a positive integer.\n");
        return 1;
    }
    if (student_exists(s.roll_no)) {
        printf("Error: A student with Roll Number %d already exists.\n", s.roll_no);
        return 1;
    }

    if (!read_nonempty_string("Enter Full Name: ", s.name, sizeof(s.name))) {
        return 0;
    }
    if (!read_int("Enter Age: ", &s.age)) {
        return 0;
    }
    if (s.age <= 0 || s.age > 120) {
        printf("Error: Age must be between 1 and 120.\n");
        return 1;
    }
    if (!read_nonempty_string("Enter Course: ", s.course, sizeof(s.course))) {
        return 0;
    }
    if (!read_float("Enter Marks (0-100): ", &s.marks)) {
        return 0;
    }
    if (s.marks < 0.0f || s.marks > 100.0f) {
        printf("Error: Marks must be between 0 and 100.\n");
        return 1;
    }

    FILE *fp = fopen(DATA_FILE, "ab");
    if (!fp) {
        perror("Error opening data file");
        return 1;
    }

    if (fwrite(&s, sizeof(Student), 1, fp) == 1) {
        printf("Student record added successfully.\n");
    } else {
        perror("Error writing student record");
    }

    fclose(fp);
    return 1;
}

static void print_student_header(void) {
    printf("\n%-8s %-24s %-5s %-18s %-7s\n", "Roll No", "Name", "Age", "Course", "Marks");
    printf("--------------------------------------------------------------------\n");
}

static void print_student_row(const Student *s) {
    printf("%-8d %-24.24s %-5d %-18.18s %6.2f\n",
           s->roll_no, s->name, s->age, s->course, s->marks);
}

static void display_all_students(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("\nNo student records found.\n");
        return;
    }

    Student s;
    int count = 0;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (count == 0) {
            print_student_header();
        }
        print_student_row(&s);
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("\nNo student records found.\n");
    } else {
        printf("--------------------------------------------------------------------\n");
        printf("Total records: %d\n", count);
    }
}

static int search_student(void) {
    int roll_no;
    printf("\n--- Search Student Record ---\n");
    if (!read_int("Enter Roll Number to search: ", &roll_no)) {
        return 0;
    }

    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("No student records found.\n");
        return 1;
    }

    Student s;
    int found = 0;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll_no == roll_no) {
            print_student_header();
            print_student_row(&s);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found) {
        printf("Student with Roll Number %d not found.\n", roll_no);
    }
    return 1;
}

static int update_student(void) {
    int roll_no;
    printf("\n--- Update Student Record ---\n");
    if (!read_int("Enter Roll Number to update: ", &roll_no)) {
        return 0;
    }

    FILE *fp = fopen(DATA_FILE, "rb+");
    if (!fp) {
        printf("No student records found.\n");
        return 1;
    }

    Student s;
    int found = 0;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll_no == roll_no) {
            found = 1;
            printf("Current record:\n");
            print_student_header();
            print_student_row(&s);

            printf("\nEnter new details:\n");
            if (!read_nonempty_string("New Full Name: ", s.name, sizeof(s.name))) {
                fclose(fp);
                return 0;
            }
            if (!read_int("New Age: ", &s.age)) {
                fclose(fp);
                return 0;
            }
            if (s.age <= 0 || s.age > 120) {
                printf("Error: Age must be between 1 and 120. Update cancelled.\n");
                fclose(fp);
                return 1;
            }
            if (!read_nonempty_string("New Course: ", s.course, sizeof(s.course))) {
                fclose(fp);
                return 0;
            }
            if (!read_float("New Marks (0-100): ", &s.marks)) {
                fclose(fp);
                return 0;
            }
            if (s.marks < 0.0f || s.marks > 100.0f) {
                printf("Error: Marks must be between 0 and 100. Update cancelled.\n");
                fclose(fp);
                return 1;
            }

            if (fseek(fp, -(long)sizeof(Student), SEEK_CUR) != 0) {
                perror("Error seeking file");
                fclose(fp);
                return 1;
            }
            if (fwrite(&s, sizeof(Student), 1, fp) == 1) {
                printf("Student record updated successfully.\n");
            } else {
                perror("Error updating student record");
            }
            break;
        }
    }

    fclose(fp);
    if (!found) {
        printf("Student with Roll Number %d not found.\n", roll_no);
    }
    return 1;
}

static int delete_student(void) {
    int roll_no;
    printf("\n--- Delete Student Record ---\n");
    if (!read_int("Enter Roll Number to delete: ", &roll_no)) {
        return 0;
    }

    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("No student records found.\n");
        return 1;
    }

    FILE *tmp = fopen(TEMP_FILE, "wb");
    if (!tmp) {
        perror("Error creating temporary file");
        fclose(fp);
        return 1;
    }

    Student s;
    int found = 0;
    int write_ok = 1;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll_no == roll_no) {
            found = 1;
            continue;
        }
        if (fwrite(&s, sizeof(Student), 1, tmp) != 1) {
            write_ok = 0;
            break;
        }
    }

    fclose(fp);
    fclose(tmp);

    if (!write_ok) {
        perror("Error writing temporary file");
        remove(TEMP_FILE);
        return 1;
    }

    if (!found) {
        remove(TEMP_FILE);
        printf("Student with Roll Number %d not found.\n", roll_no);
        return 1;
    }

    if (remove(DATA_FILE) != 0 || rename(TEMP_FILE, DATA_FILE) != 0) {
        perror("Error replacing data file");
        return 1;
    }

    printf("Student record deleted successfully.\n");
    return 1;
}

static void print_menu(void) {
    printf("\n====================================\n");
    printf("     STUDENT MANAGEMENT SYSTEM      \n");
    printf("====================================\n");
    printf("1. Add Student Record\n");
    printf("2. Display All Student Records\n");
    printf("3. Search Student Record\n");
    printf("4. Update Student Record\n");
    printf("5. Delete Student Record\n");
    printf("6. Exit\n");
    printf("------------------------------------\n");
}

int main(void) {
    int choice;

    while (1) {
        print_menu();
        if (!read_int("Enter your choice (1-6): ", &choice)) {
            printf("\nInput stream closed. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                if (!add_student()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 2:
                display_all_students();
                break;

            case 3:
                if (!search_student()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 4:
                if (!update_student()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 5:
                if (!delete_student()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 6:
                printf("Exiting Student Management System. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice. Please enter a number between 1 and 6.\n");
                break;
        }
    }

    return 0;
}
