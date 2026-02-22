#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

class account
{
private:
    int accountno, pin;
    string name;
    double balance;

public:
    account();
    void createaccount();
    void showaccount();
    int getaccno() const;
    bool verifyandshow();
    bool deposite();
    bool withdraw();
    double getbalance() const;
};

account::account()
{
    accountno = 0;
    pin = 0;
    balance = 0.0;
    name = "";
}

// ================= GENERATE ACCOUNT NUMBER =================

int generateaccnumber()
{
    ifstream infile("accounts.txt");

    if (!infile)
    {
        return 1001; // first account
    }

    int accno, filepin, lastaccno = 1000;
    string filename;
    double filebalance;

    while (infile >> accno >> filename >> filepin >> filebalance)
    {
        lastaccno = accno;
    }

    infile.close();
    return lastaccno + 1;
}

// ================= CREATE ACCOUNT =================

void account::createaccount()
{
    accountno = generateaccnumber();

    cout << "\n\n============= CREATE ACCOUNT =============";
    cout << "\nEnter your name: ";
    cin >> name;
    cout << "Enter your pin: ";
    cin >> pin;
    cout << "Enter your initial balance: ";
    cin >> balance;

    ofstream outfile("accounts.txt", ios::app);

    outfile << accountno << " "
            << name << " "
            << pin << " "
            << balance << "\n";

    outfile.close();

    cout << "\nSUCCESS : Account Created Successfully!";
    showaccount();
}

// ================= SHOW ACCOUNT =================

void account::showaccount()
{
    cout << "\n\n============= ACCOUNT DETAILS =============";
    cout << "\nAccount Number : " << accountno;
    cout << "\nName : " << name;
    cout << "\nPin : " << pin;
    cout << "\nBalance : " << balance;
}

// ================= GET ACCOUNT NUMBER =================

int account::getaccno() const
{
    return accountno;
}

// ================= VERIFY & SHOW =================

bool account::verifyandshow()
{
    int inputaccno, inputpin;

    cout << "\n\n============= ENTER ACCOUNT DETAILS =============";
    cout << "\nEnter your account number: ";
    cin >> inputaccno;
    cout << "Enter your Pin: ";
    cin >> inputpin;

    ifstream infile("accounts.txt");

    if (!infile)
    {
        cout << "\nERROR : No account exists!";
        return false;
    }

    int accno, filepin;
    string filename;
    double filebalance;
    bool found = false;

    while (infile >> accno >> filename >> filepin >> filebalance)
    {
        if (accno == inputaccno && filepin == inputpin)
        {
            accountno = accno;
            name = filename;
            pin = filepin;
            balance = filebalance;

            found = true;
            break;
        }
    }

    infile.close();

    if (found)
    {
        showaccount();
        return true;
    }
    else
    {
        cout << "\nERROR : Invalid Account Number or PIN!";
        return false;
    }
}

// ================= DEPOSIT =================

bool account::deposite()
{
    int inputAccNo, inputPin;
    double amount;

    cout << "\n\n============= DEPOSIT WINDOW =============";
    cout << "\nEnter Account Number: ";
    cin >> inputAccNo;
    cout << "Enter PIN: ";
    cin >> inputPin;

    ifstream inFile("accounts.txt");
    ofstream tempFile("temp.txt");

    if (!inFile)
    {
        cout << "\nERROR : No accounts exist!";
        return false;
    }

    int accNo, filePin;
    string fileName;
    double fileBalance;
    bool found = false;

    while (inFile >> accNo >> fileName >> filePin >> fileBalance)
    {
        if (accNo == inputAccNo && filePin == inputPin)
        {
            found = true;

            cout << "Enter amount to deposit: ";
            cin >> amount;

            fileBalance += amount;

            cout << "\nSUCCESS : Amount Deposited!";
        }

        tempFile << accNo << " "
                 << fileName << " "
                 << filePin << " "
                 << fileBalance << "\n";
    }

    inFile.close();
    tempFile.close();

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");

    if (!found)
    {
        cout << "\nERROR : Invalid Account Number or PIN!";
        return false;
    }

    return true;
}

// ================= WITHDRAW =================

bool account::withdraw()
{
    int inputAccNo, inputPin;
    double amount;

    cout << "\n\n============= WITHDRAW WINDOW =============";
    cout << "\nEnter Account Number: ";
    cin >> inputAccNo;
    cout << "Enter PIN: ";
    cin >> inputPin;

    ifstream inFile("accounts.txt");
    ofstream tempFile("temp.txt");

    if (!inFile)
    {
        cout << "\nERROR : No accounts exist!";
        return false;
    }

    int accNo, filePin;
    string fileName;
    double fileBalance;
    bool found = false;

    while (inFile >> accNo >> fileName >> filePin >> fileBalance)
    {
        if (accNo == inputAccNo && filePin == inputPin)
        {
            found = true;

            cout << "Enter amount to withdraw: ";
            cin >> amount;

            if (amount > fileBalance)
            {
                cout << "\nERROR : Insufficient Balance!";
            }
            else
            {
                fileBalance -= amount;
                cout << "\nSUCCESS : Amount Withdrawn!";
            }
        }

        tempFile << accNo << " "
                 << fileName << " "
                 << filePin << " "
                 << fileBalance << "\n";
    }

    inFile.close();
    tempFile.close();

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");

    if (!found)
    {
        cout << "\nERROR : Invalid Account Number or PIN!";
        return false;
    }

    return true;
}

// ================= GET BALANCE =================

double account::getbalance() const
{
    return balance;
}

// ================= MAIN =================

int main()
{
    account acc;
    int choice;

    while (1)
    {
        cout << "\n\n============= BANK MANAGEMENT SYSTEM =============";
        cout << "\n1. Create account";
        cout << "\n2. Show Account details";
        cout << "\n3. Deposite Amount";
        cout << "\n4. Withdraw Amount";
        cout << "\n5. Check Balance";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            acc.createaccount();
            break;

        case 2:
            acc.verifyandshow();
            break;

        case 3:
            acc.deposite();
            break;

        case 4:
            acc.withdraw();
            break;

        case 5:
            if (acc.verifyandshow())
                cout << "\nCurrent Balance: " << acc.getbalance();
            break;

        case 6:
            cout << "\nThank you for using our Bank System!";
            return 0;

        default:
            cout << "\nERROR : INVALID CHOICE!";
        }
    }
}