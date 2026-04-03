#include <iostream>
#include <vector>
using namespace std;

class Account {
public:
    int accNo;
    string name;
    double balance;

    Account(int a, string n, double b) {
        accNo = a;
        name = n;
        balance = b;
    }

    void deposit(double amount) {
        balance += amount;
        cout << "Deposited successfully\n";
    }

    void withdraw(double amount) {
        if (amount > balance)
            cout << "Insufficient balance\n";
        else {
            balance -= amount;
            cout << "Withdrawal successful\n";
        }
    }

    void display() {
        cout << "\nAccount No: " << accNo
            << "\nName: " << name
            << "\nBalance: " << balance << endl;
    }
};

int findAccount(vector<Account>& accounts, int accNo) {
    for (int i = 0; i < accounts.size(); i++)
        if (accounts[i].accNo == accNo)
            return i;

    return -1;
}

int main() {

    vector<Account> accounts;
    int choice;

    do {
        cout << "\n1.Create Account\n2.Deposit\n3.Withdraw\n4.Display\n5.Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            int acc;
            string name;
            double bal;

            cout << "Account No: ";
            cin >> acc;

            cout << "Name: ";
            cin >> name;

            cout << "Initial Balance: ";
            cin >> bal;

            accounts.push_back(Account(acc, name, bal));
        }

        else if (choice == 2) {
            int acc;
            double amt;

            cout << "Account No: ";
            cin >> acc;

            int index = findAccount(accounts, acc);

            if (index != -1) {
                cout << "Amount: ";
                cin >> amt;
                accounts[index].deposit(amt);
            }
            else
                cout << "Account not found\n";
        }

        else if (choice == 3) {
            int acc;
            double amt;

            cout << "Account No: ";
            cin >> acc;

            int index = findAccount(accounts, acc);

            if (index != -1) {
                cout << "Amount: ";
                cin >> amt;
                accounts[index].withdraw(amt);
            }
            else
                cout << "Account not found\n";
        }

        else if (choice == 4) {
            int acc;

            cout << "Account No: ";
            cin >> acc;

            int index = findAccount(accounts, acc);

            if (index != -1)
                accounts[index].display();
            else
                cout << "Account not found\n";
        }

    } while (choice != 5);

    return 0;
}