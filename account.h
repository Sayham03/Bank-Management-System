 #ifndef ACCOUNT_H
 #define ACCOUNT_H

 typedef struct {
 int accountNumber;
 char name[100];
 char accountType[20];
 double balance;
 char creationDate[30];
 char password[64];
 } BankAccount;

 void createAccount(void);
 int findAccount(int accNo, BankAccount *acc);
 void viewProfile(int accNo);
 void accountMenuLoop(int accNo);
 void clearInputBuffer();
 /* ADMIN helper: approve a pending account creation request (request id)
   returns 1 on success, 0 on failure. */
 int approvePendingAccount(int reqId);
 #endif
