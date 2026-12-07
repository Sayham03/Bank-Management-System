#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "transfer.h"
#include "account.h"
#include "transactions.h"

#define TRANSFER_FILE "transfers.txt"

static void current_datetime(char *buf, size_t n) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(buf, n, "%04d-%02d-%02d %02d:%02d:%02d",
             tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
             tm.tm_hour, tm.tm_min, tm.tm_sec);
}

static double read_double_prompt(const char *prompt) {
    double v;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf", &v) == 1) {
            while (getchar() != '\n');
            return v;
        }
        printf("Invalid input. Try again.\n");
        while (getchar() != '\n');
    }
}

static int read_int_prompt(const char *prompt) {
    int v;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &v) == 1) {
            while (getchar() != '\n');
            return v;
        }
        printf("Invalid input. Try again.\n");
        while (getchar() != '\n');
    }
}

void transferMenu(int accNo) {
    int choice;
    while (1) {
        printf("\n--- Money Transfer Menu ---\n");
        printf("1. Transfer Money to Another Account\n");
        printf("2. View Transfer History\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (choice == 3) return;
        if (choice == 1) transferMoney(accNo);
        else if (choice == 2) viewTransferHistory(accNo);
        else printf("Invalid choice. Try again.\n");
    }
}

void transferMoney(int fromAccNo) {
    int toAccNo;
    double amount;
    BankAccount fromAcc, toAcc;

    printf("\n--- Transfer Money ---\n");

    /* Get source account details */
    if (!findAccount(fromAccNo, &fromAcc)) {
        printf("Your account not found. Cannot proceed.\n");
        return;
    }

    printf("Your current balance: %.2f\n", fromAcc.balance);

    /* Get destination account number */
    toAccNo = read_int_prompt("Enter recipient account number: ");

    if (toAccNo == fromAccNo) {
        printf("Cannot transfer to the same account.\n");
        return;
    }

    /* Check if destination account exists */
    if (!findAccount(toAccNo, &toAcc)) {
        printf("Recipient account not found. Transfer cancelled.\n");
        return;
    }

    printf("Recipient Name: %s\n", toAcc.name);
    printf("Recipient Account Type: %s\n", toAcc.accountType);

    /* Get transfer amount */
    while (1) {
        amount = read_double_prompt("Enter amount to transfer: ");
        if (amount <= 0) {
            printf("Amount must be positive. Try again.\n");
            continue;
        }
        if (amount > fromAcc.balance) {
            printf("Insufficient balance. Your balance: %.2f. Try again.\n", fromAcc.balance);
            continue;
        }
        break;
    }

    /* Confirm transfer */
    printf("\n--- Confirm Transfer ---\n");
    printf("From Account: %d (%s)\n", fromAccNo, fromAcc.name);
    printf("To Account: %d (%s)\n", toAccNo, toAcc.name);
    printf("Amount: %.2f\n", amount);
    printf("Are you sure? (1 = Yes, 0 = No): ");

    int confirm = read_int_prompt("");
    if (confirm != 1) {
        printf("Transfer cancelled.\n");
        return;
    }

    /* Perform transfer - deduct from sender */
    char senderDesc[128];
    snprintf(senderDesc, sizeof(senderDesc), "Transfer to Acc:%d", toAccNo);
    updateBalance(fromAccNo, -amount, senderDesc);

    /* Add to receiver */
    char receiverDesc[128];
    snprintf(receiverDesc, sizeof(receiverDesc), "Transfer from Acc:%d", fromAccNo);
    updateBalance(toAccNo, amount, receiverDesc);

    /* Log transfer in transfers file */
    FILE *fp = fopen(TRANSFER_FILE, "a");
    if (fp) {
        char dt[32];
        current_datetime(dt, sizeof(dt));
        fprintf(fp, "%d|%d|%.2f|%s\n", fromAccNo, toAccNo, amount, dt);
        fclose(fp);
    }

    printf("\n--- Transfer Successful ---\n");
    printf("Amount %.2f transferred to account %d (%s)\n", amount, toAccNo, toAcc.name);

    /* Show new balance */
    if (findAccount(fromAccNo, &fromAcc)) {
        printf("Your new balance: %.2f\n", fromAcc.balance);
    }
}

void viewTransferHistory(int accNo) {
    FILE *fp = fopen(TRANSFER_FILE, "r");
    if (!fp) {
        printf("No transfer history found.\n");
        return;
    }

    printf("\n----- TRANSFER HISTORY -----\n");
    printf("%-15s %-15s %-15s %-20s\n", "From Account", "To Account", "Amount", "Date");
    printf("--------------------------------------------------------------------------------\n");

    char line[256];
    int fromAcc, toAcc;
    double amount;
    char date[64];
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%d|%lf|%63[^\n]\n", &fromAcc, &toAcc, &amount, date) == 4) {
            if (fromAcc == accNo || toAcc == accNo) {
                char direction[20];
                if (fromAcc == accNo) {
                    strcpy(direction, "Sent");
                } else {
                    strcpy(direction, "Received");
                }

                printf("%-15d %-15d %-15.2f %-20s [%s]\n",
                       fromAcc, toAcc, amount, date, direction);
                found = 1;
            }
        }
    }

    if (!found) {
        printf("No transfer records found for this account.\n");
    }

    fclose(fp);
}
