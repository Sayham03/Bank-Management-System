#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "account.h"
#include "transactions.h"
#include "savings_loan.h"
#include "transfer.h"

#define ACC_FILE "accounts.txt"

/* helper to get current datetime string */
static void current_datetime(char *buf, size_t n) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(buf, n, "%04d-%02d-%02d %02d:%02d:%02d",
             tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
             tm.tm_hour, tm.tm_min, tm.tm_sec);
}

/* safe integer input with re-prompt */
static int read_int_with_prompt(const char *prompt) {
    int v;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &v) == 1) {
            while (getchar() != '\n'); /* clear rest */
            return v;
        } else {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
        }
    }
}

/* safe double input with re-prompt */
static double read_double_with_prompt(const char *prompt) {
    double v;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf", &v) == 1) {
            while (getchar() != '\n'); /* clear rest */
            return v;
        } else {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
        }
    }
}

/* Create account: auto-generate account number, choose account type by integer */
void createAccount(void) {
    BankAccount acc;
    FILE *fp = fopen(ACC_FILE, "a");
    if (!fp) {
        printf("Error opening accounts file.\n");
        return;
    }

    getchar(); /* consume leftover newline if any */
    printf("\n--- Create Account ---\n");

    /* name */
    while (1) {
        printf("Enter your full name: ");
        if (fgets(acc.name, sizeof(acc.name), stdin) != NULL) {
            acc.name[strcspn(acc.name, "\n")] = '\0';
            if (strlen(acc.name) == 0) {
                printf("Name cannot be empty. Try again.\n");
                continue;
            }
            break;
        }
    }

    /* auto-generate account number */
    srand((unsigned int)time(NULL) ^ (unsigned int)rand());
    acc.accountNumber = (rand() % 900000000) + 10000000; /* 9 Crore accounts */

    /* numeric password (masked on login) */
    while (1) {
        printf("Set a numeric password: ");
        if (scanf("%63s", acc.password) == 1) {
            while (getchar() != '\n');
            if (strlen(acc.password) == 0) { printf("Password cannot be empty.\n"); continue; }
            break;
        } else {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
        }
    }

    /* account type choice as integer */
    while (1) {
        printf("Choose Account Type: 1) Savings  2) Current\n");
        int t = read_int_with_prompt("Enter option (1 or 2): ");
        if (t == 1) { strcpy(acc.accountType, "Savings"); break; }
        else if (t == 2) { strcpy(acc.accountType, "Current"); break; }
        else { printf("Invalid choice. Try again.\n"); }
    }

    /* initial deposit */
    while (1) {
        double init = read_double_with_prompt("Enter Initial Deposit Amount: ");
        if (init < 0) { printf("Initial deposit cannot be negative. Try again.\n"); continue; }
        acc.balance = init;
        break;
    }

    current_datetime(acc.creationDate, sizeof(acc.creationDate));

    /* Write: accNo|name|type|balance|creationDate|password */
    fprintf(fp, "%d|%s|%s|%.2f|%s|%s\n",
            acc.accountNumber, acc.name, acc.accountType, acc.balance, acc.creationDate, acc.password);

    fclose(fp);

    /* record initial transaction */
    recordTransaction(acc.accountNumber, "Account Created", acc.balance);

    printf("\nAccount created successfully!\n");
    printf("Your Account Number: %d\n", acc.accountNumber);
}

/* find account by number; fills acc and returns 1 if found, else 0
   NOW USES DYNAMIC MEMORY ALLOCATION for line buffer */
int findAccount(int accNo, BankAccount *acc) {
    if (!acc) return 0;
    FILE *fp = fopen(ACC_FILE, "r");
    if (!fp) return 0;

    /* Dynamically allocate memory for line buffer */
    char *line = (char *)malloc(512 * sizeof(char));
    if (!line) {
        fclose(fp);
        printf("Memory allocation failed.\n");
        return 0;
    }

    while (fgets(line, 512, fp)) {
        BankAccount tmp;
        if (sscanf(line, "%d|%99[^|]|%19[^|]|%lf|%29[^|]|%63[^\n]\n",
                   &tmp.accountNumber, tmp.name, tmp.accountType,
                   &tmp.balance, tmp.creationDate, tmp.password) == 6) {
            if (tmp.accountNumber == accNo) {
                *acc = tmp;
                free(line); /* free dynamically allocated memory */
                fclose(fp);
                return 1;
            }
        }
    }

    free(line); /* free dynamically allocated memory */
    fclose(fp);
    return 0;
}

void viewProfile(int accNo) {
    BankAccount acc;
    if (!findAccount(accNo, &acc)) {
        printf("Account not found.\n");
        return;
    }
    printf("\n----- ACCOUNT PROFILE -----\n");
    printf("Name        : %s\n", acc.name);
    printf("Account No  : %d\n", acc.accountNumber);
    printf("Account Type: %s\n", acc.accountType);
    printf("Balance     : %.2f\n", acc.balance);
    printf("Created on  : %s\n", acc.creationDate);
    printf("----------------------------\n");
}

/* accountMenuLoop declared in account.h */
void accountMenuLoop(int accNo) {
    int choice;
    while (1) {
        printf("\n===== ASTHA BANK =====\n");
        printf("1. View Profile\n");
        printf("2. Deposit / Withdraw\n");
        printf("3. Transfer Money\n");
        printf("4. View Transaction History\n");
        printf("5. Loan / Savings\n");
        printf("6. Logout\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');
        switch (choice) {
            case 1: viewProfile(accNo); break;
            case 2: transactionMenu(accNo); break;
            case 3: transferMenu(accNo); break;
            case 4: showTransactionHistory(accNo); break;
            case 5: savingsLoanMenu(accNo); break;
            case 6: return;
            default: printf("Invalid input. Try again.\n");
        }
    }
}
