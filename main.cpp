/*
 * Banking System Simulator
 * Author: Abdul Basit Khan
 * Tech: C++, OOP, Inheritance, File I/O, STL
 * Description: A CLI-based banking system demonstrating core OOP principles
 *              including abstraction, encapsulation, inheritance, and polymorphism.
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
#include <ctime>

using namespace std;

// ─────────────────────────────────────────────
// UTILITY: Get current timestamp as string
// ─────────────────────────────────────────────
string getCurrentTime() {
    time_t now = time(0);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", localtime(&now));
    return string(buf);
}

// ─────────────────────────────────────────────
// CLASS: Transaction
// Represents a single bank transaction
// ─────────────────────────────────────────────
class Transaction {
private:
    string type;      // "DEPOSIT", "WITHDRAW", "TRANSFER"
    double amount;
    string timestamp;
    double balanceAfter;

public:
    Transaction(string t, double amt, double bal)
        : type(t), amount(amt), balanceAfter(bal), timestamp(getCurrentTime()) {}

    // Serialize to string for file storage
    string serialize() const {
        return type + "," + to_string(amount) + "," +
               to_string(balanceAfter) + "," + timestamp;
    }

    void display() const {
        cout << left << setw(12) << type
             << setw(12) << fixed << setprecision(2) << amount
             << setw(14) << balanceAfter
             << timestamp << "\n";
    }
};

// ─────────────────────────────────────────────
// ABSTRACT BASE CLASS: Account
// Demonstrates abstraction + encapsulation
// ─────────────────────────────────────────────
class Account {
protected:
    string accountNumber;
    string holderName;
    double balance;
    vector<Transaction> transactions;

public:
    Account(string accNo, string name, double initialBalance)
        : accountNumber(accNo), holderName(name), balance(initialBalance) {}

    virtual ~Account() {}

    // Pure virtual — forces derived classes to implement
    virtual string getAccountType() const = 0;
    virtual double getInterestRate() const = 0;

    // Getters (encapsulation)
    string getAccountNumber() const { return accountNumber; }
    string getHolderName() const    { return holderName; }
    double getBalance() const       { return balance; }

    // Deposit — common to all account types
    void deposit(double amount) {
        if (amount <= 0)
            throw invalid_argument("Deposit amount must be positive.");
        balance += amount;
        transactions.emplace_back("DEPOSIT", amount, balance);
        cout << "✓ Deposited Rs." << fixed << setprecision(2) << amount
             << ". New balance: Rs." << balance << "\n";
    }

    // Withdraw — overridable for different rules per account type
    virtual void withdraw(double amount) {
        if (amount <= 0)
            throw invalid_argument("Withdrawal amount must be positive.");
        if (amount > balance)
            throw runtime_error("Insufficient funds.");
        balance -= amount;
        transactions.emplace_back("WITHDRAW", amount, balance);
        cout << "✓ Withdrawn Rs." << fixed << setprecision(2) << amount
             << ". New balance: Rs." << balance << "\n";
    }

    // Transfer to another account
    void transfer(Account& target, double amount) {
        this->withdraw(amount);
        target.deposit(amount);
        transactions.emplace_back("TRANSFER-OUT", amount, balance);
        cout << "✓ Transfer of Rs." << fixed << setprecision(2) << amount
             << " to " << target.getHolderName() << " complete.\n";
    }

    // Apply monthly interest (polymorphic behaviour)
    virtual void applyInterest() {
        double interest = balance * getInterestRate() / 100.0;
        deposit(interest);
        cout << "  [Interest applied at " << getInterestRate() << "%]\n";
    }

    void printStatement() const {
        cout << "\n── Statement: " << holderName
             << " (" << accountNumber << ") ──\n";
        cout << left << setw(12) << "Type"
             << setw(12) << "Amount"
             << setw(14) << "Balance After"
             << "Time\n";
        cout << string(60, '-') << "\n";
        for (const auto& t : transactions)
            t.display();
        cout << "\nCurrent Balance: Rs." << fixed << setprecision(2) << balance << "\n";
    }

    // Save account data to file
    void saveToFile() const {
        ofstream file("accounts/" + accountNumber + ".txt");
        if (!file) throw runtime_error("Could not open file for saving.");
        file << getAccountType() << "\n"
             << accountNumber << "\n"
             << holderName << "\n"
             << fixed << setprecision(2) << balance << "\n";
        for (const auto& t : transactions)
            file << t.serialize() << "\n";
        file.close();
    }

    virtual void displayInfo() const {
        cout << "\n┌─────────────────────────────────┐\n";
        cout << "  Account : " << accountNumber << "\n";
        cout << "  Name    : " << holderName << "\n";
        cout << "  Type    : " << getAccountType() << "\n";
        cout << "  Balance : Rs." << fixed << setprecision(2) << balance << "\n";
        cout << "  Rate    : " << getInterestRate() << "% p.a.\n";
        cout << "└─────────────────────────────────┘\n";
    }
};

// ─────────────────────────────────────────────
// DERIVED CLASS: SavingsAccount
// Inherits Account, adds minimum balance rule
// ─────────────────────────────────────────────
class SavingsAccount : public Account {
private:
    static const double MIN_BALANCE;  // Class-level constant (static)

public:
    SavingsAccount(string accNo, string name, double balance)
        : Account(accNo, name, balance) {}

    string getAccountType() const override { return "SAVINGS"; }
    double getInterestRate() const override { return 4.0; }  // 4% p.a.

    // Override withdraw to enforce minimum balance rule
    void withdraw(double amount) override {
        if (balance - amount < MIN_BALANCE)
            throw runtime_error("Cannot go below minimum balance of Rs." +
                                to_string(MIN_BALANCE));
        Account::withdraw(amount);  // Call base class logic
    }
};
const double SavingsAccount::MIN_BALANCE = 1000.0;

// ─────────────────────────────────────────────
// DERIVED CLASS: CurrentAccount
// No minimum balance, higher interest rate
// ─────────────────────────────────────────────
class CurrentAccount : public Account {
public:
    CurrentAccount(string accNo, string name, double balance)
        : Account(accNo, name, balance) {}

    string getAccountType() const override { return "CURRENT"; }
    double getInterestRate() const override { return 2.0; }  // 2% p.a.
};

// ─────────────────────────────────────────────
// DERIVED CLASS: FixedDepositAccount
// Cannot withdraw before maturity (locked)
// ─────────────────────────────────────────────
class FixedDepositAccount : public Account {
private:
    int maturityMonths;

public:
    FixedDepositAccount(string accNo, string name, double balance, int months)
        : Account(accNo, name, balance), maturityMonths(months) {}

    string getAccountType() const override { return "FIXED_DEPOSIT"; }
    double getInterestRate() const override { return 7.5; }  // 7.5% p.a.

    // Override withdraw — FD accounts are locked
    void withdraw(double amount) override {
        throw runtime_error("Fixed Deposit accounts cannot be withdrawn before maturity of "
                            + to_string(maturityMonths) + " months.");
    }

    void displayInfo() const override {
        Account::displayInfo();
        cout << "  Maturity: " << maturityMonths << " months\n";
    }
};

// ─────────────────────────────────────────────
// CLASS: Bank
// Manages all accounts — uses polymorphism
// ─────────────────────────────────────────────
class Bank {
private:
    string bankName;
    vector<Account*> accounts;  // Polymorphic container
    int nextAccId;

    string generateAccNo() {
        return "ACC" + to_string(1000 + nextAccId++);
    }

public:
    Bank(string name) : bankName(name), nextAccId(1) {
        // Create directory for saving files
        system("mkdir -p accounts");
    }

    ~Bank() {
        // Clean up heap-allocated accounts (memory management)
        for (auto acc : accounts)
            delete acc;
    }

    Account* findAccount(const string& accNo) {
        for (auto acc : accounts)
            if (acc->getAccountNumber() == accNo)
                return acc;
        return nullptr;
    }

    // Factory pattern: create right account type
    string createAccount(string type, string name, double balance, int months = 0) {
        string accNo = generateAccNo();
        Account* acc = nullptr;

        if (type == "SAVINGS")
            acc = new SavingsAccount(accNo, name, balance);
        else if (type == "CURRENT")
            acc = new CurrentAccount(accNo, name, balance);
        else if (type == "FD")
            acc = new FixedDepositAccount(accNo, name, balance, months);
        else
            throw invalid_argument("Unknown account type: " + type);

        accounts.push_back(acc);
        acc->saveToFile();
        cout << "✓ Account created: " << accNo << " (" << type << ")\n";
        return accNo;
    }

    void listAllAccounts() const {
        cout << "\n── " << bankName << " — All Accounts ──\n";
        cout << left << setw(10) << "AccNo"
             << setw(20) << "Name"
             << setw(15) << "Type"
             << "Balance\n";
        cout << string(55, '-') << "\n";
        for (const auto& acc : accounts) {
            cout << setw(10) << acc->getAccountNumber()
                 << setw(20) << acc->getHolderName()
                 << setw(15) << acc->getAccountType()
                 << "Rs." << fixed << setprecision(2) << acc->getBalance() << "\n";
        }
    }

    void applyMonthlyInterest() {
        cout << "\n── Applying Monthly Interest ──\n";
        for (auto acc : accounts)
            acc->applyInterest();  // Polymorphic call
    }

    int totalAccounts() const { return accounts.size(); }
};

// ─────────────────────────────────────────────
// MAIN: CLI Interface
// ─────────────────────────────────────────────
void printMenu() {
    cout << "\n╔══════════════════════════════╗\n";
    cout << "║     BANKING SYSTEM MENU      ║\n";
    cout << "╠══════════════════════════════╣\n";
    cout << "║ 1. Create Account            ║\n";
    cout << "║ 2. Deposit                   ║\n";
    cout << "║ 3. Withdraw                  ║\n";
    cout << "║ 4. Transfer                  ║\n";
    cout << "║ 5. View Account Info         ║\n";
    cout << "║ 6. View Statement            ║\n";
    cout << "║ 7. Apply Monthly Interest    ║\n";
    cout << "║ 8. List All Accounts         ║\n";
    cout << "║ 9. Exit                      ║\n";
    cout << "╚══════════════════════════════╝\n";
    cout << "Choice: ";
}

int main() {
    Bank bank("Abdul's National Bank");
    cout << "Welcome to Abdul's National Bank\n";

    int choice;
    do {
        printMenu();
        cin >> choice;
        cin.ignore();

        try {
            if (choice == 1) {
                string type, name;
                double balance;
                cout << "Type (SAVINGS/CURRENT/FD): "; cin >> type;
                cin.ignore();
                cout << "Holder Name: "; getline(cin, name);
                cout << "Initial Balance: "; cin >> balance;
                int months = 0;
                if (type == "FD") { cout << "Maturity (months): "; cin >> months; }
                bank.createAccount(type, name, balance, months);

            } else if (choice == 2) {
                string accNo; double amt;
                cout << "Account No: "; cin >> accNo;
                cout << "Amount: "; cin >> amt;
                Account* acc = bank.findAccount(accNo);
                if (!acc) throw runtime_error("Account not found.");
                acc->deposit(amt);
                acc->saveToFile();

            } else if (choice == 3) {
                string accNo; double amt;
                cout << "Account No: "; cin >> accNo;
                cout << "Amount: "; cin >> amt;
                Account* acc = bank.findAccount(accNo);
                if (!acc) throw runtime_error("Account not found.");
                acc->withdraw(amt);
                acc->saveToFile();

            } else if (choice == 4) {
                string from, to; double amt;
                cout << "From Account: "; cin >> from;
                cout << "To Account: "; cin >> to;
                cout << "Amount: "; cin >> amt;
                Account* a = bank.findAccount(from);
                Account* b = bank.findAccount(to);
                if (!a || !b) throw runtime_error("One or both accounts not found.");
                a->transfer(*b, amt);
                a->saveToFile(); b->saveToFile();

            } else if (choice == 5) {
                string accNo;
                cout << "Account No: "; cin >> accNo;
                Account* acc = bank.findAccount(accNo);
                if (!acc) throw runtime_error("Account not found.");
                acc->displayInfo();

            } else if (choice == 6) {
                string accNo;
                cout << "Account No: "; cin >> accNo;
                Account* acc = bank.findAccount(accNo);
                if (!acc) throw runtime_error("Account not found.");
                acc->printStatement();

            } else if (choice == 7) {
                bank.applyMonthlyInterest();

            } else if (choice == 8) {
                bank.listAllAccounts();
            }

        } catch (const exception& e) {
            cout << "✗ Error: " << e.what() << "\n";
        }

    } while (choice != 9);

    cout << "\nThank you for using Abdul's National Bank. Goodbye!\n";
    return 0;
}
