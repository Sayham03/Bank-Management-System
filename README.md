# Astha Bank – Bank Management System

A console-based banking application written in C. Customers can open accounts, deposit and withdraw money, transfer funds, and request loans or savings plans. An admin approves or rejects those requests. All data is stored in plain text files, so no database is needed.

## Features

**Customer**
- Create an account (Savings or Current) with a numeric password and an initial deposit. An account number is generated automatically.
- Log in with the account number and a masked password.
- View profile, deposit, withdraw, and see transaction history.
- Transfer money to another account, with a recipient check and a confirmation step. View transfer history.
- Request a **loan** (up to 70 Lakhs) or a **saving** plan for 1, 2, 5 or 10 years, and track the status of your requests.

**Admin**
- View all accounts, all transactions and all transfers.
- View the bank's total balance (shown in Crores too).
- View pending requests, then approve or reject them. Approving a loan pays it out of the bank balance. Approving a saving moves the money from the customer into the bank.

**Rules**
- Loans and savings both use compound interest at **12% per year**.
- The bank starts with a balance of 400 Crore (`BANK_INITIAL_MONEY` in `admin.h`).

## Project structure

| File | Purpose |
|---|---|
| `main.c` | Main menu (create account, user login, admin login, exit) |
| `account.c / .h` | Account creation, lookup, profile, user menu |
| `login.c / .h` | User login with masked password input |
| `transactions.c / .h` | Deposit, withdraw, balance updates, transaction history |
| `transfer.c / .h` | Money transfers and transfer history |
| `savings_loan.c / .h` | Loan and saving requests, interest calculation |
| `admin.c / .h` | Admin login, reports, request approval, bank balance |
| `Makefile.txt` | Build script (rename to `Makefile` to use it) |
| `.vscode/` | VS Code build and debug configuration |

## Data files

The program reads and writes these in its working directory. Fields are separated by `|`.

| File | Format |
|---|---|
| `accounts.txt` | `accNo\|name\|type\|balance\|createdAt\|password` |
| `transactions.txt` | `accNo\|type\|amount\|dateTime` |
| `transfers.txt` | `fromAcc\|toAcc\|amount\|dateTime` |
| `requests.txt` | `reqId\|accNo\|Loan/Saving\|amount\|years\|dateTime\|Pending/Approved/Rejected` |
| `savings_loan.txt` | `accNo\|Loan/Saving\|amount\|years\|totalWithInterest\|dateTime` |
| `bank.txt` | Current bank balance |

Missing files are created on first use. `bank.txt` starts at 400 Crore.

## Requirements

- A C compiler (GCC / MinGW) with C11 support
- **Windows.** `login.c` and `admin.c` use `<conio.h>` (`_getch()`) for masked password entry, so the project does not build on Linux or macOS without changes.

## Build and run

**With GCC directly**
```bash
gcc main.c account.c login.c transactions.c savings_loan.c transfer.c admin.c -o astha_bank.exe
astha_bank.exe
```

**With Make** (MinGW)
```bash
ren Makefile.txt Makefile
mingw32-make
astha_bank.exe
```
Run `mingw32-make clean` to remove build output.

**With VS Code:** run the *Build Astha Bank* task (`Ctrl+Shift+B`). It produces `bank.exe`.

Run the program from inside the project folder so it finds the `.txt` data files.

## How to use

1. Start the program and choose **1. Create Account**. Note the account number it prints.
2. Choose **2. User Login** and enter the account number and password.
3. Use the menu: profile, deposit/withdraw, transfer, history, loan/savings.
4. For loan or saving requests, choose **3. Admin Login**, then **Approve/Reject Requests**. Enter `0` at the admin password prompt to go back.

## Known limitations

- Passwords are stored and compared as **plain text**.
- The admin password is hard-coded in `admin.h`. Change it before sharing or deploying the project.
- Account numbers are random, and the code does not check for duplicates. The sample data contains one negative account number.
- Balance changes rewrite `accounts.txt` through a temporary file. The program has no locking, so it is for one user at a time.
- Transfers do not roll back if a step fails halfway.
- `Savior.txt` is only a note with the compile commands.

## Before publishing to GitHub

- `accounts.txt` and the other `.txt` files hold sample data with names and passwords. Delete them or replace them with fake data.
- Remove the compiled files (`*.exe`, `obj/`, `bin/`). Add them to `.gitignore`.
