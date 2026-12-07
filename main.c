#include <stdio.h>
#include <stdlib.h>
#include "login.h"
#include "account.h"
#include "transactions.h"
#include "savings_loan.h"
#include "admin.h"
#include "transfer.h"

void clearInputBuffer() {
    while (getchar() != '\n');
}

int main() {
    int choice;
    while (1) {
        printf("\n\n==============================\n");
        printf("        ASTHA BANK\n");
        printf("==============================\n");
        printf("1. Create Account\n");
        printf("2. User Login\n");
        printf("3. Admin Login\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                adminLogin();
                break;
            case 4:
                printf("Thank you for using Astha Bank!\n");
                exit(0);
            default:
                printf("Invalid input. Try again.\n");
        }
    }
    return 0;
}
