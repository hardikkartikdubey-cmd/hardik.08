/*
 * CodeAlpha C Programming Internship
 * Task 4: High - Banking System (Mini Project)
 *
 * Bank Account Management System supporting Account Creation, Deposit,
 * Withdraw, Balance Enquiry, Account Listing, and Exit using functions,
 * structures, and persistent binary file handling.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "accounts.dat"
#define MAX_NAME 64

typedef struct {
    int account_no;
    char holder_name[MAX_NAME];
    double balance;
} BankAccount;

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

static int read_double(const char *prompt, double *out) {
    char buf[64];
    char extra;
    while (1) {
        if (!read_line(prompt, buf, sizeof(buf))) {
            return 0;
        }
        if (sscanf(buf, " %lf %c", out, &extra) == 1) {
            return 1;
        }
        printf("Invalid input. Please enter a valid amount.\n");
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

static int account_exists(int account_no) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        return 0;
    }
    BankAccount acc;
    int found = 0;
    while (fread(&acc, sizeof(BankAccount), 1, fp) == 1) {
        if (acc.account_no == account_no) {
            found = 1;
            break;
        }
    }
    fclose(fp);
    return found;
}

static int create_account(void) {
    BankAccount acc;
    memset(&acc, 0, sizeof(acc));

    printf("\n--- Create Bank Account ---\n");
    if (!read_int("Enter Account Number: ", &acc.account_no)) {
        return 0;
    }
    if (acc.account_no <= 0) {
        printf("Error: Account number must be a positive integer.\n");
        return 1;
    }
    if (account_exists(acc.account_no)) {
        printf("Error: Account Number %d already exists.\n", acc.account_no);
        return 1;
    }

    if (!read_nonempty_string("Enter Account Holder Name: ", acc.holder_name, sizeof(acc.holder_name))) {
        return 0;
    }
    if (!read_double("Enter Initial Deposit: ", &acc.balance)) {
        return 0;
    }
    if (acc.balance < 0.0) {
        printf("Error: Initial deposit cannot be negative.\n");
        return 1;
    }

    FILE *fp = fopen(DATA_FILE, "ab");
    if (!fp) {
        perror("Error opening accounts file");
        return 1;
    }

    if (fwrite(&acc, sizeof(BankAccount), 1, fp) == 1) {
        printf("Account %d created successfully with balance %.2f.\n",
               acc.account_no, acc.balance);
    } else {
        perror("Error saving account");
    }

    fclose(fp);
    return 1;
}

static int deposit_money(void) {
    int account_no;
    double amount;

    printf("\n--- Deposit Money ---\n");
    if (!read_int("Enter Account Number: ", &account_no)) {
        return 0;
    }

    FILE *fp = fopen(DATA_FILE, "rb+");
    if (!fp) {
        printf("No accounts found. Please create an account first.\n");
        return 1;
    }

    BankAccount acc;
    int found = 0;
    while (fread(&acc, sizeof(BankAccount), 1, fp) == 1) {
        if (acc.account_no == account_no) {
            found = 1;
            if (!read_double("Enter deposit amount: ", &amount)) {
                fclose(fp);
                return 0;
            }
            if (amount <= 0.0) {
                printf("Error: Deposit amount must be greater than zero.\n");
                fclose(fp);
                return 1;
            }

            acc.balance += amount;
            if (fseek(fp, -(long)sizeof(BankAccount), SEEK_CUR) != 0) {
                perror("Error seeking file");
                fclose(fp);
                return 1;
            }
            if (fwrite(&acc, sizeof(BankAccount), 1, fp) == 1) {
                printf("Deposited %.2f successfully. Updated Balance: %.2f\n",
                       amount, acc.balance);
            } else {
                perror("Error updating account balance");
            }
            break;
        }
    }

    fclose(fp);
    if (!found) {
        printf("Account Number %d not found.\n", account_no);
    }
    return 1;
}

static int withdraw_money(void) {
    int account_no;
    double amount;

    printf("\n--- Withdraw Money ---\n");
    if (!read_int("Enter Account Number: ", &account_no)) {
        return 0;
    }

    FILE *fp = fopen(DATA_FILE, "rb+");
    if (!fp) {
        printf("No accounts found. Please create an account first.\n");
        return 1;
    }

    BankAccount acc;
    int found = 0;
    while (fread(&acc, sizeof(BankAccount), 1, fp) == 1) {
        if (acc.account_no == account_no) {
            found = 1;
            if (!read_double("Enter withdrawal amount: ", &amount)) {
                fclose(fp);
                return 0;
            }
            if (amount <= 0.0) {
                printf("Error: Withdrawal amount must be greater than zero.\n");
                fclose(fp);
                return 1;
            }
            if (amount > acc.balance) {
                printf("Error: Insufficient balance. Current Balance: %.2f\n", acc.balance);
                fclose(fp);
                return 1;
            }

            acc.balance -= amount;
            if (fseek(fp, -(long)sizeof(BankAccount), SEEK_CUR) != 0) {
                perror("Error seeking file");
                fclose(fp);
                return 1;
            }
            if (fwrite(&acc, sizeof(BankAccount), 1, fp) == 1) {
                printf("Withdrew %.2f successfully. Updated Balance: %.2f\n",
                       amount, acc.balance);
            } else {
                perror("Error updating account balance");
            }
            break;
        }
    }

    fclose(fp);
    if (!found) {
        printf("Account Number %d not found.\n", account_no);
    }
    return 1;
}

static int balance_enquiry(void) {
    int account_no;

    printf("\n--- Balance Enquiry ---\n");
    if (!read_int("Enter Account Number: ", &account_no)) {
        return 0;
    }

    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("No accounts found. Please create an account first.\n");
        return 1;
    }

    BankAccount acc;
    int found = 0;
    while (fread(&acc, sizeof(BankAccount), 1, fp) == 1) {
        if (acc.account_no == account_no) {
            printf("\nAccount Number : %d\n", acc.account_no);
            printf("Account Holder : %s\n", acc.holder_name);
            printf("Current Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }

    fclose(fp);
    if (!found) {
        printf("Account Number %d not found.\n", account_no);
    }
    return 1;
}

static void list_accounts(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("\nNo bank accounts found.\n");
        return;
    }

    BankAccount acc;
    int count = 0;
    while (fread(&acc, sizeof(BankAccount), 1, fp) == 1) {
        if (count == 0) {
            printf("\n%-12s %-28s %12s\n", "Account No", "Holder Name", "Balance");
            printf("--------------------------------------------------------\n");
        }
        printf("%-12d %-28.28s %12.2f\n",
               acc.account_no, acc.holder_name, acc.balance);
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("\nNo bank accounts found.\n");
    } else {
        printf("--------------------------------------------------------\n");
        printf("Total accounts: %d\n", count);
    }
}

static void print_menu(void) {
    printf("\n====================================\n");
    printf("     BANK ACCOUNT MANAGEMENT        \n");
    printf("====================================\n");
    printf("1. Create Account\n");
    printf("2. Deposit\n");
    printf("3. Withdraw\n");
    printf("4. Balance Enquiry\n");
    printf("5. List All Accounts\n");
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
                if (!create_account()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 2:
                if (!deposit_money()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 3:
                if (!withdraw_money()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 4:
                if (!balance_enquiry()) {
                    printf("\nInput stream closed. Exiting.\n");
                    return 0;
                }
                break;

            case 5:
                list_accounts();
                break;

            case 6:
                printf("Exiting Banking System. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice. Please enter a number between 1 and 6.\n");
                break;
        }
    }

    return 0;
}
