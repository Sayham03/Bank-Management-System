#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "transactions.h"
#include "account.h"

#define TRANS_FILE "transactions.txt"
#define ACC_FILE "accounts.txt"

/* helper to get current datetime */
static void current_datetime(char *buf, size_t n)
{
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(buf, n, "%04d-%02d-%02d %02d:%02d:%02d",
             tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
             tm.tm_hour, tm.tm_min, tm.tm_sec);
}

/* appending transaction line */
void recordTransaction(int accNo, const char *type, double amount)
{
    FILE *fp = fopen( "transactions.txt", "a");
    if (!fp) return;
    char dt[32];
    current_datetime(dt, sizeof(dt));
    fprintf(fp, "%d|%s|%.2f|%s\n", accNo, type, amount, dt);
    fclose(fp);
}

/* starting transaction */
void transactionMenu(int accNo)
{
    int choice;
    while (1)
    {
        printf("\n--- Transaction Menu ---\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');
        if (choice == 3) return;
        if (choice == 1) deposit(accNo);
        else if (choice == 2) withdraw(accNo);
        else printf("Invalid choice. Try again.\n");
    }
}

static double read_double_prompt(const char *prompt)
{
    double v;
    while (1)
    {
        printf("%s", prompt);
        if (scanf("%lf", &v) == 1)
        {
            while (getchar() != '\n');
            return v;
        }
        printf("Invalid input. Try again.\n");
        while (getchar() != '\n');
    }
}

void deposit(int accNo)
{
    double amount = read_double_prompt("Enter deposit amount: ");
    if (amount <= 0)
    {
        printf("Amount must be positive.\n");
        return;
    }
    updateBalance(accNo, amount, "Deposit");
}

void withdraw(int accNo)
{
    double amount = read_double_prompt("Enter withdrawal amount: ");
    if (amount <= 0)
    {
        printf("Amount must be positive.\n");
        return;
    }
    updateBalance(accNo, -amount, "Withdraw");
}

/* update balance by rewriting accounts file safely */
void updateBalance(int accNo, double delta, const char *type)
{
    FILE *fp = fopen("accounts.txt", "r");
    FILE *tmp = fopen("accounts_tmp.txt", "w");
    if (!fp || !tmp)
    {
        printf("File error.\n");
        if (fp) fclose(fp);
        if (tmp) fclose(tmp);
        return;
    }

    BankAccount acc; //in account.h
    int found = 0;
    char line[512];
    char dt[32];
    current_datetime(dt, sizeof(dt));

    while (fgets(line, sizeof(line), fp))
    {
        BankAccount tmpAcc;
        if (sscanf(line, "%d|%99[^|]|%19[^|]|%lf|%29[^|]|%63[^\n]\n",
                   &tmpAcc.accountNumber, tmpAcc.name, tmpAcc.accountType,
                   &tmpAcc.balance, tmpAcc.creationDate, tmpAcc.password) == 6)
        {
            if (tmpAcc.accountNumber == accNo)
            {
                found = 1;
                if (delta < 0 && tmpAcc.balance + delta < 0)
                {
                    printf("Insufficient balance. Operation cancelled.\n");
                    /* write original record back */
                    fprintf(tmp, "%d|%s|%s|%.2f|%s|%s\n",
                            tmpAcc.accountNumber, tmpAcc.name, tmpAcc.accountType,
                            tmpAcc.balance, tmpAcc.creationDate, tmpAcc.password);
                    continue;
                }
                tmpAcc.balance += delta;
                fprintf(tmp, "%d|%s|%s|%.2f|%s|%s\n",
                        tmpAcc.accountNumber, tmpAcc.name, tmpAcc.accountType,
                        tmpAcc.balance, tmpAcc.creationDate, tmpAcc.password);

                /* log transaction (absolute amount for display) */
                recordTransaction(accNo, type, (delta>0? delta : -delta));
                printf("%s successful. New balance: %.2f\n", type, tmpAcc.balance);
            }
            else
            {
                fputs(line, tmp);
            }
        }
        else
        {
            fputs(line, tmp); /* copy invalid/unparsed line as is */
        }
    }

    fclose(fp);
    fclose(tmp);

    if (!found)
    {
        printf("Account not found. No changes made.\n");
        remove("accounts_tmp.txt");
        return;
    }

    remove(ACC_FILE);
    rename("accounts_tmp.txt", ACC_FILE);
}

void showTransactionHistory(int accNo)
{
    FILE *fp = fopen(TRANS_FILE, "r");
    if (!fp)
    {
        printf("No transactions found.\n");
        return;
    }
    int a;
    char type[64];
    char dt[64];
    double amt;
    int found = 0;
    printf("\n--- Transaction History ---\n");
    while (fgets(dt, sizeof(dt), fp))
    {
        /* read line buffer again by parsing temporary string */
        char line[256];
        strcpy(line, dt);
        if (sscanf(line, "%d|%63[^|]|%lf|%63[^\n]\n", &a, type, &amt, dt) == 4)
        {
            if (a == accNo)
            {
                printf("%s of %.2f on %s\n", type, amt, dt);
                found = 1;
            }
        }
    }
    if (!found) printf("No transactions recorded for this account.\n");
    fclose(fp);
}
