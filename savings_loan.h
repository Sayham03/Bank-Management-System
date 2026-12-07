#ifndef SAVINGS_LOAN_H
#define SAVINGS_LOAN_H

void savingsLoanMenu(int accNo);
void takeLoan(int accNo);
void startSaving(int accNo);
void viewLoanSaving(int accNo);
void viewMyRequests(int accNo);
void processApprovedLoan(int accNo, double amount, int years);
void processApprovedSaving(int accNo, double amount, int years);

#endif
