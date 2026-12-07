#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "login.h"
#include "account.h"

/* mask input (numbers only) */
static void mask_input(char *buf, size_t maxlen) {
    size_t idx = 0;
    char ch;
    while (1) {
        ch = _getch();
        if (ch == '\r' || ch == '\n') break;
        else if (ch == '\b') {
            if (idx > 0) { idx--; printf("\b \b"); }
        } else if (ch >= '0' && ch <= '9' && idx + 1 < maxlen) {
            buf[idx++] = (char)ch;
            putchar('*');
        }
    }
    buf[idx] = '\0';
    putchar('\n');
}

void loginUser(void) {
    int accNo;
    char password[64];
    BankAccount acc;

    while (1) {
        printf("\n--- Login ---\n");
        printf("Enter 0 to go back to Main Menu.\n");
        printf("Enter Account Number: ");
        if (scanf("%d", &accNo) != 1) {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); /* clear newline */
        if (accNo == 0) return;

        if (!findAccount(accNo, &acc)) {
            printf("Account not found. Try again.\n");
            continue;
        }

        printf("Enter password (numbers only): ");
        mask_input(password, sizeof(password));

        if (strcmp(password, acc.password) != 0) {
            printf("Incorrect password. Try again.\n");
            continue;
        }

        printf("Login successful. Welcome, %s!\n", acc.name);
        accountMenuLoop(accNo);
        break;
    }
}
