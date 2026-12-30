#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Account {
    int accountNumber;
    string name;
    double balance;
};

// Load accounts from file
vector<Account> loadAccounts() {
    vector<Account> accounts;
    ifstream file("accounts.txt");

    Account a;

    while (file >> a.accountNumber >> quoted(a.name) >> a.balance) {
        accounts.push_back(a);
    }

    file.close();
    return accounts;
}

// Save accounts to file
void saveAccounts(vector<Account> accounts) {
    ofstream file("accounts.txt");

    for (int i = 0; i < accounts.size(); i++) {
        file << accounts[i].accountNumber << " "
             << quoted(accounts[i].name) << " "
             << accounts[i].balance << endl;
    }

    file.close();
}

// Create new account
void createAccount() {
    vector<Account> accounts = loadAccounts();

    Account a;

    cout << "\nEnter Account Number: ";
    cin >> a.accountNumber;

    // Check duplicate account number
    for (int i = 0; i < accounts.size(); i++) {
        if (accounts[i].accountNumber == a.accountNumber) {
            cout << "Account number already exists!\n";
            return;
        }
    }

    cout << "Enter Account Holder Name: ";
    getline(cin >> ws, a.name);

    cout << "Enter Initial Balance: ";
    cin >> a.balance;

    if (a.balance < 0) {
        cout << "Invalid balance!\n";
        return;
    }

    accounts.push_back(a);
    saveAccounts(accounts);

    cout << "\nAccount created successfully!\n";
}

// Deposit money
void depositMoney() {
    vector<Account> accounts = loadAccounts();

    int number;
    double amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> number;

    for (int i = 0; i < accounts.size(); i++) {
        if (accounts[i].accountNumber == number) {
            cout << "Enter Deposit Amount: ";
            cin >> amount;

            if (amount <= 0) {
                cout << "Invalid amount!\n";
                return;
            }

            accounts[i].balance += amount;
            saveAccounts(accounts);

            cout << "Money deposited successfully!\n";
            cout << "New Balance: " << accounts[i].balance << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Account not found!\n";
    }
}

// Withdraw money
void withdrawMoney() {
    vector<Account> accounts = loadAccounts();

    int number;
    double amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> number;

    for (int i = 0; i < accounts.size(); i++) {
        if (accounts[i].accountNumber == number) {
            cout << "Enter Withdrawal Amount: ";
            cin >> amount;

            if (amount <= 0) {
                cout << "Invalid amount!\n";
                return;
            }

            if (amount > accounts[i].balance) {
                cout << "Insufficient balance!\n";
                return;
            }

            accounts[i].balance -= amount;
            saveAccounts(accounts);

            cout << "Withdrawal successful!\n";
            cout << "Remaining Balance: "
                 << accounts[i].balance << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Account not found!\n";
    }
}

// Check account balance
void checkBalance() {
    vector<Account> accounts = loadAccounts();

    int number;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> number;

    for (int i = 0; i < accounts.size(); i++) {
        if (accounts[i].accountNumber == number) {
            cout << "\nAccount Holder: " << accounts[i].name;
            cout << "\nAccount Number: " << accounts[i].accountNumber;
            cout << "\nCurrent Balance: " << accounts[i].balance << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Account not found!\n";
    }
}

// Display all accounts
void displayAccounts() {
    vector<Account> accounts = loadAccounts();

    if (accounts.empty()) {
        cout << "\nNo accounts available!\n";
        return;
    }

    cout << "\n========== ALL BANK ACCOUNTS ==========\n";

    for (int i = 0; i < accounts.size(); i++) {
        cout << "\nAccount Number: " << accounts[i].accountNumber;
        cout << "\nName: " << accounts[i].name;
        cout << "\nBalance: " << accounts[i].balance << endl;
        cout << "--------------------------------------\n";
    }
}

// Main function
int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       SANIMA BANK MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Create New Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";

        cout << "====================================\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                checkBalance();
                break;

            case 5:
                displayAccounts();
                break;

            case 6:
                cout << "\nThank you for using SANIMA Bank!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
