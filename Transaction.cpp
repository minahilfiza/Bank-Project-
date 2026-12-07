// Transaction.cpp - Transaction functions
#define _CRT_SECURE_NO_WARNINGS
#include "Transaction.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <ctime>
using namespace std;

string transTypeName(TransType t) {
    switch (t) {
        case DEPOSIT:      return "Deposit";
        case WITHDRAW:     return "Withdraw";
        case TRANSFER_OUT: return "Transfer Out";
        default:           return "Transfer In";
    }
}

// Returns the current date and time like 2026-11-30 14:25
string currentDate() {
    time_t now = time(0);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", localtime(&now));
    return string(buffer);
}

void displayTransactionHeader() {
    cout << left << setw(8) << "TransID" << setw(8) << "AccNo"
         << setw(15) << "Type" << setw(14) << "Amount"
         << setw(14) << "Balance" << "Date\n";
    cout << string(75, '-') << "\n";
}

void displayTransaction(const Transaction& t) {
    cout << left << setw(8) << t.transId << setw(8) << t.accNo
         << setw(15) << transTypeName(t.type) << setw(14) << t.amount
         << setw(14) << t.balanceAfter << t.date << "\n";
}

// File format: transId|accNo|type|amount|balanceAfter|date
string transactionToLine(const Transaction& t) {
    stringstream out;
    out << t.transId << "|" << t.accNo << "|" << t.type << "|"
        << fixed << setprecision(2) << t.amount << "|" << t.balanceAfter
        << "|" << t.date;
    return out.str();
}

Transaction transactionFromLine(const string& line) {
    Transaction t;
    string part;
    stringstream ss(line);
    getline(ss, part, '|');  t.transId = atoi(part.c_str());
    getline(ss, part, '|');  t.accNo = atoi(part.c_str());
    getline(ss, part, '|');  t.type = (TransType)atoi(part.c_str());
    getline(ss, part, '|');  t.amount = atof(part.c_str());
    getline(ss, part, '|');  t.balanceAfter = atof(part.c_str());
    getline(ss, t.date, '|');
    return t;
}
