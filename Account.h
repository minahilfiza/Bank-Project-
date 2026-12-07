// Account.h - Account structure, enumerated types and account functions
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
using namespace std;

// Enumerated types
enum AccountType { SAVINGS = 1, CURRENT = 2, FIXED = 3 };
enum AccountStatus { ACTIVE = 1, CLOSED = 2 };

// One account record
struct Account {
    int accNo;
    int customerId;        // owner of the account
    AccountType type;
    double balance;
    AccountStatus status;
};

string typeName(AccountType t);          // "Savings", "Current" or "Fixed"
string statusName(AccountStatus s);      // "Active" or "Closed"
double minBalance(AccountType t);        // minimum balance rule for each type

void displayAccountHeader();
void displayAccount(const Account& a);                             // overloaded version 1
void displayAccount(const Account& a, const string& ownerName);    // overloaded version 2 (with owner)

// The account is passed by reference so the real balance changes.
// They return true when the operation worked.
bool deposit(Account& a, double amount);
bool withdraw(Account& a, double amount);

string accountToLine(const Account& a);        // for saving to file
Account accountFromLine(const string& line);   // for loading from file

#endif
