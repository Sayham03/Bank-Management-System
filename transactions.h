#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

void transactionMenu(int accNo);
void deposit(int accNo);
void withdraw(int accNo);
void updateBalance(int accNo, double amount, const char *type);
void showTransactionHistory(int accNo);
void recordTransaction(int accNo, const char *type, double amount);

#endif
