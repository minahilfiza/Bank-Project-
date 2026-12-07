// Account.cpp - Account functions
#include "Account.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
using namespace std;

string typeName(AccountType t) {
    switch (t) {
        case SAVINGS: return "Savings";
        case CURRENT: return "Current";
        default:      return "Fixed";
    }
}

string statusName(AccountStatus s) {
    if (s == ACTIVE) return "Active";
    return "Closed";
}

// Savings must keep 500, Current can go down to 0, Fixed must keep 1000
double minBalance(AccountType t) {
    switch (t) {
        case SAVINGS: return 500;
        case CURRENT: return 0;
        default:      return 1000;
    }
}

void displayAccountHeader() {
    cout << left << setw(10) << "AccNo" << setw(10) << "CustID"
         << setw(10) << "Type" << setw(14) << "Balance"
         << setw(10) << "Status" << "Owner\n";
    cout << string(70, '-') << "\n";
}

void displayAccount(const Account& a, const string& ownerName) {
    cout << left << setw(10) << a.accNo << setw(10) << a.customerId
         << setw(10) << typeName(a.type) << setw(14) << a.balance
         << setw(10) << statusName(a.status) << ownerName << "\n";
}

// Version without owner name: just calls the other version
void displayAccount(const Account& a) {
    displayAccount(a, "");
}

bool deposit(Account& a, double amount) {
    if (a.status == CLOSED || amount <= 0) return false;
    a.balance += amount;
    return true;
}

bool withdraw(Account& a, double amount) {
    if (a.status == CLOSED || amount <= 0) return false;
    if (a.balance - amount < minBalance(a.type)) return false;   // minimum balance rule
    a.balance -= amount;
    return true;
}

// File format: accNo|customerId|type|balance|status
string accountToLine(const Account& a) {
    stringstream out;
    out << a.accNo << "|" << a.customerId << "|" << a.type << "|"
        << fixed << setprecision(2) << a.balance << "|" << a.status;
    return out.str();
}

Account accountFromLine(const string& line) {
    Account a;
    string part;
    stringstream ss(line);
    getline(ss, part, '|');  a.accNo = atoi(part.c_str());
    getline(ss, part, '|');  a.customerId = atoi(part.c_str());
    getline(ss, part, '|');  a.type = (AccountType)atoi(part.c_str());
    getline(ss, part, '|');  a.balance = atof(part.c_str());
    getline(ss, part, '|');  a.status = (AccountStatus)atoi(part.c_str());
    return a;
}
