#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

class Account {
private:
    int id;
    string name;
    double balance;

public:
    Account(int accId, string accName, double accBalance) {
        id = accId;
        name = accName;
        balance = accBalance;
    }

    int getId() { return id; }
    string getName() { return name; }
    double getBalance() { return balance; }

    void deposit(double amount) {
        balance += amount;
        cout << "Deposited: " << amount << " | New Balance: " << balance << endl;
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient balance!" << endl;
        } else {
            balance -= amount;
            cout << "Withdrawn: " << amount << " | New Balance: " << balance << endl;
        }
    }

    void display() {
        cout << "ID: " << id << " | Name: " << name << " | Balance: " << balance << endl;
    }

    string toCSV() {
        return to_string(id) + "," + name + "," + to_string(balance);
    }
};

void saveAccounts(vector<Account>& accounts, const string& filename) {
    ofstream file(filename);
    for (auto& acc : accounts) {
        file << acc.toCSV() << endl;
    }
    file.close();
}

vector<Account> loadAccounts(const string& filename) {
    vector<Account> accounts;
    ifstream file(filename);
    string line;

    while (getline(file, line)) {
        int id;
        string name;
        double balance;

        size_t pos1 = line.find(",");
        size_t pos2 = line.find(",", pos1 + 1);

        id = stoi(line.substr(0, pos1));
        name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        balance = stod(line.substr(pos2 + 1));

        accounts.push_back(Account(id, name, balance));
    }

    file.close();
    return accounts;
}

int main() {
    vector<Account> accounts = loadAccounts("accounts.txt");

    int choice;
    do {
        cout << "\n--- Bank Management System ---" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Deposit" << endl;
        cout << "3. Withdraw" << endl;
        cout << "4. Check Balance" << endl;
        cout << "5. Display All Accounts" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int id;
            string name;
            double balance;
            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Initial Balance: ";
            cin >> balance;

            accounts.push_back(Account(id, name, balance));
            cout << "Account created successfully!" << endl;
        }
        else if (choice == 2) {
            int id;
            double amount;
            cout << "Enter Account ID: ";
            cin >> id;
            cout << "Enter Amount to Deposit: ";
            cin >> amount;

            for (auto& acc : accounts) {
                if (acc.getId() == id) {
                    acc.deposit(amount);
                }
            }
        }
        else if (choice == 3) {
            int id;
            double amount;
            cout << "Enter Account ID: ";
            cin >> id;
            cout << "Enter Amount to Withdraw: ";
            cin >> amount;

            for (auto& acc : accounts) {
                if (acc.getId() == id) {
                    acc.withdraw(amount);
                }
            }
        }
        else if (choice == 4) {
            int id;
            cout << "Enter Account ID: ";
            cin >> id;

            for (auto& acc : accounts) {
                if (acc.getId() == id) {
                    acc.display();
                }
            }
        }
        else if (choice == 5) {
            for (auto& acc : accounts) {
                acc.display();
            }
        }
        else if (choice == 6) {
            saveAccounts(accounts, "accounts.txt");
            cout << "Exiting... Accounts saved!" << endl;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 6);

    return 0;
}
