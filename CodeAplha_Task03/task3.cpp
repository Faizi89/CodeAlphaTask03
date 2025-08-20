#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

class Transaction {
    string type;
    double amount;
    string timestamp;

    string getTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        string t(dt);
        t.pop_back();
        return t;
    }

public:
    Transaction(string t, double amt) {
        type = t;
        amount = amt;
        timestamp = getTime();
    }

    void display() const {
        cout << type << " of PKR " << amount << " on " << timestamp << endl;
    }
};

class Account {
    int accountNumber;
    double balance;
    vector<Transaction> history;

public:
    Account(int accNo, double initialBalance = 0) {
        accountNumber = accNo;
        balance = initialBalance;
    }

    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        balance += amount;
        history.emplace_back("Deposit", amount);
        cout << "Deposited PKR " << amount << " successfully.\n";
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient balance!\n";
            return;
        }
        balance -= amount;
        history.emplace_back("Withdrawal", amount);
        cout << "Withdrew PKR " << amount << " successfully.\n";
    }

    void transfer(Account &receiver, double amount) {
        if (amount > balance) {
            cout << "Transfer failed: insufficient funds.\n";
            return;
        }
        balance -= amount;
        receiver.balance += amount;
        history.emplace_back("Transfer to " + to_string(receiver.getAccountNumber()), amount);
        receiver.history.emplace_back("Transfer from " + to_string(accountNumber), amount);
        cout << "Transferred PKR " << amount << " to Account " << receiver.getAccountNumber() << ".\n";
    }

    void showHistory() const {
        cout << "\n--- Transaction History for Account " << accountNumber << " ---\n";
        if (history.empty()) {
            cout << "No transactions found.\n";
            return;
        }
        for (const auto &t : history) {
            t.display();
        }
    }

    void displayAccountInfo() const {
        cout << "\nAccount Number: " << accountNumber 
             << "\nBalance: PKR " << balance << endl;
    }
};

class Customer {
    string name;
    int customerID;
    vector<Account> accounts;

public:
    Customer(string n, int id) {
        name = n;
        customerID = id;
    }

    int getCustomerID() const { return customerID; }
    string getName() const { return name; }

    void createAccount(int accNo, double initialBalance = 0) {
        accounts.emplace_back(accNo, initialBalance);
        cout << "Account " << accNo << " created for " << name << ".\n";
    }

    Account* getAccount(int accNo) {
        for (auto &acc : accounts) {
            if (acc.getAccountNumber() == accNo)
                return &acc;
        }
        return nullptr;
    }

    void displayCustomerInfo() const {
        cout << "\nCustomer ID: " << customerID << "\nName: " << name << endl;
        cout << "Accounts: ";
        if (accounts.empty()) cout << "None\n";
        else {
            for (const auto &acc : accounts) {
                cout << acc.getAccountNumber() << " ";
            }
            cout << endl;
        }
    }
};

int main() {
    Customer c1("Faizan", 1);
    Customer c2("Hameed", 2);

    c1.createAccount(101, 500);
    c2.createAccount(202, 300);

    Account* acc1 = c1.getAccount(101);
    Account* acc2 = c2.getAccount(202);

    if (acc1 && acc2) {
        acc1->deposit(200);
        acc1->withdraw(100);
        acc1->transfer(*acc2, 150);

        acc1->displayAccountInfo();
        acc1->showHistory();

        acc2->displayAccountInfo();
        acc2->showHistory();
    }

    return 0;
}
