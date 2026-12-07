// main.cpp - Program entry point: creates the Bank, loads data and shows the menus
#include <iostream>
#include <iomanip>
#include "Bank.h"
using namespace std;

// Shows the customer's own accounts and asks which one to use.
// Returns the account number, or -1 if the choice is not valid.
int askOwnAccount(Bank& bank, int custId) {
    if (bank.showCustomerAccounts(custId) == 0) return -1;
    int accNo = readInt("  Enter the account number to use: ", 1, 999999);
    if (!bank.ownsAccount(accNo, custId)) {
        cout << "That account does not belong to you!\n";
        return -1;
    }
    return accNo;
}

// Menu for a logged-in customer
void customerMenu(Bank& bank, int custId) {
    int choice;
    do {
        cout << "\n========== CUSTOMER MENU ==========\n"
             << " 1. View my profile and accounts\n"
             << " 2. Deposit money\n"
             << " 3. Withdraw money\n"
             << " 4. Transfer money\n"
             << " 5. View transaction history\n"
             << " 6. Change password\n"
             << " 0. Logout\n";
        choice = readInt("Enter your choice: ", 0, 6);

        int accNo = -1;                               // used by choices 2 to 5
        if (choice >= 2 && choice <= 5) accNo = askOwnAccount(bank, custId);

        switch (choice) {
            case 1: bank.showProfile(custId); break;
            case 2: if (accNo != -1) bank.depositMoney(accNo); break;
            case 3: if (accNo != -1) bank.withdrawMoney(accNo); break;
            case 4: if (accNo != -1) bank.transferMoney(accNo); break;
            case 5: if (accNo != -1) bank.showHistory(accNo); break;
            case 6: bank.changePassword(custId); break;
            case 0: cout << "Logged out.\n"; break;
        }
    } while (choice != 0);
}

// Menu for the admin
void adminMenu(Bank& bank) {
    int choice;
    do {
        cout << "\n============ ADMIN MENU ============\n"
             << " --- Customers ---\n"
             << "  1. Add customer\n"
             << "  2. Search customer\n"
             << "  3. Update customer\n"
             << "  4. Delete customer\n"
             << "  5. View all customers\n"
             << "  6. View customers sorted by name\n"
             << " --- Accounts ---\n"
             << "  7. Open account\n"
             << "  8. Search account\n"
             << "  9. Close account\n"
             << " 10. Delete account\n"
             << " 11. View all accounts\n"
             << " 12. View accounts sorted by balance\n"
             << " --- Transactions ---\n"
             << " 13. Deposit money\n"
             << " 14. Withdraw money\n"
             << " 15. Transfer money\n"
             << " 16. View account history\n"
             << " 17. View all transactions\n"
             << " 18. Bank statistics\n"
             << "  0. Logout\n";
        choice = readInt("Enter your choice: ", 0, 18);

        switch (choice) {
            case 1:  bank.addCustomer(); break;
            case 2:  bank.searchCustomer(); break;
            case 3:  bank.updateCustomer(); break;
            case 4:  bank.deleteCustomer(); break;
            case 5:  bank.viewAllCustomers(); break;
            case 6:  bank.showCustomersSortedByName(); break;
            case 7:  bank.openAccount(); break;
            case 8:  bank.searchAccount(); break;
            case 9:  bank.closeAccount(); break;
            case 10: bank.deleteAccount(); break;
            case 11: bank.viewAllAccounts(); break;
            case 12: bank.showAccountsSortedByBalance(); break;
            case 13: bank.depositMoney(readInt("  Account number: ", 1, 999999)); break;
            case 14: bank.withdrawMoney(readInt("  Account number: ", 1, 999999)); break;
            case 15: bank.transferMoney(readInt("  From account number: ", 1, 999999)); break;
            case 16: bank.showHistory(readInt("  Account number: ", 1, 999999)); break;
            case 17: bank.viewAllTransactions(); break;
            case 18: bank.showStatistics(); break;
            case 0:  cout << "Admin logged out.\n"; break;
        }
    } while (choice != 0);
}

// The user gets 3 tries to log in as admin
void doAdminLogin(Bank& bank) {
    bool loggedIn = false;
    for (int tries = 1; tries <= 3 && !loggedIn; tries++) {
        loggedIn = bank.adminLogin();
        if (!loggedIn) cout << "Wrong username or password (" << tries << "/3).\n";
    }
    if (loggedIn) adminMenu(bank);
}

// The user gets 3 tries to log in as customer
void doCustomerLogin(Bank& bank) {
    int custId = -1;
    for (int tries = 1; tries <= 3 && custId == -1; tries++) {
        custId = bank.customerLogin();
        if (custId == -1) cout << "Wrong ID or password (" << tries << "/3).\n";
    }
    if (custId != -1) customerMenu(bank, custId);
}

int main() {
    cout << fixed << setprecision(2);                 // show money with 2 decimals

    Bank bank;
    bank.loadData();

    int choice;
    do {
        cout << "\n****************************************\n"
             << "      BANK MANAGEMENT SYSTEM\n"
             << "****************************************\n"
             << " 1. Admin login\n"
             << " 2. Customer login\n"
             << " 0. Save and exit\n";
        choice = readInt("Enter your choice: ", 0, 2);

        switch (choice) {
            case 1: doAdminLogin(bank); break;
            case 2: doCustomerLogin(bank); break;
            case 0: bank.saveData(); cout << "Data saved. Goodbye!\n"; break;
        }
    } while (choice != 0);

    return 0;
}
