#ifndef ADMIN_H
#define ADMIN_H

#define ADMIN_PASSWORD "1081070008005"
#define BANK_INITIAL_MONEY 4000000000.00
#define MAX_LOAN_AMOUNT 7000000.00

void adminLogin(void);
void adminMenuLoop(void);
void viewAllAccounts(void);
void viewAllTransactions(void);
void viewAllTransfers(void);
void viewBankBalance(void);
void viewPendingRequests(void);
void approveRejectRequest(void);
double getBankBalance(void);
void updateBankBalance(double amount);

#endif
