CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11

TASK1_SRC = Task1_Calculator/calculator.c
TASK1_BIN = Task1_Calculator/calculator

TASK2_SRC = Task2_MatrixOperations/matrix_operations.c
TASK2_BIN = Task2_MatrixOperations/matrix_operations

TASK3_SRC = Task3_StudentManagement/student_management.c
TASK3_BIN = Task3_StudentManagement/student_management

TASK4_SRC = Task4_BankingSystem/banking_system.c
TASK4_BIN = Task4_BankingSystem/banking_system

.PHONY: all clean task1 task2 task3 task4

all: task1 task2 task3 task4

task1: $(TASK1_BIN)
task2: $(TASK2_BIN)
task3: $(TASK3_BIN)
task4: $(TASK4_BIN)

$(TASK1_BIN): $(TASK1_SRC)
	$(CC) $(CFLAGS) -o $@ $<

$(TASK2_BIN): $(TASK2_SRC)
	$(CC) $(CFLAGS) -o $@ $<

$(TASK3_BIN): $(TASK3_SRC)
	$(CC) $(CFLAGS) -o $@ $<

$(TASK4_BIN): $(TASK4_SRC)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TASK1_BIN) $(TASK2_BIN) $(TASK3_BIN) $(TASK4_BIN)
	rm -f Task3_StudentManagement/*.dat Task3_StudentManagement/*.tmp
	rm -f Task4_BankingSystem/*.dat Task4_BankingSystem/*.tmp
	rm -f *.dat *.tmp
