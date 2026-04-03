#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <functional>
using namespace std;
size_t hashPassword(const string& password) {
    size_t hash = 5381;
    for (char c : password)
        hash = ((hash << 5) + hash) + c;
    return hash;
}
const string DB_FILE = "users.txt";
bool usernameExists(const string& username)
{
    ifstream file(DB_FILE);
    string line;
    while (getline(file, line))
    {
        istringstream ss(line);
        string storedUser;
        getline(ss, storedUser, ':');
        if (storedUser == username) 
            return true;
    }
    return false;
}
bool validateUsername(const string& u) 
{
    if (u.length() < 3 || u.length() > 20) 
        return false;
    for (char c : u)
        if (!isalnum(c) && c != '_') 
            return false;
    return true;
}
bool validatePassword(const string& p)
{
    if (p.length() < 6)
        return false;
    bool hasUpper = false, hasDigit = false;
    for (char c : p) {
        if (isupper(c)) 
            hasUpper = true;
        if (isdigit(c)) 
            hasDigit = true;
    }
    return hasUpper && hasDigit;
}

string getHiddenInput(const string& prompt)
{ 
    cout << prompt;
    string input;
    getline(cin, input);   
    return input;
}
void registerUser()
{
    cout << "\n--- REGISTRATION ---\n";
    string username;
    cout << "  Username (3-20 chars, alphanumeric/_): ";
    getline(cin, username);
    if (!validateUsername(username)) {
        cout << "  [ERROR] Invalid username format.\n";
        return;
    }
    if (usernameExists(username)) {
        cout << "  [ERROR] Username already taken. Choose another.\n";
        return;
    }
    string password;
    cout << "  Password (min 6 chars, 1 uppercase, 1 digit): ";
    getline(cin, password);
    if (!validatePassword(password))
    {
        cout << "  [ERROR] Password too weak. Must have >= 6 chars, 1 uppercase letter and 1 digit.\n";
        return;
    }
    string confirm;
    cout << "  Confirm password: ";
    getline(cin, confirm);
    if (password != confirm) {
        cout << "  [ERROR] Passwords do not match.\n";
        return;
    }
    ofstream file(DB_FILE, ios::app);
    if (!file) {
        cout << "  [ERROR] Could not open database.\n";
        return;
    }
    file << username << ":" << hashPassword(password) << "\n";
    cout << "  [SUCCESS] Account created for '" << username << "'. You can now log in.\n";
}
void loginUser()
{
    cout << "\n--- LOGIN ---\n";
    string username;
    cout << "  Username: ";
    getline(cin, username);
    string password;
    cout << "  Password: ";
    getline(cin, password);
    ifstream file(DB_FILE);
    if (!file)
    {
        cout << "  [ERROR] No registered users found. Please register first.\n";
        return;
    }
    string line;
    while (getline(file, line))
    {
        istringstream ss(line);
        string storedUser, storedHash;
        getline(ss, storedUser, ':');
        getline(ss, storedHash);

        if (storedUser == username &&
            storedHash == to_string(hashPassword(password))) {
            cout << "  [SUCCESS] Welcome back, " << username << "!\n";
            return;
        }
    }
    cout << "  [ERROR] Invalid username or password.\n";
}
int main()
{
    cout << "   LOGIN & REGISTRATION SYSTEM   " << endl;
    int choice;
    do {
        cout << "\n  1. Register" << endl;
        cout << "  2. Login" << endl;
        cout << "  3. Exit" << endl;
        cout << "\n  Your choice: ";

        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Invalid input. Try again: ";
        }
        cin.ignore();

        switch (choice) {
        case 1: registerUser(); break;
        case 2: loginUser();    break;
        case 3: cout << "\n  Goodbye!\n\n"; break;
        default: cout << "  Invalid option. Choose 1-3.\n";
        }
    } while (choice != 3);

    return 0;
}