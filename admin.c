#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "admin.h"
#include "account.h"
#include "savings_loan.h"

#define ACC_FILE "accounts.txt"
#define TRANS_FILE "transactions.txt"
#define BANK_FILE "bank.txt"
#define REQUEST_FILE "requests.txt"
#define TRANSFER_FILE "transfers.txt"

static void mask_input(char *buf, size_t maxlen) {
    size_t idx = 0;
    int ch;
    while (1) {
        ch = _getch();
        if (ch == '\r' || ch == '\n') break;
        else if (ch == '\b') {
            if (idx > 0) { idx--; printf("\b \b"); }
        } else if (idx + 1 < maxlen) {
            buf[idx++] = (char)ch;
            putchar('*');
        }
    }
    buf[idx] = '\0';
    putchar('\n');
}

void adminLogin(void) {
    char password[64];

    while (1) {
        printf("\n--- Admin Login ---\n");
        printf("Enter 0 to go back to Main Menu.\n");
        printf("Enter Admin Password: ");
        mask_input(password, sizeof(password));

        if (strcmp(password, "0") == 0) return;

        if (strcmp(password, ADMIN_PASSWORD) == 0) {
            printf("\nAdmin Login successful.\n");
            printf( "Welcome, Sayham!\n");
            adminMenuLoop();
            break;
        } else {
            printf("Incorrect password. Try again.\n");
        }
    }
}

void adminMenuLoop(void) {
    int choice;
    while (1) {
        printf("\n===== ADMIN PANEL =====\n");
        printf("1. View All Accounts\n");
        printf("2. View All Transactions\n");
        printf("3. View All Transfers\n");
        printf("4. View Bank Balance\n");
        printf("5. View Pending Requests\n");
        printf("6. Approve/Reject Requests\n");
        printf("7. Logout\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1: viewAllAccounts(); break;
            case 2: viewAllTransactions(); break;
            case 3: viewAllTransfers(); break;
            case 4: viewBankBalance(); break;
            case 5: viewPendingRequests(); break;
            case 6: approveRejectRequest(); break;
            case 7: return;
            default: printf("Invalid input. Try again.\n");
        }
    }
}

void viewAllAccounts(void) {
    FILE *fp = fopen(ACC_FILE, "r");
    if (!fp) {
        printf("No accounts found.\n");
        return;
    }

    printf("\n----- ALL ACCOUNTS -----\n");
    printf("%-10s %-20s %-15s %-15s %-20s\n", "Acc No", "Name", "Type", "Balance", "Created");
    printf("--------------------------------------------------------------------------------\n");

    BankAccount acc;
    char line[512];
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%99[^|]|%19[^|]|%lf|%29[^|]|%63[^\n]\n",
                   &acc.accountNumber, acc.name, acc.accountType,
                   &acc.balance, acc.creationDate, acc.password) == 6) {
            printf("%-10d %-20s %-15s %-15.2f %-20s\n",
                   acc.accountNumber, acc.name, acc.accountType, acc.balance, acc.creationDate);
        }
    }
    fclose(fp);
}

void viewAllTransactions(void) {
    FILE *fp = fopen(TRANS_FILE, "r");
    if (!fp) {
        printf("No transactions found.\n");
        return;
    }

    printf("\n----- ALL TRANSACTIONS -----\n");
    printf("%-10s %-25s %-15s %-20s\n", "Acc No", "Type", "Amount", "Date");
    printf("--------------------------------------------------------------------------------\n");

    char line[256];
    int accNo;
    char type[64], date[64];
    double amount;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%63[^|]|%lf|%63[^\n]\n", &accNo, type, &amount, date) == 4) {
            printf("%-10d %-25s %-15.2f %-20s\n", accNo, type, amount, date);
        }
    }
    fclose(fp);
}

void viewAllTransfers(void) {
    FILE *fp = fopen(TRANSFER_FILE, "r");
    if (!fp) {
        printf("No transfer records found.\n");
        return;
    }

    printf("\n----- ALL TRANSFERS -----\n");
    printf("%-15s %-15s %-15s %-20s\n", "From Account", "To Account", "Amount", "Date");
    printf("--------------------------------------------------------------------------------\n");

    char line[256];
    int fromAcc, toAcc;
    double amount;
    char date[64];

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%d|%lf|%63[^\n]\n", &fromAcc, &toAcc, &amount, date) == 4) {
            printf("%-15d %-15d %-15.2f %-20s\n", fromAcc, toAcc, amount, date);
        }
    }
    fclose(fp);
}

double getBankBalance(void) {
    FILE *fp = fopen(BANK_FILE, "r");
    if (!fp) {
        fp = fopen(BANK_FILE, "w");
        if (fp) {
            fprintf(fp, "%.2f\n", BANK_INITIAL_MONEY);
            fclose(fp);
        }
        return BANK_INITIAL_MONEY;
    }

    double balance;
    if (fscanf(fp, "%lf", &balance) == 1) {
        fclose(fp);
        return balance;
    }
    fclose(fp);
    return BANK_INITIAL_MONEY;
}

void updateBankBalance(double amount) {
    double current = getBankBalance();
    FILE *fp = fopen(BANK_FILE, "w");
    if (fp) {
        fprintf(fp, "%.2f\n", current + amount);
        fclose(fp);
    }
}

void viewBankBalance(void) {
    double balance = getBankBalance();
    printf("\n----- BANK BALANCE -----\n");
    printf("Total Bank Balance: %.2f\n", balance);
    printf("In Crores: %.2f Cr\n", balance / 10000000.0);
    printf("------------------------\n");
}

void viewPendingRequests(void) {
    FILE *fp = fopen(REQUEST_FILE, "r");
    if (!fp) {
        printf("No pending requests.\n");
        return;
    }

    printf("\n----- PENDING REQUESTS -----\n");
    printf("%-5s %-10s %-15s %-15s %-10s %-20s %-10s\n",
           "ID", "Acc No", "Type", "Amount", "Duration", "Date", "Status");
    printf("------------------------------------------------------------------------------------\n");

    char line[512];
    int id, accNo, duration;
    char type[20], date[32], status[20];
    double amount;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%d|%19[^|]|%lf|%d|%31[^|]|%19[^\n]\n",
                   &id, &accNo, type, &amount, &duration, date, status) == 7) {
            printf("%-5d %-10d %-15s %-15.2f %-10d %-20s %-10s\n",
                   id, accNo, type, amount, duration, date, status);
        }
    }
    fclose(fp);
}

void approveRejectRequest(void) {
    int reqId, choice;
    viewPendingRequests();
    printf("\nEnter Request ID to process (0 to cancel): ");
    if (scanf("%d", &reqId) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');
    if (reqId == 0) return;

    FILE *fp = fopen(REQUEST_FILE, "r");
    FILE *tmp = fopen("requests_tmp.txt", "w");
    if (!fp || !tmp) {
        printf("File error.\n");
        if (fp) fclose(fp);
        if (tmp) fclose(tmp);
        return;
    }

    char line[512];
    int id, accNo, duration, found = 0;
    char type[20], date[32], status[20];
    double amount;
    int foundAccNo;
    char foundType[20];
    double foundAmount;
    int foundDuration;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%d|%19[^|]|%lf|%d|%31[^|]|%19[^\n]",
                   &id, &accNo, type, &amount, &duration, date, status) == 7) {
            if (id == reqId && strcmp(status, "Pending") == 0) {
                found = 1;
                foundAccNo = accNo;
                strcpy(foundType, type);
                foundAmount = amount;
                foundDuration = duration;

                printf("\nRequest Details:\n");
                printf("Account: %d, Type: %s, Amount: %.2f, Duration: %d years\n",
                       accNo, type, amount, duration);
                printf("1. Approve\n2. Reject\n3. Go Back\nEnter choice: ");

                if (scanf("%d", &choice) != 1) {
                    printf("Invalid input.\n");
                    while (getchar() != '\n');
                    fputs(line, tmp);
                    continue;
                }
                while (getchar() != '\n');

                if (choice == 1) {
                    fprintf(tmp, "%d|%d|%s|%.2f|%d|%s|Approved\n",
                            id, accNo, type, amount, duration, date);
                    printf("Request approved.\n");
                } else if (choice == 2) {
                    fprintf(tmp, "%d|%d|%s|%.2f|%d|%s|Rejected\n",
                            id, accNo, type, amount, duration, date);
                    printf("Request rejected.\n");
                } else if (choice == 3) {
                    fputs(line, tmp);
                    printf("No action taken. Going back.\n");
                    found = 0;
                } else {
                    fputs(line, tmp);
                    printf("Invalid choice. No action taken.\n");
                    found = 0;
                }
            } else {
                fputs(line, tmp);
            }
        } else {
            fputs(line, tmp);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (!found) {
        printf("Request not found or already processed.\n");
        remove("requests_tmp.txt");
        return;
    }

    remove(REQUEST_FILE);
    rename("requests_tmp.txt", REQUEST_FILE);

    if (choice == 1) {
        if (strcmp(foundType, "Loan") == 0) {
            processApprovedLoan(foundAccNo, foundAmount, foundDuration);
        } else if (strcmp(foundType, "Saving") == 0) {
            processApprovedSaving(foundAccNo, foundAmount, foundDuration);
        }
    }
}
