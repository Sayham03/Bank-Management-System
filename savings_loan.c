#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "savings_loan.h"
#include "account.h"
#include "transactions.h"
#include "admin.h"

#define SL_FILE "savings_loan.txt"
#define REQUEST_FILE "requests.txt"
#define INTEREST 0.12

static int nextRequestId = 1;

static void current_datetime(char *buf, size_t n) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(buf, n, "%04d-%02d-%02d %02d:%02d:%02d",
             tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
             tm.tm_hour, tm.tm_min, tm.tm_sec);
}

static int getNextRequestId(void) {
    FILE *fp = fopen(REQUEST_FILE, "r");
    if (!fp) return 1;

    int maxId = 0;
    char line[512];
    int id;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|", &id) == 1) {
            if (id > maxId) maxId = id;
        }
    }
    fclose(fp);
    return maxId + 1;
}

void savingsLoanMenu(int accNo) {
    int ch;
    while (1) {
        printf("\n--- Loan & Savings ---\n");
        printf("1. Request Loan\n");
        printf("2. Request Saving\n");
        printf("3. View My Loan/Saving\n");
        printf("4. View My Requests\n");
        printf("5. Back\n");
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1) { printf("Invalid input. Try again.\n"); while(getchar()!='\n'); continue; }
        while (getchar() != '\n');
        if (ch == 5) return;
        if (ch == 1) takeLoan(accNo);
        else if (ch == 2) startSaving(accNo);
        else if (ch == 3) viewLoanSaving(accNo);
        else if (ch == 4) viewMyRequests(accNo);
        else printf("Invalid input. Try again.\n");
    }
}

void takeLoan(int accNo) {
    double amount;
    int years;
    printf("\n--- Request Loan ---\n");
    printf("Maximum loan amount: %.2f (70 Lakhs)\n", MAX_LOAN_AMOUNT);

    while (1) {
        printf("Enter loan amount: ");
        if (scanf("%lf", &amount) == 1 && amount > 0) {
            while(getchar()!='\n');
            if (amount > MAX_LOAN_AMOUNT) {
                printf("Loan amount exceeds maximum limit of %.2f (70 Lakhs). Try again.\n", MAX_LOAN_AMOUNT);
                continue;
            }
            break;
        }
        printf("Invalid input. Try again.\n");
        while(getchar()!='\n');
    }

    while (1) {
        printf("Choose duration (1,2,5,10 years): ");
        if (scanf("%d", &years) == 1 && (years==1||years==2||years==5||years==10)) { while(getchar()!='\n'); break; }
        printf("Invalid input. Try again.\n");
        while(getchar()!='\n');
    }

    char dt[32];
    current_datetime(dt, sizeof(dt));

    int reqId = getNextRequestId();
    FILE *fp = fopen(REQUEST_FILE, "a");
    if (!fp) { printf("File error.\n"); return; }
    fprintf(fp, "%d|%d|Loan|%.2f|%d|%s|Pending\n", reqId, accNo, amount, years, dt);
    fclose(fp);

    printf("Loan request submitted successfully! Request ID: %d\n", reqId);
    printf("Please wait for admin approval.\n");
}

void startSaving(int accNo) {
    double amount;
    int years;
    printf("\n--- Request Saving ---\n");

    BankAccount acc;
    if (!findAccount(accNo, &acc)) { printf("Account not found.\n"); return; }

    while (1) {
        printf("Your current balance: %.2f\n", acc.balance);
        printf("Enter saving amount: ");
        if (scanf("%lf", &amount) == 1 && amount > 0) {
            while(getchar()!='\n');
            if (amount > acc.balance) {
                printf("Insufficient balance. Try again.\n");
                continue;
            }
            break;
        }
        printf("Invalid input. Try again.\n");
        while(getchar()!='\n');
    }

    while (1) {
        printf("Choose duration (1,2,5,10 years): ");
        if (scanf("%d", &years) == 1 && (years==1||years==2||years==5||years==10)) { while(getchar()!='\n'); break; }
        printf("Invalid input. Try again.\n");
        while(getchar()!='\n');
    }

    char dt[32];
    current_datetime(dt, sizeof(dt));

    int reqId = getNextRequestId();
    FILE *fp = fopen(REQUEST_FILE, "a");
    if (!fp) { printf("File error.\n"); return; }
    fprintf(fp, "%d|%d|Saving|%.2f|%d|%s|Pending\n", reqId, accNo, amount, years, dt);
    fclose(fp);

    printf("Saving request submitted successfully! Request ID: %d\n", reqId);
    printf("Please wait for admin approval.\n");
}

void viewMyRequests(int accNo) {
    FILE *fp = fopen(REQUEST_FILE, "r");
    if (!fp) { printf("No requests found.\n"); return; }

    printf("\n----- MY REQUESTS -----\n");
    printf("%-5s %-15s %-15s %-10s %-20s %-10s\n",
           "ID", "Type", "Amount", "Duration", "Date", "Status");
    printf("--------------------------------------------------------------------------------\n");

    char line[512];
    int id, aNo, duration;
    char type[20], date[32], status[20];
    double amount;
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%d|%19[^|]|%lf|%d|%31[^|]|%19[^\n]\n",
                   &id, &aNo, type, &amount, &duration, date, status) == 7) {
            if (aNo == accNo) {
                printf("%-5d %-15s %-15.2f %-10d %-20s %-10s\n",
                       id, type, amount, duration, date, status);
                found = 1;
            }
        }
    }

    if (!found) printf("No requests found for this account.\n");
    fclose(fp);
}

void processApprovedLoan(int accNo, double amount, int years) {
    double bankBal = getBankBalance();
    if (bankBal < amount) {
        printf("Insufficient bank balance to process loan.\n");
        return;
    }

    double total = amount;
    for (int i=0;i<years;i++) total += total * INTEREST;

    char dt[32];
    current_datetime(dt, sizeof(dt));
    FILE *fp = fopen(SL_FILE, "a");
    if (!fp) { printf("File error.\n"); return; }
    fprintf(fp, "%d|Loan|%.2f|%d|%.2f|%s\n", accNo, amount, years, total, dt);
    fclose(fp);

    updateBalance(accNo, amount, "Loan Credited");
    updateBankBalance(-amount);

    printf("Loan of %.2f credited to account %d.\n", amount, accNo);
}

void processApprovedSaving(int accNo, double amount, int years) {
    BankAccount acc;
    if (!findAccount(accNo, &acc)) { printf("Account not found.\n"); return; }

    if (acc.balance < amount) {
        printf("Insufficient balance in account to process saving.\n");
        return;
    }

    double total = amount;
    for (int i=0;i<years;i++) total += total * INTEREST;

    char dt[32];
    current_datetime(dt, sizeof(dt));
    FILE *fp = fopen(SL_FILE, "a");
    if (!fp) { printf("File error.\n"); return; }
    fprintf(fp, "%d|Saving|%.2f|%d|%.2f|%s\n", accNo, amount, years, total, dt);
    fclose(fp);

    updateBalance(accNo, -amount, "Saving Transfer");
    updateBankBalance(amount);

    printf("Saving of %.2f transferred from account %d.\n", amount, accNo);
}

void viewLoanSaving(int accNo) {
    FILE *fp = fopen(SL_FILE, "r");
    if (!fp) { printf("No loan/saving records found.\n"); return; }

    printf("\n----- APPROVED LOANS & SAVINGS -----\n");
    int aNo, years;
    char type[20], date[32];
    double amt, total;
    int found = 0;

    while (fscanf(fp, "%d|%19[^|]|%lf|%d|%lf|%31[^\n]\n",
                  &aNo, type, &amt, &years, &total, date) == 6) {
        if (aNo == accNo) {
            printf("%s: %.2f for %d years. Expected total: %.2f. Date: %s\n",
                   type, amt, years, total, date);
            found = 1;
        }
    }
    if (!found) printf("No approved loan/saving records for this account.\n");
    fclose(fp);
}
