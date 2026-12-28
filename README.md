# CodeAlpha C Programming Internship Tasks

This repository contains clean, modular, menu-driven C11 implementations for **all 4 tasks** from the **CodeAlpha C Programming Internship** instructions (exceeding the minimum requirement of completing 2 or 3 out of 4 tasks).

## Project Structure

```text
.
├── Makefile
├── README.md
├── Task1_Calculator/
│   └── calculator.c
├── Task2_MatrixOperations/
│   └── matrix_operations.c
├── Task3_StudentManagement/
│   └── student_management.c
└── Task4_BankingSystem/
    └── banking_system.c
```

## Tasks Included

### Task 1: Basic – Calculator Program
- **File:** `Task1_Calculator/calculator.c`
- Performs **Addition, Subtraction, Multiplication, and Division** using a `switch` statement.
- Includes input validation and division-by-zero protection.

### Task 2: Medium – Matrix Operations
- **File:** `Task2_MatrixOperations/matrix_operations.c`
- Uses **2D arrays** (`MAX_SIZE = 10`) and **modular functions** for:
  - Matrix Addition
  - Matrix Multiplication (validates `cols(A) == rows(B)`)
  - Matrix Transpose
- Includes dimension bounds checking and input validation.

### Task 3: High – Student Management System
- **File:** `Task3_StudentManagement/student_management.c`
- Menu-driven record manager using **`struct Student`** and **persistent binary file handling (`students.dat`)**.
- Features:
  - Add student record (prevents duplicate roll numbers; validates age and marks)
  - Display all student records in a formatted table
  - Search student record by roll number
  - Update student record in place
  - Delete student record safely via temporary file replacement

### Task 4: High – Banking System (Mini Project)
- **File:** `Task4_BankingSystem/banking_system.c`
- Bank Account Management System using **`struct BankAccount`**, modular functions, and **persistent binary file handling (`accounts.dat`)**.
- Features:
  - Create account (unique account number, non-negative initial deposit)
  - Deposit money (validates positive amount)
  - Withdraw money (validates positive amount and prevents overdraft)
  - Balance enquiry
  - List all accounts

## Build & Run

Requires `gcc` (with C11 support) and optionally `make`.

### Build all tasks with `make`

```bash
make
```

### Run each program

```bash
./Task1_Calculator/calculator
./Task2_MatrixOperations/matrix_operations
./Task3_StudentManagement/student_management
./Task4_BankingSystem/banking_system
```

### Or compile individually without `make`

```bash
gcc -Wall -Wextra -std=c11 -o calculator Task1_Calculator/calculator.c
gcc -Wall -Wextra -std=c11 -o matrix_operations Task2_MatrixOperations/matrix_operations.c
gcc -Wall -Wextra -std=c11 -o student_management Task3_StudentManagement/student_management.c
gcc -Wall -Wextra -std=c11 -o banking_system Task4_BankingSystem/banking_system.c
```

### Clean build artifacts and generated `.dat` files

```bash
make clean
```

## CodeAlpha Submission Checklist (from PDF)

1. Share your internship status on LinkedIn tagging `@CodeAlpha`.
2. Ensure your GitHub repository follows the naming guideline (`CodeAlpha_ProjectName`) if submitting per project.
3. Post a video explanation of your project(s) on LinkedIn with your GitHub repository link.
4. Submit your completed task through the official CodeAlpha submission form shared in your WhatsApp group.