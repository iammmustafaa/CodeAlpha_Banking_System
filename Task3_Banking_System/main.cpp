#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class BankAccount
{
private:
    string name;
    int accountNumber;
    double balance;

public:

    void createAccount()
    {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;

        cin.ignore();

        cout << "Enter Account Holder Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        saveAccount();

        cout << "\nAccount Created Successfully!\n";
    }

    void saveAccount()
    {
        ofstream file("accounts.txt", ios::app);

        file << accountNumber << endl;
        file << name << endl;
        file << balance << endl;

        file.close();
    }

    void deposit()
    {
        int acc;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> acc;

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        ifstream inFile("accounts.txt");
        ofstream outFile("temp.txt");

        int fileAcc;
        string fileName;
        double fileBalance;

        bool found = false;

        while(inFile >> fileAcc)
        {
            inFile.ignore();
            getline(inFile,fileName);
            inFile>>fileBalance;

            if(fileAcc==acc)
            {
                fileBalance += amount;
                found=true;
            }

            outFile<<fileAcc<<endl;
            outFile<<fileName<<endl;
            outFile<<fileBalance<<endl;
        }

        inFile.close();
        outFile.close();

        remove("accounts.txt");
        rename("temp.txt","accounts.txt");

        if(found)
            cout<<"\nAmount Deposited Successfully!\n";
        else
            cout<<"\nAccount Not Found!\n";
    }

    void withdraw();
    void checkBalance();
};

void menu();
void BankAccount::withdraw()
{
    int acc;
    double amount;

    cout << "\nEnter Account Number: ";
    cin >> acc;

    cout << "Enter Withdrawal Amount: ";
    cin >> amount;

    ifstream inFile("accounts.txt");
    ofstream outFile("temp.txt");

    int fileAcc;
    string fileName;
    double fileBalance;

    bool found = false;

    while (inFile >> fileAcc)
    {
        inFile.ignore();
        getline(inFile, fileName);
        inFile >> fileBalance;

        if (fileAcc == acc)
        {
            found = true;

            if (amount <= fileBalance)
            {
                fileBalance -= amount;
                cout << "\nWithdrawal Successful!\n";
            }
            else
            {
                cout << "\nInsufficient Balance!\n";
            }
        }

        outFile << fileAcc << endl;
        outFile << fileName << endl;
        outFile << fileBalance << endl;
    }

    inFile.close();
    outFile.close();

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");

    if (!found)
        cout << "\nAccount Not Found!\n";
}

void BankAccount::checkBalance()
{
    int acc;

    cout << "\nEnter Account Number: ";
    cin >> acc;

    ifstream file("accounts.txt");

    int fileAcc;
    string fileName;
    double fileBalance;

    bool found = false;

    while (file >> fileAcc)
    {
        file.ignore();
        getline(file, fileName);
        file >> fileBalance;

        if (fileAcc == acc)
        {
            cout << "\n========== ACCOUNT DETAILS ==========\n";
            cout << "Account Number : " << fileAcc << endl;
            cout << "Account Holder : " << fileName << endl;
            cout << "Balance        : Rs. " << fileBalance << endl;
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

void menu()
{
    BankAccount account;

    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << "         BANKING SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                account.createAccount();
                break;

            case 2:
                account.deposit();
                break;

            case 3:
                account.withdraw();
                break;

            case 4:
                account.checkBalance();
                break;

            case 5:
                cout << "\nThank you for using Banking System!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 5);
}

int main()
{
    menu();
    return 0;
}
