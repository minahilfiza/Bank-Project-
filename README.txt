==========================================================
  BANK MANAGEMENT SYSTEM  -  C++ Programming Fundamentals
==========================================================

FOLDER STRUCTURE
  BankManagementSystem/
      main.cpp            Program start, main menu, admin menu, customer menu
      Customer.h/.cpp     Customer struct, input validation helpers
      Account.h/.cpp      Account struct, account types/status (enums), deposit/withdraw
      Transaction.h/.cpp  Transaction struct and history display
      Bank.h/.cpp         Bank class: all operations, search, sort, file handling
      Data/               customers.txt, accounts.txt, transactions.txt
      README.txt          This file

HOW TO COMPILE (g++)
  Open a terminal inside the BankManagementSystem folder and run:

      g++ main.cpp Customer.cpp Account.cpp Transaction.cpp Bank.cpp -o bank

HOW TO RUN (run from inside the BankManagementSystem folder!)
  Windows :   bank.exe
  Linux/Mac:  ./bank

  The program reads the Data folder using a relative path, so it must be
  started from the project folder, and the Data folder must exist.
  If the data files are missing, the program creates sample data itself
  (20 customers, 30 accounts).

LOGIN DETAILS
  Admin     : username  admin      password  admin123
  Customers : ID 101 to 120        password  pass + ID
              Example:  ID 101  /  password pass101
                        ID 102  /  password pass102

FEATURES
  Admin     : add / search / update / delete customers, sorted customer list,
              open / search / close / delete accounts, sorted account list,
              deposit, withdraw, transfer, history, all transactions, statistics
  Customer  : view profile and accounts, deposit, withdraw, transfer,
              view history, change password

RULES
  - Minimum balance: Savings 500, Current 0, Fixed 1000
  - Customer IDs must be unique (1 to 99999)
  - An account must be closed before it can be deleted
  - Deleting a customer also deletes that customer's accounts
  - Every change is saved to the Data files immediately

SYLLABUS CONCEPTS USED (where to find them)
  Control structures : if / else / switch in every file
  Loops              : while & do-while menus, for loops, input validation (Customer.cpp)
  Functions          : menu-driven design, reference parameters (Account.cpp: deposit/withdraw)
  Arrays             : customers[], accounts[] in Bank.h
  Structures         : Customer, Account, Transaction
  File handling      : save/load/update/delete in Bank.cpp (text files, '|' separated)
  Searching          : linear (customers), binary (accounts) in Bank.cpp
  Sorting            : bubble sort (customers), insertion sort (accounts) in Bank.cpp
  Pointers + dynamic memory : Transaction* in Bank (new / delete[]), Account* getAccount()
  STL vector         : search results in Bank::searchCustomer()
  Function overloading : displayAccount() in Account.cpp
  Enumerated types   : AccountType, AccountStatus, TransType
