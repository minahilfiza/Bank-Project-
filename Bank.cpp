// Bank.cpp - All banking operations, searching, sorting and file handling
#include "Bank.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <cctype>
using namespace std;

// Makes text lowercase so that searching ignores capital letters
static string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

// ================= Constructor and destructor =================

Bank::Bank() {
    customerCount = 0;
    accountCount = 0;
    transCount = 0;
    nextTransId = 1001;
    transactions = new Transaction[MAX_TRANS];   // dynamic memory
}

Bank::~Bank() {
    delete[] transactions;                       // free the dynamic memory
}

// ================= File handling =================

void Bank::saveCustomers() {
    ofstream file("Data/customers.txt");
    if (!file) { cout << "Error: cannot write Data/customers.txt (does the Data folder exist?)\n"; return; }
    for (int i = 0; i < customerCount; i++) file << customerToLine(customers[i]) << "\n";
}

void Bank::saveAccounts() {
    ofstream file("Data/accounts.txt");
    if (!file) { cout << "Error: cannot write Data/accounts.txt (does the Data folder exist?)\n"; return; }
    for (int i = 0; i < accountCount; i++) file << accountToLine(accounts[i]) << "\n";
}

void Bank::saveTransactions() {
    ofstream file("Data/transactions.txt");
    if (!file) { cout << "Error: cannot write Data/transactions.txt (does the Data folder exist?)\n"; return; }
    for (int i = 0; i < transCount; i++) file << transactionToLine(transactions[i]) << "\n";
}

void Bank::saveData() {
    saveCustomers();
    saveAccounts();
    saveTransactions();
}

// Reads the three data files. If customers.txt is missing, sample data is created.
void Bank::loadData() {
    ifstream customerFile("Data/customers.txt");
    if (!customerFile) {
        cout << "No data files found. Creating sample data (20 customers, 30 accounts)...\n";
        createSampleData();
        saveData();
        return;
    }
    string line;
    while (getline(customerFile, line) && customerCount < MAX_CUSTOMERS)
        if (!line.empty()) customers[customerCount++] = customerFromLine(line);

    ifstream accountFile("Data/accounts.txt");
    while (getline(accountFile, line) && accountCount < MAX_ACCOUNTS)
        if (!line.empty()) accounts[accountCount++] = accountFromLine(line);

    ifstream transFile("Data/transactions.txt");
    while (getline(transFile, line) && transCount < MAX_TRANS) {
        if (line.empty()) continue;
        transactions[transCount] = transactionFromLine(line);
        if (transactions[transCount].transId >= nextTransId)
            nextTransId = transactions[transCount].transId + 1;
        transCount++;
    }
    cout << "Data loaded: " << customerCount << " customers, " << accountCount
         << " accounts, " << transCount << " transactions.\n";
}

// Builds 20 customers (IDs 101-120) and 30 accounts (5001-5030)
void Bank::createSampleData() {
    string names[20] = {"Ali Khan", "Sara Ahmed", "Usman Tariq", "Ayesha Noor", "Hamza Malik",
                        "Fatima Zahra", "Bilal Hussain", "Hira Shah", "Zain Abbas", "Maryam Iqbal",
                        "Omar Farooq", "Noor Fatima", "Hassan Raza", "Iqra Aslam", "Talha Mehmood",
                        "Sana Javed", "Daniyal Butt", "Amna Siddiqui", "Faisal Rauf", "Laiba Anwar"};
    string cities[5] = {"Rawalpindi", "Lahore", "Karachi", "Islamabad", "Peshawar"};

    for (int i = 0; i < 20; i++) {
        customers[i].id = 101 + i;
        customers[i].name = names[i];
        customers[i].phone = "0300" + to_string(1000000 + i * 37193);
        customers[i].city = cities[i % 5];
        customers[i].password = "pass" + to_string(101 + i);   // e.g. pass101
    }
    customerCount = 20;

    for (int i = 0; i < 30; i++) {
        accounts[i].accNo = 5001 + i;
        accounts[i].customerId = 101 + (i % 20);      // first 20 customers get one, 10 get a second
        accounts[i].type = (AccountType)((i % 3) + 1);
        accounts[i].balance = 1000 + (i * 3700) % 50000;
        accounts[i].status = ACTIVE;
        addTransaction(accounts[i].accNo, DEPOSIT, accounts[i].balance, accounts[i].balance);
    }
    accountCount = 30;
}

// ================= Helpers =================

int Bank::findCustomerIndex(int id) {
    for (int i = 0; i < customerCount; i++)          // linear search
        if (customers[i].id == id) return i;
    return -1;
}

// Binary search: works because accounts are always stored in account-number order
int Bank::findAccountIndex(int accNo) {
    int low = 0, high = accountCount - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (accounts[mid].accNo == accNo) return mid;
        if (accounts[mid].accNo < accNo) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

Account* Bank::getAccount(int accNo) {
    int index = findAccountIndex(accNo);
    if (index == -1) return nullptr;
    return &accounts[index];
}

string Bank::ownerName(int custId) {
    int index = findCustomerIndex(custId);
    if (index == -1) return "Unknown";
    return customers[index].name;
}

int Bank::nextAccountNo() {
    if (accountCount == 0) return 5001;
    return accounts[accountCount - 1].accNo + 1;
}

void Bank::addTransaction(int accNo, TransType type, double amount, double balanceAfter) {
    if (transCount >= MAX_TRANS) { cout << "Warning: transaction storage is full!\n"; return; }
    Transaction t;
    t.transId = nextTransId++;
    t.accNo = accNo;
    t.type = type;
    t.amount = amount;
    t.balanceAfter = balanceAfter;
    t.date = currentDate();
    transactions[transCount++] = t;
}

// Deletes one account (and its transactions) by shifting the later items to the left
void Bank::removeAccountAt(int index) {
    int accNo = accounts[index].accNo;
    int kept = 0;
    for (int i = 0; i < transCount; i++)             // keep only other accounts' transactions
        if (transactions[i].accNo != accNo) transactions[kept++] = transactions[i];
    transCount = kept;
    for (int i = index; i < accountCount - 1; i++) accounts[i] = accounts[i + 1];
    accountCount--;
}

// ================= Customer management =================

void Bank::addCustomer() {
    if (customerCount >= MAX_CUSTOMERS) { cout << "Customer list is full!\n"; return; }
    cout << "\n--- Add New Customer ---\n";
    int id;
    while (true) {                                   // loop until the ID is unique
        id = readInt("  Customer ID (1-99999): ", 1, 99999);
        if (findCustomerIndex(id) == -1) break;
        cout << "  Error: this ID already exists. Try another one.\n";
    }
    customers[customerCount++] = inputCustomer(id);
    saveCustomers();
    cout << "Customer added successfully!\n";
}

void Bank::searchCustomer() {
    cout << "\n--- Search Customer ---\n  1. By ID\n  2. By name\n";
    int choice = readInt("  Choice: ", 1, 2);
    vector<int> found;                               // STL vector: positions of matches
    if (choice == 1) {
        int index = findCustomerIndex(readInt("  Enter ID: ", 1, 99999));
        if (index != -1) found.push_back(index);
    } else {
        string key = toLower(readText("  Enter name (or part of it): "));
        for (int i = 0; i < customerCount; i++)
            if (toLower(customers[i].name).find(key) != string::npos) found.push_back(i);
    }
    if (found.empty()) { cout << "No customer found.\n"; return; }
    displayCustomerHeader();
    for (size_t i = 0; i < found.size(); i++) displayCustomer(customers[found[i]]);
    if (found.size() == 1) {                         // one result: also show the accounts
        cout << "\nAccounts of this customer:\n";
        showCustomerAccounts(customers[found[0]].id);
    }
}

void Bank::updateCustomer() {
    cout << "\n--- Update Customer ---\n";
    int index = findCustomerIndex(readInt("  Customer ID: ", 1, 99999));
    if (index == -1) { cout << "Customer not found!\n"; return; }
    cout << "  1. Name\n  2. Phone\n  3. City\n  4. Password\n";
    int choice = readInt("  What do you want to change? ", 1, 4);
    switch (choice) {
        case 1: customers[index].name = readText("  New name: "); break;
        case 2: customers[index].phone = readPhone(); break;
        case 3: customers[index].city = readText("  New city: "); break;
        case 4: customers[index].password = readText("  New password: "); break;
    }
    saveCustomers();
    cout << "Customer updated successfully!\n";
}

void Bank::deleteCustomer() {
    cout << "\n--- Delete Customer ---\n";
    int index = findCustomerIndex(readInt("  Customer ID: ", 1, 99999));
    if (index == -1) { cout << "Customer not found!\n"; return; }
    cout << "This will also delete all accounts of " << customers[index].name << ".\n";
    if (readInt("  Confirm? (1 = Yes, 2 = No): ", 1, 2) == 2) { cout << "Cancelled.\n"; return; }

    int id = customers[index].id;
    for (int i = accountCount - 1; i >= 0; i--)      // remove this customer's accounts
        if (accounts[i].customerId == id) removeAccountAt(i);
    for (int i = index; i < customerCount - 1; i++)  // shift customers left
        customers[i] = customers[i + 1];
    customerCount--;
    saveCustomers();
    saveAccounts();
    saveTransactions();
    cout << "Customer deleted successfully!\n";
}

void Bank::viewAllCustomers() {
    cout << "\n--- All Customers (" << customerCount << ") ---\n";
    displayCustomerHeader();
    for (int i = 0; i < customerCount; i++) displayCustomer(customers[i]);
}

// Bubble sort on a copy, so the real order in the file does not change
void Bank::showCustomersSortedByName() {
    Customer temp[MAX_CUSTOMERS];
    for (int i = 0; i < customerCount; i++) temp[i] = customers[i];
    for (int i = 0; i < customerCount - 1; i++)
        for (int j = 0; j < customerCount - i - 1; j++)
            if (temp[j].name > temp[j + 1].name) {
                Customer swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
    cout << "\n--- Customers Sorted by Name ---\n";
    displayCustomerHeader();
    for (int i = 0; i < customerCount; i++) displayCustomer(temp[i]);
}

// ================= Account management =================

void Bank::openAccount() {
    if (accountCount >= MAX_ACCOUNTS) { cout << "Account list is full!\n"; return; }
    cout << "\n--- Open New Account ---\n";
    int custId = readInt("  Customer ID: ", 1, 99999);
    if (findCustomerIndex(custId) == -1) { cout << "Customer not found. Add the customer first.\n"; return; }

    cout << "  1. Savings (minimum balance 500)\n  2. Current (minimum balance 0)\n"
         << "  3. Fixed   (minimum balance 1000)\n";
    Account a;
    a.accNo = nextAccountNo();
    a.customerId = custId;
    a.type = (AccountType)readInt("  Account type: ", 1, 3);
    a.balance = readDouble("  Opening deposit: ", minBalance(a.type));
    a.status = ACTIVE;
    accounts[accountCount++] = a;
    if (a.balance > 0) addTransaction(a.accNo, DEPOSIT, a.balance, a.balance);
    saveAccounts();
    saveTransactions();
    cout << "Account " << a.accNo << " opened successfully!\n";
}

void Bank::searchAccount() {
    cout << "\n--- Search Account ---\n";
    Account* a = getAccount(readInt("  Account number: ", 1, 999999));
    if (a == nullptr) { cout << "Account not found!\n"; return; }
    displayAccountHeader();
    displayAccount(*a, ownerName(a->customerId));
}

// Closing pays out the remaining balance and marks the account as closed
void Bank::closeAccount() {
    cout << "\n--- Close Account ---\n";
    Account* a = getAccount(readInt("  Account number: ", 1, 999999));
    if (a == nullptr) { cout << "Account not found!\n"; return; }
    if (a->status == CLOSED) { cout << "This account is already closed.\n"; return; }
    if (a->balance > 0) {
        cout << "Paying out remaining balance: " << a->balance << "\n";
        addTransaction(a->accNo, WITHDRAW, a->balance, 0);
    }
    a->balance = 0;
    a->status = CLOSED;
    saveAccounts();
    saveTransactions();
    cout << "Account closed successfully!\n";
}

// Only closed accounts can be deleted
void Bank::deleteAccount() {
    cout << "\n--- Delete Account ---\n";
    int index = findAccountIndex(readInt("  Account number: ", 1, 999999));
    if (index == -1) { cout << "Account not found!\n"; return; }
    if (accounts[index].status != CLOSED) { cout << "Close the account first, then delete it.\n"; return; }
    removeAccountAt(index);
    saveAccounts();
    saveTransactions();
    cout << "Account deleted successfully!\n";
}

void Bank::viewAllAccounts() {
    cout << "\n--- All Accounts (" << accountCount << ") ---\n";
    displayAccountHeader();
    for (int i = 0; i < accountCount; i++)
        displayAccount(accounts[i], ownerName(accounts[i].customerId));
}

// Insertion sort (highest balance first) on a copy
void Bank::showAccountsSortedByBalance() {
    Account temp[MAX_ACCOUNTS];
    for (int i = 0; i < accountCount; i++) temp[i] = accounts[i];
    for (int i = 1; i < accountCount; i++) {
        Account key = temp[i];
        int j = i - 1;
        while (j >= 0 && temp[j].balance < key.balance) {
            temp[j + 1] = temp[j];
            j--;
        }
        temp[j + 1] = key;
    }
    cout << "\n--- Accounts Sorted by Balance (High to Low) ---\n";
    displayAccountHeader();
    for (int i = 0; i < accountCount; i++)
        displayAccount(temp[i], ownerName(temp[i].customerId));
}

// ================= Money operations =================

void Bank::depositMoney(int accNo) {
    Account* a = getAccount(accNo);
    if (a == nullptr) { cout << "Account not found!\n"; return; }
    double amount = readDouble("  Amount to deposit: ", 0.01);
    if (!deposit(*a, amount)) { cout << "Deposit failed: the account is closed.\n"; return; }
    addTransaction(accNo, DEPOSIT, amount, a->balance);
    saveAccounts();
    saveTransactions();
    cout << "Deposit successful. New balance: " << a->balance << "\n";
}

void Bank::withdrawMoney(int accNo) {
    Account* a = getAccount(accNo);
    if (a == nullptr) { cout << "Account not found!\n"; return; }
    double amount = readDouble("  Amount to withdraw: ", 0.01);
    if (!withdraw(*a, amount)) {
        cout << "Withdraw failed: account is closed or the minimum balance of "
             << minBalance(a->type) << " would be broken.\n";
        return;
    }
    addTransaction(accNo, WITHDRAW, amount, a->balance);
    saveAccounts();
    saveTransactions();
    cout << "Withdraw successful. New balance: " << a->balance << "\n";
}

void Bank::transferMoney(int fromAccNo) {
    Account* from = getAccount(fromAccNo);
    if (from == nullptr) { cout << "Account not found!\n"; return; }
    Account* to = getAccount(readInt("  Destination account number: ", 1, 999999));
    if (to == nullptr) { cout << "Destination account not found!\n"; return; }
    if (to->accNo == from->accNo) { cout << "You cannot transfer to the same account!\n"; return; }
    if (to->status == CLOSED) { cout << "The destination account is closed!\n"; return; }

    double amount = readDouble("  Amount to transfer: ", 0.01);
    if (!withdraw(*from, amount)) {
        cout << "Transfer failed: account is closed or the minimum balance of "
             << minBalance(from->type) << " would be broken.\n";
        return;
    }
    deposit(*to, amount);
    addTransaction(from->accNo, TRANSFER_OUT, amount, from->balance);
    addTransaction(to->accNo, TRANSFER_IN, amount, to->balance);
    saveAccounts();
    saveTransactions();
    cout << "Transfer successful. Your new balance: " << from->balance << "\n";
}

void Bank::showHistory(int accNo) {
    if (getAccount(accNo) == nullptr) { cout << "Account not found!\n"; return; }
    cout << "\n--- Transaction History of Account " << accNo << " ---\n";
    displayTransactionHeader();
    int count = 0;
    for (int i = 0; i < transCount; i++)
        if (transactions[i].accNo == accNo) {
            displayTransaction(transactions[i]);
            count++;
        }
    if (count == 0) cout << "  (no transactions yet)\n";
}

void Bank::viewAllTransactions() {
    cout << "\n--- All Transactions (" << transCount << ") ---\n";
    displayTransactionHeader();
    for (int i = 0; i < transCount; i++) displayTransaction(transactions[i]);
}

void Bank::showStatistics() {
    double total = 0, highest = -1;
    int active = 0, richest = -1;
    int typeCount[4] = {0, 0, 0, 0};                 // index 1=Savings, 2=Current, 3=Fixed
    for (int i = 0; i < accountCount; i++) {
        total += accounts[i].balance;
        typeCount[accounts[i].type]++;
        if (accounts[i].status == ACTIVE) active++;
        if (accounts[i].balance > highest) { highest = accounts[i].balance; richest = i; }
    }
    double totalIn = 0, totalOut = 0;
    for (int i = 0; i < transCount; i++) {
        if (transactions[i].type == DEPOSIT) totalIn += transactions[i].amount;
        if (transactions[i].type == WITHDRAW) totalOut += transactions[i].amount;
    }
    cout << "\n========== BANK STATISTICS ==========\n";
    cout << "Total customers      : " << customerCount << "\n";
    cout << "Total accounts       : " << accountCount << " (" << active << " active)\n";
    cout << "Savings / Current / Fixed : " << typeCount[1] << " / " << typeCount[2] << " / " << typeCount[3] << "\n";
    cout << "Money in the bank    : " << total << "\n";
    if (active > 0) cout << "Average balance      : " << total / active << "\n";
    if (richest != -1)
        cout << "Highest balance      : " << highest << " (Account " << accounts[richest].accNo
             << ", " << ownerName(accounts[richest].customerId) << ")\n";
    cout << "Total deposited      : " << totalIn << "\n";
    cout << "Total withdrawn      : " << totalOut << "\n";
    cout << "Total transactions   : " << transCount << "\n";
}

// ================= Login and customer self-service =================

bool Bank::adminLogin() {
    string user = readText("  Admin username: ");
    string pass = readText("  Admin password: ");
    return (user == "admin" && pass == "admin123");
}

int Bank::customerLogin() {
    int id = readInt("  Customer ID: ", 1, 99999);
    string pass = readText("  Password: ");
    int index = findCustomerIndex(id);
    if (index != -1 && customers[index].password == pass) return id;
    return -1;
}

// Shows all accounts of one customer and returns how many there are
int Bank::showCustomerAccounts(int custId) {
    int count = 0;
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].customerId != custId) continue;
        if (count == 0) displayAccountHeader();
        displayAccount(accounts[i], ownerName(custId));
        count++;
    }
    if (count == 0) cout << "  (this customer has no accounts)\n";
    return count;
}

bool Bank::ownsAccount(int accNo, int custId) {
    Account* a = getAccount(accNo);
    return (a != nullptr && a->customerId == custId);
}

void Bank::showProfile(int custId) {
    int index = findCustomerIndex(custId);
    if (index == -1) return;
    cout << "\n--- My Profile ---\n";
    displayCustomerHeader();
    displayCustomer(customers[index]);
    cout << "\n--- My Accounts ---\n";
    showCustomerAccounts(custId);
}

void Bank::changePassword(int custId) {
    int index = findCustomerIndex(custId);
    if (index == -1) return;
    string oldPass = readText("  Current password: ");
    if (oldPass != customers[index].password) { cout << "Wrong password!\n"; return; }
    customers[index].password = readText("  New password: ");
    saveCustomers();
    cout << "Password changed successfully!\n";
}
