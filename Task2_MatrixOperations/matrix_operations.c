/*
 * CodeAlpha C Programming Internship
 * Task 2: Medium - Matrix Operations
 *
 * Implements Matrix Addition, Matrix Multiplication, and Transpose
 * using modular functions and 2D arrays.
 */

#include <stdio.h>

#define MAX_SIZE 10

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
        printf("Invalid input. Please enter an integer.\n");
    }
}

static int read_dimension(const char *label, int *dim) {
    while (1) {
        if (!read_int(label, dim)) {
            return 0;
        }
        if (*dim >= 1 && *dim <= MAX_SIZE) {
            return 1;
        }
        printf("Dimension must be between 1 and %d.\n", MAX_SIZE);
    }
}

static int input_matrix(int mat[MAX_SIZE][MAX_SIZE], int rows, int cols, const char *name) {
    printf("\nEnter elements of Matrix %s (%dx%d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            char prompt[64];
            snprintf(prompt, sizeof(prompt), "  %s[%d][%d]: ", name, i, j);
            if (!read_int(prompt, &mat[i][j])) {
                return 0;
            }
        }
    }
    return 1;
}

static void display_matrix(const int mat[MAX_SIZE][MAX_SIZE], int rows, int cols, const char *title) {
    printf("\n%s (%dx%d):\n", title, rows, cols);
    for (int i = 0; i < rows; i++) {
        printf("  ");
        for (int j = 0; j < cols; j++) {
            printf("%6d", mat[i][j]);
        }
        printf("\n");
    }
}

static void add_matrices(
    const int a[MAX_SIZE][MAX_SIZE],
    const int b[MAX_SIZE][MAX_SIZE],
    int result[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols
) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

static void multiply_matrices(
    const int a[MAX_SIZE][MAX_SIZE],
    int r1,
    int c1,
    const int b[MAX_SIZE][MAX_SIZE],
    int c2,
    int result[MAX_SIZE][MAX_SIZE]
) {
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            int sum = 0;
            for (int k = 0; k < c1; k++) {
                sum += a[i][k] * b[k][j];
            }
            result[i][j] = sum;
        }
    }
}

static void transpose_matrix(
    const int src[MAX_SIZE][MAX_SIZE],
    int rows,
    int cols,
    int result[MAX_SIZE][MAX_SIZE]
) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = src[i][j];
        }
    }
}

static int handle_addition(void) {
    int rows, cols;
    int a[MAX_SIZE][MAX_SIZE], b[MAX_SIZE][MAX_SIZE], result[MAX_SIZE][MAX_SIZE];

    printf("\n--- Matrix Addition ---\n");
    if (!read_dimension("Enter number of rows (1-10): ", &rows) ||
        !read_dimension("Enter number of columns (1-10): ", &cols)) {
        return 0;
    }

    if (!input_matrix(a, rows, cols, "A") ||
        !input_matrix(b, rows, cols, "B")) {
        return 0;
    }

    add_matrices(a, b, result, rows, cols);
    display_matrix(a, rows, cols, "Matrix A");
    display_matrix(b, rows, cols, "Matrix B");
    display_matrix(result, rows, cols, "Sum (A + B)");
    return 1;
}

static int handle_multiplication(void) {
    int r1, c1, r2, c2;
    int a[MAX_SIZE][MAX_SIZE], b[MAX_SIZE][MAX_SIZE], result[MAX_SIZE][MAX_SIZE];

    printf("\n--- Matrix Multiplication ---\n");
    if (!read_dimension("Enter rows of Matrix A (1-10): ", &r1) ||
        !read_dimension("Enter columns of Matrix A (1-10): ", &c1) ||
        !read_dimension("Enter rows of Matrix B (1-10): ", &r2) ||
        !read_dimension("Enter columns of Matrix B (1-10): ", &c2)) {
        return 0;
    }

    if (c1 != r2) {
        printf("Error: Cannot multiply (%dx%d) and (%dx%d) matrices. Columns of A must equal rows of B.\n",
               r1, c1, r2, c2);
        return 1;
    }

    if (!input_matrix(a, r1, c1, "A") ||
        !input_matrix(b, r2, c2, "B")) {
        return 0;
    }

    multiply_matrices(a, r1, c1, b, c2, result);
    display_matrix(a, r1, c1, "Matrix A");
    display_matrix(b, r2, c2, "Matrix B");
    display_matrix(result, r1, c2, "Product (A x B)");
    return 1;
}

static int handle_transpose(void) {
    int rows, cols;
    int a[MAX_SIZE][MAX_SIZE], result[MAX_SIZE][MAX_SIZE];

    printf("\n--- Matrix Transpose ---\n");
    if (!read_dimension("Enter number of rows (1-10): ", &rows) ||
        !read_dimension("Enter number of columns (1-10): ", &cols)) {
        return 0;
    }

    if (!input_matrix(a, rows, cols, "A")) {
        return 0;
    }

    transpose_matrix(a, rows, cols, result);
    display_matrix(a, rows, cols, "Original Matrix A");
    display_matrix(result, cols, rows, "Transpose (A^T)");
    return 1;
}

static void print_menu(void) {
    printf("\n==============================\n");
    printf("      MATRIX OPERATIONS       \n");
    printf("==============================\n");
    printf("1. Matrix Addition\n");
    printf("2. Matrix Multiplication\n");
    printf("3. Matrix Transpose\n");
    printf("4. Exit\n");
    printf("------------------------------\n");
}

int main(void) {
    int choice;

    while (1) {
        print_menu();
        if (!read_int("Enter your choice (1-4): ", &choice)) {
            printf("\nInput stream closed. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                if (!handle_addition()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 2:
                if (!handle_multiplication()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 3:
                if (!handle_transpose()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 4:
                printf("Exiting Matrix Operations program. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
                break;
        }
    }

    return 0;
}
