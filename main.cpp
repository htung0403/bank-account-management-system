#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>
#include <sstream>

using namespace std;

// Helper function to get current date as string DD-MM-YYYY
// https://stackoverflow.com/questions/17223096/outputting-date-and-time-in-c-using-stdchrono
string getCurrentDate()
{
    auto now = chrono::system_clock::now();
    auto in_time_t = chrono::system_clock::to_time_t(now);

    stringstream ss;
    ss << put_time(localtime(&in_time_t), "%d-%m-%Y %X");
    return ss.str();
}

// Function to format number as VND currency
string formatVND(double amount)
{
    long long n = static_cast<long long>(amount);
    string s = to_string(n);
    int insertPosition = s.length() - 3;
    while (insertPosition > 0)
    {
        s.insert(insertPosition, ".");
        insertPosition -= 3;
    }
    return s + " VND";
}

class Transaction
{
private:
    string date = getCurrentDate();
    double amount;
    string type; // deposit/withdrawal/transfer

public:
    Transaction(double a, string t) : amount(a), type(t) {}

    void display() const
    {
        cout << " - Date: " << date << ", Amount: " << formatVND(amount) << ", Type: " << type << endl;
    }

    double getAmount() const { return amount; }
    string getType() const { return type; }
    string getDate() const { return date; }
};

class Account
{
protected:
    static int nextAccountNumber; // auto-increment account number
    string accountNumber;
    double balance;
    string owner;
    vector<Transaction> transactionHistory;

public:
    Account(const string &owner, double initialBalance = 0.0)
        : accountNumber(to_string(nextAccountNumber++)), balance(initialBalance), owner(owner)
    {
        if (initialBalance > 0)
        {
            transactionHistory.push_back(Transaction(initialBalance, "deposit"));
        }
    }

    virtual ~Account()
    {
        cout << "Account " << accountNumber << " closed." << endl;
    }

    virtual void deposit(double amount)
    {
        balance += amount;
        Transaction t(amount, "deposit");
        transactionHistory.push_back(t);
        cout << "----- TRANSACTION -----" << endl;
        cout << "Account: " << accountNumber << endl;
        cout << "Deposit: " << formatVND(amount) << endl;
        cout << "Date: " << getCurrentDate() << endl;
        cout << "New Balance: " << formatVND(balance) << endl
             << endl;
    }

    virtual void withdraw(double amount)
    {
        if (amount <= balance)
        {
            balance -= amount;
            Transaction t(amount, "withdrawal");
            transactionHistory.push_back(t);
            cout << "----- TRANSACTION -----" << endl;
            cout << "Account: " << accountNumber << endl;
            cout << "Withdrew: " << formatVND(amount) << endl;
            cout << "Date: " << getCurrentDate() << endl;
            cout << "New Balance: " << formatVND(balance) << endl
                 << endl;
        }
        else
        {
            cout << "Insufficient funds!" << endl;
        }
    }

    void displayBalance() const
    {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: " << formatVND(balance) << endl;
    }

    void displayDetails() const
    {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: " << formatVND(balance) << endl;
        cout << "Owner: " << owner << endl;
        cout << "Transaction History:" << endl;
        for (const auto &t : transactionHistory)
        {
            t.display();
        }
    }

    string getNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    // Operator overloading
    // += operator to add amount to account balance
    Account &operator+=(double amount)
    {
        deposit(amount);
        return *this;
    }

    // -= operator to subtract amount from account balance
    Account &operator-=(double amount)
    {
        withdraw(amount);
        return *this;
    }

    // == operator to compare accounts based on balance
    bool operator==(const Account &other) const
    {
        cout << "Comparing Account " << this->accountNumber << " with Account " << other.accountNumber << endl;
        return this->balance == other.balance;
    }

    // Friend function for << operator to display account info
    friend ostream &operator<<(ostream &os, const Account &account)
    {
        os << "Account Number: " << account.accountNumber << ", Balance: " << formatVND(account.balance) << endl;
        return os;
    }
};

// initialize the static member
int Account::nextAccountNumber = 1000001;

class SavingsAccount : public Account
{
private:
    double interestRate = 0.05;         // 0.05 for 5% interest
    double withdrawalFeeRate = 0.02;    // 0.02 for 2% fee
    double withdrawalLimit = 1000000.0; // limit 1 million VND

public:
    SavingsAccount(const string &owner, double balance)
        : Account(owner, balance) {}

    void applyInterest()
    {
        double interest = getBalance() * interestRate;
        cout << "----- SAVINGS INTEREST ----- " << endl;
        cout << "Account: " << accountNumber << endl;
        cout << "Owner: " << owner << endl;
        cout << "Interest: " << formatVND(interest) << endl;
        cout << "Date: " << getCurrentDate() << endl
             << endl;
        deposit(interest);
    }

    void withdraw(double amount) override
    {
        if (amount > withdrawalLimit)
        {
            cout << "Withdrawal amount exceeds the limit of " << formatVND(withdrawalLimit) << endl;
            return;
        }

        double withdrawalFee = amount * withdrawalFeeRate;
        double totalAmount = amount + withdrawalFee;

        if (totalAmount <= balance)
        {
            balance -= totalAmount;
            Transaction t(amount, "withdrawal");
            transactionHistory.push_back(t);
            cout << "----- TRANSACTION -----" << endl;
            cout << "Account: " << accountNumber << endl;
            cout << "Withdrew: " << formatVND(amount) << " (Fee: " << formatVND(withdrawalFee) << ")" << endl;
            cout << "Date: " << getCurrentDate() << endl;
            cout << "New Balance: " << formatVND(balance) << endl
                 << endl;
        }
        else
        {
            cout << "Insufficient funds for withdrawal and fee!" << endl;
        }
    }
};

class Customer
{
private:
    string name;
    string customerID;
    vector<Account *> accounts;

public:
    Customer(const string &n, const string &id) : name(n), customerID(id) {}

    ~Customer()
    {
        for (auto acc : accounts)
        {
            delete acc;
        }
    }

    // creates regular account
    Account *createAccount(double initialBalance)
    {
        Account *newAccount = new Account(name, initialBalance);
        accounts.push_back(newAccount);
        cout << "Customers: " << name << " create account: " << newAccount->getNumber() << endl;
        cout << "Initial balance: " << formatVND(initialBalance) << endl;
        return newAccount;
    }

    // creates savings account
    SavingsAccount *createSavingsAccount(double initialBalance)
    {
        SavingsAccount *newAccount = new SavingsAccount(name, initialBalance);
        accounts.push_back(newAccount);
        cout << "Customers: " << name << " create savings account: " << newAccount->getNumber() << endl;
        cout << "Initial balance: " << formatVND(initialBalance) << endl;
        return newAccount;
    }

    void displayAccounts() const
    {
        cout << "----- CUSTOMER ACCOUNTS -----" << endl;
        cout << "Customer: " << name << ", ID: " << customerID << endl;
        for (const auto &acc : accounts)
        {
            acc->displayBalance();
        }
    }

    string getName() const { return name; }
    string getID() const { return customerID; }
    vector<Account *> getAccounts() const { return accounts; }
};

int main()
{
    Customer c1("Vo Hoang Tung", "C001");

    // creates accounts
    Account *acc1 = c1.createAccount(5000000.0);
    SavingsAccount *sav1 = c1.createSavingsAccount(10000000.0);

    // Deposit and withdraw on regular account
    acc1->deposit(200000.0);
    acc1->withdraw(150000.0);

    // Deposit, withdraw, and apply interest on savings account
    sav1->deposit(300000.0);
    sav1->withdraw(50000.0);
    sav1->applyInterest();

    // Using overloaded demo
    *acc1 += 500000.0;
    *sav1 -= 200000.0;
    cout << *acc1 << endl;
    cout << *sav1 << endl;
    if (*acc1 == *sav1)
    {
        cout << "Accounts have equal balance!" << endl;
    }
    else
    {
        cout << "Accounts have different balance!" << endl;
    }

    // Display all accounts for customer
    c1.displayAccounts();

    // Display details for each account
    cout << endl
         << "--- Account Details ---" << endl;
    acc1->displayDetails();
    cout << "\n";
    sav1->displayDetails();

    // Customer destructor will clean up accounts automatically
    return 0;
}
