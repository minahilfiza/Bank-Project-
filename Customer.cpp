// Customer.cpp - Customer functions and input validation helpers
#include "Customer.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <cctype>
using namespace std;

// Reads a whole number between minV and maxV. Loops until the user types a valid one.
int readInt(const string& prompt, int minV, int maxV) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) exit(0);          // input ended, stop the program
        stringstream ss(line);
        int value;
        string extra;
        if (ss >> value && !(ss >> extra)) {       // a number and nothing after it
            if (value >= minV && value <= maxV) return value;as
            cout << "  Error: enter a number from " << minV << " to " << maxV << ".\n";
        } else {
            cout << "  Error: please enter a valid whole number.\n";
        }
    }
}

// Reads a decimal number that is at least minV (used for money amounts)
double readDouble(const string& prompt, double minV) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) exit(0);
        stringstream ss(line);
        double value;
        string extra;
        if (ss >> value && !(ss >> extra)) {
            if (value < minV) cout << "  Error: value must be at least " << minV << ".\n";
            else if (value > 100000000) cout << "  Error: value is too large.\n";
            else return value;
        } else {
            cout << "  Error: please enter a valid number.\n";
        }
    }
}

// Reads text that is not empty. The '|' sign is not allowed because we use it in files.
string readText(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) exit(0);
        if (line.find_first_not_of(' ') == string::npos)
            cout << "  Error: input cannot be empty.\n";
        else if (line.find('|') != string::npos)
            cout << "  Error: the '|' character is not allowed.\n";
        else
            return line;
    }
}

// Reads a phone number (digits only, 10 to 15 characters)
string readPhone() {
    while (true) {
        string p = readText("  Phone (10-15 digits): ");
        bool ok = (p.size() >= 10 && p.size() <= 15);
        for (size_t i = 0; i < p.size(); i++)
            if (!isdigit((unsigned char)p[i])) ok = false;
        if (ok) return p;
        cout << "  Error: phone must contain only digits (10 to 15).\n";
    }
}

// Asks for all customer details and returns the filled structure
Customer inputCustomer(int id) {
    Customer c;
    c.id = id;
    c.name = readText("  Name: ");
    c.phone = readPhone();
    c.city = readText("  City: ");
    c.password = readText("  Password: ");
    return c;
}

void displayCustomerHeader() {
    cout << left << setw(8) << "ID" << setw(22) << "Name"
         << setw(16) << "Phone" << "City\n";
    cout << string(62, '-') << "\n";
}

void displayCustomer(const Customer& c) {
    cout << left << setw(8) << c.id << setw(22) << c.name
         << setw(16) << c.phone << c.city << "\n";
}

// File format: id|name|phone|city|password
string customerToLine(const Customer& c) {
    stringstream out;
    out << c.id << "|" << c.name << "|" << c.phone << "|" << c.city << "|" << c.password;
    return out.str();
}

Customer customerFromLine(const string& line) {
    Customer c;
    string idText;
    stringstream ss(line);
    getline(ss, idText, '|');
    c.id = atoi(idText.c_str());
    getline(ss, c.name, '|');
    getline(ss, c.phone, '|');
    getline(ss, c.city, '|');
    getline(ss, c.password, '|');
    return c;
}
