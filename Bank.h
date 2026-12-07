// Bank.h - Bank class: holds all data and does all banking operations
#ifndef BANK_H
#define BANK_H

#include <string>
#include "Customer.h"
#include "Account.h"
#include "Transaction.h"
using namespace std;

const int MAX_CUSTOMERS = 100;
const int MAX_ACCOUNTS = 100;
const int MAX_TRANS = 1000;

class Bank {
private:
    Customer customers[MAX_CUSTOMERS];   // array of structures
    int customerCount;
    Account accounts[MAX_ACCOUNTS];      // array of structures (kept sorted by account number)
    int accountCount;
    Transaction* transactions;           // dynamic array (created with new in the constructor)
    int transCount;
    int nextTransId;

    // ----- helpers used inside the class -----
    int findCustomerIndex(int id);       // linear search, returns -1 if not found
    int findAccountIndex(int accNo);     // binary search, returns -1 if not found
    Account* getAccount(int accNo);      // pointer to the account, or nullptr
    string ownerName(int custId);
    int nextAccountNo();
    void addTransaction(int accNo, TransType type, double amount, double balanceAfter);
    void removeAccountAt(int index);

    // ----- file handling -----
    void saveCustomers();
    void saveAccounts();
    void saveTransactions();
    void createSampleData();             // 20 customers, 30 accounts

public:
    Bank();
    ~Bank();
    void loadData();
    void saveData();

    // ----- customer management -----
    void addCustomer();
    void searchCustomer();
    void updateCustomer();
    void deleteCustomer();
    void viewAllCustomers();
    void showCustomersSortedByName();    // bubble sort

    // ----- account management -----
    void openAccount();
    void searchAccount();
    void closeAccount();
    void deleteAccount();
    void viewAllAccounts();
    void showAccountsSortedByBalance();  // insertion sort

    // ----- money operations -----
    void depositMoney(int accNo);
    void withdrawMoney(int accNo);
    void transferMoney(int fromAccNo);
    void showHistory(int accNo);
    void viewAllTransactions();
    void showStatistics();

    // ----- login and customer self-service -----
    bool adminLogin();
    int customerLogin();                 // returns customer ID, or -1 if login failed
    int showCustomerAccounts(int custId);// returns how many accounts were shown
    bool ownsAccount(int accNo, int custId);
    void showProfile(int custId);
    void changePassword(int custId);
};

#endif
