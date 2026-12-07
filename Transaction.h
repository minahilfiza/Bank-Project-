// Transaction.h - Transaction structure and transaction functions
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

enum TransType { DEPOSIT = 1, WITHDRAW = 2, TRANSFER_OUT = 3, TRANSFER_IN = 4 };

// One transaction record
struct Transaction {
    int transId;
    int accNo;             // account that the transaction belongs to
    TransType type;
    double amount;
    double balanceAfter;   // balance after the transaction
    string date;
};

string transTypeName(TransType t);
string currentDate();                       // today's date and time as text
void displayTransactionHeader();
void displayTransaction(const Transaction& t);
string transactionToLine(const Transaction& t);
Transaction transactionFromLine(const string& line);

#endif
