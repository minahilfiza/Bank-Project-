// Customer.h - Customer structure, input helpers and customer functions
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
using namespace std;

// One customer record
struct Customer {
    int id;
    string name;
    string phone;
    string city;
    string password;
};

// ----- Input helpers (each one repeats until the input is valid) -----
int readInt(const string& prompt, int minV, int maxV);   // whole number in a range
double readDouble(const string& prompt, double minV);    // decimal number >= minV
string readText(const string& prompt);                   // non-empty text
string readPhone();                                      // digits only, 10-15 long

// ----- Customer functions -----
Customer inputCustomer(int id);                  // ask the user for customer details
void displayCustomerHeader();                    // table heading
void displayCustomer(const Customer& c);         // one table row
string customerToLine(const Customer& c);        // convert to one text line (for file)
Customer customerFromLine(const string& line);   // convert a text line back to a Customer

#endif
