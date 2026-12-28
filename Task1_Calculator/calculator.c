/*
 * CodeAlpha C Programming Internship
 * Task 1: Basic - Calculator Program
 *
 * Performs basic arithmetic operations (Addition, Subtraction,
 * Multiplication, and Division) using a switch statement.
 */

#include <stdio.h>

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int read_int(const char *prompt, int *out) {
    int status;
    while (1) {
        printf("%s", prompt);
        status = scanf("%d", out);
        if (status == 1) {
            clear_input_buffer();
            return 1;
        }
        if (status == EOF) {
            return 0;
        }
        clear_input_buffer();
        printf("Invalid input. Please enter a whole number.\n");
    }
}

static int read_double(const char *prompt, double *out) {
    int status;
    while (1) {
        printf("%s", prompt);
        status = scanf("%lf", out);
        if (status == 1) {
            clear_input_buffer();
            return 1;
        }
        if (status == EOF) {
            return 0;
        }
        clear_input_buffer();
        printf("Invalid input. Please enter a valid number.\n");
    }
}

static void print_menu(void) {
    printf("\n==============================\n");
    printf("      SIMPLE CALCULATOR       \n");
    printf("==============================\n");
    printf("1. Addition       (+)\n");
    printf("2. Subtraction    (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division       (/)\n");
    printf("5. Exit\n");
    printf("------------------------------\n");
}

int main(void) {
    int choice;
    double num1, num2, result;

    while (1) {
        print_menu();
        if (!read_int("Select an operation (1-5): ", &choice)) {
            printf("\nInput stream closed. Exiting.\n");
            break;
        }

        if (choice == 5) {
            printf("Thank you for using the calculator. Goodbye!\n");
            break;
        }

        if (choice < 1 || choice > 5) {
            printf("Invalid choice. Please select an option between 1 and 5.\n");
            continue;
        }

        if (!read_double("Enter first number:  ", &num1) ||
            !read_double("Enter second number: ", &num2)) {
            printf("\nInput stream closed. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                result = num1 + num2;
                printf("Result: %.2f + %.2f = %.2f\n", num1, num2, result);
                break;

            case 2:
                result = num1 - num2;
                printf("Result: %.2f - %.2f = %.2f\n", num1, num2, result);
                break;

            case 3:
                result = num1 * num2;
                printf("Result: %.2f * %.2f = %.2f\n", num1, num2, result);
                break;

            case 4:
                if (num2 == 0.0) {
                    printf("Error: Division by zero is not allowed.\n");
                } else {
                    result = num1 / num2;
                    printf("Result: %.2f / %.2f = %.2f\n", num1, num2, result);
                }
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}
