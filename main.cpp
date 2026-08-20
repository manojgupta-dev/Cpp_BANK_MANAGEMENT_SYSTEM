#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <ctime>

using namespace std;

// Account  Class create
class Account {
private:
    int accountNumber;
    string name;
    double balance;

public:
    Account() {
        accountNumber = 0;
        name = "";
        balance = 0.0;
    }

    Account(int accNo, string accName, double initialBalance) {
        accountNumber = accNo;
        name = accName;
        balance = initialBalance;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    string getName() const {
        return name;
    }

    double getBalance() const {
        return balance;
    }

    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            return false;
        }

        balance -= amount;
        return true;
    }
};



// Bank Class create 

class Bank {
private:
    vector<Account> accounts;

    const string dataFile = "bank.txt";
    const string transactionFile = "transactions.txt";

   
    // Find account function banaya
    
    int findAccount(int accountNumber) const {
        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accountNumber) {
                return i;
            }
        }

        return -1;
    }

    
    // Save accounts to file 
   
    void saveData() const {
        ofstream file(dataFile);

        if (!file) {
            cout << "\nError: Unable to save account data.\n";
            return;
        }

        for (const Account& account : accounts) {
            file << account.getAccountNumber() << "|"
                 << account.getName() << "|"
                 << fixed << setprecision(2)
                 << account.getBalance() << "\n";
        }

        file.close();
    }

    
    // Load accounts from file
   
    void loadData() {
        ifstream file(dataFile);

        if (!file) {
            return;
        }

        string line;

        while (getline(file, line)) {

            size_t firstSeparator = line.find('|');
            size_t secondSeparator = line.find('|', firstSeparator + 1);

            if (firstSeparator == string::npos ||
                secondSeparator == string::npos) {
                continue;
            }

            try {
                int accountNumber =
                    stoi(line.substr(0, firstSeparator));

                string name =
                    line.substr(
                        firstSeparator + 1,
                        secondSeparator - firstSeparator - 1
                    );

                double balance =
                    stod(line.substr(secondSeparator + 1));

                accounts.emplace_back(
                    accountNumber,
                    name,
                    balance
                );
            }
            catch (...) {
                cout << "Warning: Invalid data found in bank.txt\n";
            }
        }

        file.close();
    }

    
    // Save transaction

    void saveTransaction(
        int accountNumber,
        const string& type,
        double amount
    ) const {

        ofstream file(transactionFile, ios::app);

        if (!file) {
            cout << "\nError: Unable to save transaction.\n";
            return;
        }

        time_t now = time(nullptr);

        file << "[" << ctime(&now);
        file.seekp(-1, ios::cur);

        file << "] Account: "
             << accountNumber
             << " | "
             << type
             << " | Amount: ₹"
             << fixed << setprecision(2)
             << amount
             << "\n";

        file.close();
    }

    // Clear invalid input
   
    void clearInput() const {
        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }

public:

    // Constructor
    Bank() {
        loadData();
    }


   
    // Create Account
    
    void createAccount() {

        int accountNumber;
        string name;
        double initialBalance;

        cout << "\n========== CREATE ACCOUNT ==========\n";

        // Account Number
        while (true) {

            cout << "Enter Account Number: ";

            if (!(cin >> accountNumber)) {
                cout << "Invalid account number.\n";
                clearInput();
                continue;
            }

            if (accountNumber <= 0) {
                cout << "Account number must be positive.\n";
                continue;
            }

            if (findAccount(accountNumber) != -1) {
                cout << "Account already exists.\n";
                continue;
            }

            break;
        }

        // Name
        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        while (true) {

            cout << "Enter Name: ";
            getline(cin, name);

            if (name.empty()) {
                cout << "Name cannot be empty.\n";
                continue;
            }

            break;
        }

        // Initial Balance
        while (true) {

            cout << "Enter Initial Balance: ";

            if (!(cin >> initialBalance)) {
                cout << "Invalid amount.\n";
                clearInput();
                continue;
            }

            if (initialBalance < 0) {
                cout << "Balance cannot be negative.\n";
                continue;
            }

            break;
        }

        accounts.emplace_back(
            accountNumber,
            name,
            initialBalance
        );

        saveData();

        cout << "\nAccount created successfully!\n";
        cout << "Account Number: " << accountNumber << "\n";
        cout << "Account Holder: " << name << "\n";
        cout << "Balance: Rs"
             << fixed << setprecision(2)
             << initialBalance
             << "\n";
    }


    
    // Deposit Money
   
    void depositMoney() {

        int accountNumber;
        double amount;

        cout << "\n========== DEPOSIT MONEY ==========\n";

        cout << "Enter Account Number: ";

        if (!(cin >> accountNumber)) {
            cout << "Invalid account number.\n";
            clearInput();
            return;
        }

        int index = findAccount(accountNumber);

        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        while (true) {

            cout << "Enter Amount: ";

            if (!(cin >> amount)) {
                cout << "Invalid amount.\n";
                clearInput();
                continue;
            }

            if (amount <= 0) {
                cout << "Amount must be greater than zero.\n";
                continue;
            }

            break;
        }

        accounts[index].deposit(amount);

        saveData();

        saveTransaction(
            accountNumber,
            "DEPOSIT",
            amount
        );

        cout << "\nMoney deposited successfully!\n";
        cout << "New Balance: ₹"
             << fixed << setprecision(2)
             << accounts[index].getBalance()
             << "\n";
    }


    
    // Withdraw Money
  
    void withdrawMoney() {

        int accountNumber;
        double amount;

        cout << "\n========== WITHDRAW MONEY ==========\n";

        cout << "Enter Account Number: ";

        if (!(cin >> accountNumber)) {
            cout << "Invalid account number.\n";
            clearInput();
            return;
        }

        int index = findAccount(accountNumber);

        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        while (true) {

            cout << "Enter Amount: ";

            if (!(cin >> amount)) {
                cout << "Invalid amount.\n";
                clearInput();
                continue;
            }

            if (amount <= 0) {
                cout << "Amount must be greater than zero.\n";
                continue;
            }

            break;
        }

        if (!accounts[index].withdraw(amount)) {

            cout << "\nInsufficient balance!\n";

            cout << "Available Balance: ₹"
                 << fixed << setprecision(2)
                 << accounts[index].getBalance()
                 << "\n";

            return;
        }

        saveData();

        saveTransaction(
            accountNumber,
            "WITHDRAW",
            amount
        );

        cout << "\nMoney withdrawn successfully!\n";

        cout << "Remaining Balance: ₹"
             << fixed << setprecision(2)
             << accounts[index].getBalance()
             << "\n";
    }


    // Search Account
   
    void searchAccount() const {

        int accountNumber;

        cout << "\n========== SEARCH ACCOUNT ==========\n";

        cout << "Enter Account Number: ";

        if (!(cin >> accountNumber)) {
            cout << "Invalid account number.\n";
            return;
        }

        int index = findAccount(accountNumber);

        if (index == -1) {
            cout << "\nAccount not found.\n";
            return;
        }

        const Account& account = accounts[index];

        cout << "\n-----------------------------------\n";
        cout << "Account Number : "
             << account.getAccountNumber()
             << "\n";

        cout << "Name           : "
             << account.getName()
             << "\n";

        cout << "Balance        : ₹"
             << fixed << setprecision(2)
             << account.getBalance()
             << "\n";

        cout << "-----------------------------------\n";
    }


   
    // Show All Accounts
    
    void showAllAccounts() const {

        cout << "\n========== ALL ACCOUNTS ==========\n";

        if (accounts.empty()) {
            cout << "No accounts available.\n";
            return;
        }

        cout << left
             << setw(15) << "Account No."
             << setw(25) << "Name"
             << setw(15) << "Balance"
             << "\n";

        cout << string(55, '-') << "\n";

        for (const Account& account : accounts) {

            cout << left
                 << setw(15)
                 << account.getAccountNumber()

                 << setw(25)
                 << account.getName()

                 << "₹"
                 << fixed << setprecision(2)
                 << account.getBalance()
                 << "\n";
        }
    }


   
    // Delete Account
   
    void deleteAccount() {

        int accountNumber;

        cout << "\n========== DELETE ACCOUNT ==========\n";

        cout << "Enter Account Number: ";

        if (!(cin >> accountNumber)) {
            cout << "Invalid account number.\n";
            clearInput();
            return;
        }

        int index = findAccount(accountNumber);

        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Account Holder: "
             << accounts[index].getName()
             << "\n";

        cout << "Are you sure you want to delete this account? (Y/N): ";

        char confirmation;
        cin >> confirmation;

        if (confirmation == 'Y' ||
            confirmation == 'y') {

            accounts.erase(accounts.begin() + index);

            saveData();

            cout << "\nAccount deleted successfully.\n";
        }
        else {
            cout << "\nDeletion cancelled.\n";
        }
    }


    
    // Main Men
    
    void run() {

        int choice;

        while (true) {

            cout << "\n\n";
            cout << "========================================\n";
            cout << "       BANK MANAGEMENT SYSTEM\n";
            cout << "========================================\n";

            cout << "1. Create Account\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Search Account\n";
            cout << "5. Show All Accounts\n";
            cout << "6. Delete Account\n";
            cout << "7. Exit\n";

            cout << "----------------------------------------\n";
            cout << "Enter Choice: ";

            if (!(cin >> choice)) {
                cout << "\nInvalid input. Please enter a number.\n";
                clearInput();
                continue;
            }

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
                    searchAccount();
                    break;

                case 5:
                    showAllAccounts();
                    break;

                case 6:
                    deleteAccount();
                    break;

                case 7:
                    cout << "\nThank you for using Bank Management System.\n";
                    cout << "Program closed successfully.\n";
                    return;

                default:
                    cout << "\nInvalid choice. Please try again.\n";
            }
        }
    }
};



// Main Function
int main() {

    Bank bank;

    bank.run();

    return 0;
}