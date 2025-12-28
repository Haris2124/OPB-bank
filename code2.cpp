#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <string>
#include <ctime>

class Transaction
{
private:
    float amount;
    std::string type;
    std::string date;

public:
    Transaction(float amt, const std::string &t, const std::string &d)
        : amount(amt), type(t), date(d)
    {
    }

    void showTransaction() const
    {
        std::cout << "[" << date << "] " << type << ": " << amount << std::endl;
    }
};

class adminAccount;

class managerAccount;

class Accounts
{
protected:
    float withdrawed = 0;
    std::string status;
    float withdrawLimit;
    std::vector<Transaction> transactions;
    std::string accountType;
    std::string accountName;
    std::string MPIN;
    float balance;
    Accounts(const Accounts &other)
    {
        accountName = other.accountName;
        MPIN = other.MPIN;
        balance = other.balance;
        withdrawLimit = other.withdrawLimit;
        status = other.status;
        transactions = other.transactions;
        accountType = other.accountType;
    }

public:
    Accounts()
    {
    }
    Accounts(std::string accountName, std::string MPIN)
    {
        this->accountName = accountName;
        this->MPIN = MPIN;
        balance = 0;
    }
    Accounts(std::string accountName, std::string MPIN, std::string accountType)
    {
        this->accountName = accountName;
        this->MPIN = MPIN;
        this->accountType = accountType;
        balance = 0;
    }

    void Deposit(float balance)
    {
        if (!(balance <= 0))
        {
            this->balance += balance;
            addTransaction(balance, "Deposit");
            std::cout << "Balance Deposited Succesfully" << std::endl;
        }
        else
        {
            std::cout << "Insufficient Balance\n";
        }
    }

    float getwithdrawlimit()
    {
        return withdrawLimit;
    }

    void Withdraw(float amount)
    {
        if (!(amount <= 0) && this->balance >= amount && amount <= this->getRemainingLimit())
        {
            addTransaction(amount, "Withdraw");
            this->balance -= amount;
            withdrawed += amount;
            std::cout << "Withdraw: " << amount << std::endl;
        }
        else
        {
            std::cout << "Insufficient Balance\n";
        }
    }
    std::string getCurrentDate()
    {
        std::time_t t = std::time(nullptr);
        std::string date = std::ctime(&t);
        date.pop_back();
        return date;
    }
    void addTransaction(float amount, const std::string &type)
    {
        transactions.emplace_back(amount, type, getCurrentDate());
    }

    void balanceInquiry()
    {
        std::cout << "Current Balance: " << this->balance << std::endl;
    }
    void ChangeMPIN()
    {
        while (true)
        {
            std::string tempMPIN;
            std::cout << "Enter your current MPIN: ";
            std::cin >> tempMPIN;

            if (tempMPIN == MPIN)
            {
                std::cout << "Enter new MPIN: ";
                std::cin >> tempMPIN;
                MPIN = tempMPIN;
                std::cout << "MPIN changed successfully.\n";
                return;
            }
            else
            {
                int choice;
                std::cout << "Incorrect MPIN\n1. Retry\n2. Exit\nChoice: ";
                std::cin >> choice;
                if (choice != 1)
                    return;
            }
        }
    }

    bool checkUser(std::string user)
    {
        if (this->accountName == user)
        {
            return true;
        }

        return false;
    }
    void setStatus(const std::string &s)
    {
        status = s;
    }
    void setWithdrawLimit(float w)
    {
        withdrawLimit = w;
    }
    void setAccountType(const std::string &type)
    {
        accountType = type;
    }

    bool isValidMPIN(const std::string &MPIN)
    {
        if (MPIN.size() != 4)
            return false;

        for (char c : MPIN)
            if (!isdigit(c))
                return false;

        return true;
    }
    float getRemainingLimit()
    {
        return withdrawLimit - withdrawed;
    }
    std::string getAccoutName()
    {
        return accountName;
    }
    std::string getMPIN()
    {
        return MPIN;
    }
    std::string getAccountType()
    {
        return accountType;
    }
    float getBalance()
    {
        return balance;
    }
    void removeBalance(float amount)
    {
        this->balance -= amount;
    }
    void addBalance(float amount)
    {
        this->balance += amount;
    }
    std::string getStatus()
    {
        return status;
    }
    std::vector<Transaction> &getTransactionsHistory()
    {
        return transactions;
    }

    virtual ~Accounts()
    {
    }
};

class userAccount : public Accounts
{
public:
    userAccount()
    {
    }
    userAccount(const std::string &name, const std::string &pin)
        : Accounts(name, pin)
    {
        accountType = "User";
        withdrawLimit = 50000;
        status = "Active";
    }
    userAccount(const Accounts &acc) : Accounts(acc)
    {
        accountType = "User";
        withdrawLimit = 50000;
        status = "Active";
    }
    void transfer(userAccount &u1, float amount)
    {
        if (amount <= 0 || amount > this->getBalance() || amount > this->getwithdrawlimit())
        {
            std::cout << "Transfer failed: insufficient balance." << std::endl;
            return;
        }
        if (this->getBalance() >= amount)
        {
            this->removeBalance(amount);
            u1.addBalance(amount);
            this->addTransaction(amount, "Transfer to " + u1.getAccoutName());
            u1.addTransaction(amount, "Transfer from " + getAccoutName());
            std::cout << "Transfer was Succesfull.\n";
        }
    }
};

class adminAccount : public Accounts
{
public:
    adminAccount(const Accounts &acc) : Accounts(acc)
    {
        accountType = "Admin";
    }
    void freezeAccount(userAccount &u)
    {
        u.setStatus("Frozen");
        std::cout << u.getAccoutName() << " has been frozen.\n";
    }

    void terminateAccount(userAccount &u)
    {
        u.setStatus("Terminated");
        std::cout << u.getAccoutName() << " has been terminated." << std::endl;
    }

    void increaseLimit(userAccount &u, float amount)
    {
        u.setWithdrawLimit(u.getwithdrawlimit() + amount);
        std::cout << u.getAccoutName() << "'s withdraw limit increased by " << amount << std::endl;
    }

    void convertUserToAdmin(std::vector<Accounts *> &accounts, int index)
    {
        if (accounts[index]->getAccountType() != "User")
        {
            std::cout << "Account is not a User.\n";
            return;
        }

        adminAccount *admin = new adminAccount(*accounts[index]);

        delete accounts[index];
        accounts[index] = admin;

        std::cout << "User converted to admin successfully.\n";
    }
};

class managerAccount : public Accounts
{
public:
    managerAccount(const Accounts &acc) : Accounts(acc)
    {
        accountType = "Manager";
    }
    void convertAdminToUser(std::vector<Accounts *> &accounts, int index)
    {
        if (accounts[index]->getAccountType() != "Admin")
        {
            std::cout << "Account is not an Admin.\n";
            return;
        }

        userAccount *user = new userAccount(*accounts[index]);

        delete accounts[index];
        accounts[index] = user;

        std::cout << "Admin converted to User successfully.\n";
    }

    void increaseLimit(userAccount &u, float amount)
    {
        u.setWithdrawLimit(u.getwithdrawlimit() + amount);
        std::cout << u.getAccoutName() << "'s withdraw limit increased by " << amount << std::endl;
    }

    void convertUserToAdmin(std::vector<Accounts *> &accounts, int index)
    {
        if (accounts[index]->getAccountType() != "User")
        {
            std::cout << "Not a user account.\n";
            return;
        }

        adminAccount *admin = new adminAccount(*accounts[index]);

        delete accounts[index];
        accounts[index] = admin;

        std::cout << "User promoted to Admin successfully.\n";
    }

    void promoteAdminToManager(std::vector<Accounts *> &accounts, int index)
    {
        if (accounts[index]->getAccountType() != "Admin")
        {
            std::cout << "Account is not an Admin.\n";
            return;
        }

        managerAccount *manager = new managerAccount(*accounts[index]);

        delete accounts[index];
        accounts[index] = manager;

        std::cout << "Admin promoted to Manager successfully.\n";
    }
};

void userDashboard(std::vector<Accounts *> &, int);
void adminDashboard(std::vector<Accounts *> &, int);
void managerDashboard(std::vector<Accounts *> &, int);

void createAccount(std::vector<Accounts *> &accountData)
{
    std::string accountName;
    std::string MPIN;
    while (true)
    {
        int rts = 0;
        std::cout << "Enter User Name: ";
        std::cin >> accountName;
        for (int i = 0; i < accountData.size(); i++)
        {
            int choice;
            if (accountData[i]->checkUser(accountName))
            {
                std::cout << "Username Already Registered\n";
                std::cout << "Would you like to Try Again?\n";
                std::cout << "1.Yes\n";
                std::cout << "2.No\n";
                std::cout << "Choice: ";
                std::cin >> choice;
                if (choice == 1)
                {
                    rts = 1;
                    break;
                }
                else
                {
                    rts = 2;
                    break;
                }
            }
        }
        if (rts == 1)
        {
            continue;
        }
        else if (rts == 2)
        {
            return;
        }

        break;
    }
    while (true)
    {
        int rts = 0;
        std::cout << "Enter MPIN: ";
        std::cin >> MPIN;
        int choice;
        Accounts check;
        if (!check.isValidMPIN(MPIN))
        {
            std::cout << "Invalid MPIN\n";
            std::cout << "Would you like to Try Again?\n";
            std::cout << "1.Yes\n";
            std::cout << "2.No\n";
            std::cout << "Choice: ";
            std::cin >> choice;
            if (choice == 1)
            {
                rts = 1;
                continue;
            }
            else
            {
                rts = 2;
                return;
            }
        }
        break;
    }
    accountData.push_back(new userAccount(accountName, MPIN));
    std::cout << "Account created successfully!\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
}

void Login(std::vector<Accounts *> &accountData)
{
    int choice;
    bool founduser = false;
    bool correctMPIN = false;
    int userindex;
    std::string userName;
    std::string MPIN;
    while (true)
    {
        std::cout << "Enter User Name: ";
        std::cin >> userName;
        for (int i = 0; i < accountData.size(); i++)
        {
            if (accountData[i]->getAccoutName() == userName)
            {
                founduser = true;
                userindex = i;
                break;
            }
        }
        if (!founduser)
        {
            std::cout << "Couldn't find user\n";
            std::cout << "Would you like to Try Again?\n";
            std::cout << "1.Yes\n";
            std::cout << "2.No\n";
            std::cout << "Choice: ";
            std::cin >> choice;
            if (choice == 1)
            {
                continue;
            }
            else
            {
                return;
            }
        }
        break;
    }
    while (true)
    {
        int rts = 0;
        std::cout << "Enter MPIN: ";
        std::cin >> MPIN;
        Accounts check;
        int choice;
        if (!check.isValidMPIN(MPIN))
        {
            std::cout << "Invalid MPIN\n";
            std::cout << "Would you like to Try Again?\n";
            std::cout << "1.Yes\n";
            std::cout << "2.No\n";
            std::cout << "Choice: ";
            std::cin >> choice;
            if (choice == 1)
            {
                rts = 1;
                continue;
            }
            else
            {
                rts = 2;
                return;
            }
        }
        if (accountData[userindex]->getMPIN() != MPIN)
        {
            std::cout << "Invalid MPIN\n";
            std::cout << "Would you like to Try Again?\n";
            std::cout << "1.Yes\n";
            std::cout << "2.No\n";
            std::cout << "Choice: ";
            std::cin >> choice;
            if (choice == 1)
            {
                rts = 1;
                continue;
            }
            else
            {
                rts = 2;
                return;
            }
        }
        break;
    }
    if (accountData[userindex]->getAccountType() == "User")
    {
        userDashboard(accountData, userindex);
    }
    else if (accountData[userindex]->getAccountType() == "Admin")
    {
        adminDashboard(accountData, userindex);
    }
    else
    {
        managerDashboard(accountData, userindex);
    }
}

void userDashboard(std::vector<Accounts *> &accountData, int index)
{
    userAccount *user = static_cast<userAccount *>(accountData[index]);

    int choice;
    while (true)
    {
        std::cout << "\n--- User Dashboard ---\n";
        std::cout << "1. Balance Inquiry\n";
        std::cout << "2. Deposit\n";
        std::cout << "3. Withdraw\n";
        std::cout << "4. Transfer\n";
        std::cout << "5. Change MPIN\n";
        std::cout << "6. Transaction History\n";
        std::cout << "7. Logout\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        if (choice == 7)
            break;

        switch (choice)
        {
        case 1:
            user->balanceInquiry();
            break;
        case 2:
        {
            float amount;
            std::cout << "Enter deposit amount: ";
            std::cin >> amount;
            user->Deposit(amount);
            break;
        }
        case 3:
        {
            float amount;
            std::cout << "Enter withdraw amount: ";
            std::cin >> amount;
            user->Withdraw(amount);
            break;
        }
        case 4:
        {
            std::string targetUser;
            float amount;
            std::cout << "Enter recipient username: ";
            std::cin >> targetUser;
            std::cout << "Enter amount: ";
            std::cin >> amount;

            int foundIndex = -1;
            for (int i = 0; i < accountData.size(); i++)
            {
                if (accountData[i]->getAccoutName() == targetUser)
                {
                    foundIndex = i;
                    break;
                }
            }

            if (foundIndex != -1)
            {
                userAccount *receiver = dynamic_cast<userAccount *>(accountData[foundIndex]);
                if (receiver)
                    user->transfer(*receiver, amount);
                else
                    std::cout << "Recipient is not a user account.\n";
            }
            else
            {
                std::cout << "Recipient not found.\n";
            }
            break;
        }
        case 5:
            user->ChangeMPIN();
            break;
        case 6:
        {
            std::cout << "--- Transaction History ---\n";
            for (auto &t : user->getTransactionsHistory())
                t.showTransaction();
            break;
        }
        default:
            std::cout << "Invalid choice!\n";
        }
    }
}

void adminDashboard(std::vector<Accounts *> &accountData, int index)
{
    adminAccount *admin = static_cast<adminAccount *>(accountData[index]);

    int choice;
    while (true)
    {
        std::cout << "\n--- Admin Dashboard ---\n";
        std::cout << "1. View  Accounts (Summary)\n";
        std::cout << "2. Freeze Account\n";
        std::cout << "3. Terminate Account\n";
        std::cout << "4. Increase  Withdraw Limit\n";
        std::cout << "5. Promote User->Admin\n";
        std::cout << "6. Logout\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        if (choice == 6)
            break;

        std::string targetUser;
        int foundIndex = -1;

        if (choice >= 2 && choice <= 5)
        {
            std::cout << "Enter target username: ";
            std::cin >> targetUser;
            for (int i = 0; i < accountData.size(); i++)
            {
                if (accountData[i]->getAccoutName() == targetUser)
                {
                    foundIndex = i;
                    break;
                }
            }
            if (foundIndex == -1)
            {
                std::cout << "User not found!\n";
                continue;
            }
        }

        switch (choice)
        {
        case 1:
            std::cout << "\n--- System Accounts ---\n";
            for (auto const &acc : accountData)
            {
                std::cout << "Name: " << acc->getAccoutName() << " | Type: " << acc->getAccountType()
                          << " | Status: " << acc->getStatus() << " | Balance: " << acc->getBalance() << std::endl;
            }
            break;
        case 2:
            if (userAccount *u = dynamic_cast<userAccount *>(accountData[foundIndex]))
                admin->freezeAccount(*u);
            else
                std::cout << "Can only freeze User accounts.\n";
            break;
        case 3:
            if (userAccount *u = dynamic_cast<userAccount *>(accountData[foundIndex]))
                admin->terminateAccount(*u);
            else
                std::cout << "Can only terminate User accounts.\n";
            break;
        case 4:
        {
            float amount;
            std::cout << "Enter amount to add to limit: ";
            std::cin >> amount;
            if (userAccount *u = dynamic_cast<userAccount *>(accountData[foundIndex]))
                admin->increaseLimit(*u, amount);
            else
                std::cout << "Target is not a User account.\n";
            break;
        }
        case 5:
            admin->convertUserToAdmin(accountData, foundIndex);
            break;
        default:
            std::cout << "Invalid choice!\n";
        }
    }
}

void managerDashboard(std::vector<Accounts *> &accountData, int index)
{
    managerAccount *manager = static_cast<managerAccount *>(accountData[index]);

    int choice;
    while (true)
    {
        std::cout << "\n--- Manager Dashboard ---\n";
        std::cout << "1. System Overview\n";
        std::cout << "2. Demote Admin to User\n";
        std::cout << "3. Promote Admin to Manager\n";
        std::cout << "4. Increase User Withdraw Limit\n";
        std::cout << "5. Promote User to Admin\n";
        std::cout << "6. Logout\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        if (choice == 6)
            break;

        std::string targetUser;
        int foundIndex = -1;

        if (choice >= 2 && choice <= 5)
        {
            std::cout << "Enter target username: ";
            std::cin >> targetUser;
            for (int i = 0; i < accountData.size(); i++)
            {
                if (accountData[i]->getAccoutName() == targetUser)
                {
                    foundIndex = i;
                    break;
                }
            }
            if (foundIndex == -1)
            {
                std::cout << "Account not found!\n";
                continue;
            }
        }

        switch (choice)
        {
        case 1:
            for (auto const &acc : accountData)
            {
                std::cout << "User: " << acc->getAccoutName() << " [" << acc->getAccountType() << "] Balance: " << acc->getBalance() << std::endl;
            }
            break;
        case 2:
            manager->convertAdminToUser(accountData, foundIndex);
            break;
        case 3:
            manager->promoteAdminToManager(accountData, foundIndex);
            break;
        case 4:
        {
            float amount;
            std::cout << "Enter amount: ";
            std::cin >> amount;
            if (userAccount *u = dynamic_cast<userAccount *>(accountData[foundIndex]))
                manager->increaseLimit(*u, amount);
            else
                std::cout << "Target is not a User.\n";
            break;
        }
        case 5:
            manager->convertUserToAdmin(accountData, foundIndex);
            break;
        default:
            std::cout << "Invalid choice!\n";
        }
    }
}

int main()
{
    std::vector<Accounts *> accountData;
    while (true)
    {
        int choice;
        std::cout << "Welcome to OPB Bank" << std::endl;
        std::cout << "1.Create Account" << std::endl;
        std::cout << "2.Login" << std::endl;
        std::cout << "3.Exit" << std::endl;
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            createAccount(accountData);
            break;
        case 2:
            Login(accountData);
        default:
            break;
        }
        if (choice == 3)
        {
            break;
        }
        else if (choice > 3)
        {
            std::cout << "Invalid Choice" << std::endl;
        }
    }

    for (Accounts *acc : accountData)
    {
        delete acc;
    }
    accountData.clear();

    return 0;
}