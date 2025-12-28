#include <iostream>
#include <vector>

class BankAccount{
    private:
     int balance;
     std::string password;
    public:
    std::string name;

    int setbalance(int n){
        balance = n;
        return balance;
    };

    std::string setpassword(std::string m){
        password = m;
        return password;

    }
    bool checkLogin(std::string user , std::string pass){
        return (name == user && password == pass);
    }
    int getbalance(){
        return balance;
    }

    
};
void Loggedin(std::vector<BankAccount>& Data , int i);
void ChangePassword(std::vector<BankAccount>& Data , int i);
void ChangeUser(std::vector<BankAccount>& Data , int i);
void Deposit(std::vector<BankAccount>& Data , int i);
void withdraw(std::vector<BankAccount>& Data , int i);
void DeleteAccount(std::vector<BankAccount>& Data , int i);

void createAccount(std::vector<BankAccount>& Data){
    BankAccount newuser;
    std::string password;
    std::cout << "\n Please Enter your name: ";
    std::getline(std::cin , newuser.name);
    std::cout << "\n Please Enter Password: ";
    std::getline(std::cin , password);
    newuser.setpassword(password);
    newuser.setbalance(0);
    Data.push_back(newuser);
    std::cout << "\n Account created successfully. \n \n";
}

void Login(std::vector<BankAccount>& Data){
    std::string username , password;
    std::cout << "\n Please Enter your username: ";
    std::getline(std::cin , username);
    std::cout << "\n Please Enter your Password: ";
    std::getline(std::cin , password);

    for(int i = 0 ; i < Data.size() ; i++){
        if(Data[i].checkLogin(username , password)){
            std::cout << "\n Account found.";
            std::cout << "\n Logging in";
            Loggedin(Data , i);
            break;
        }
    }
    std::cout << "\n Account not found:";
    
}

void Loggedin(std::vector<BankAccount>& Data , int i){
    int choice;
    std::cout << "\n Welcome Mr." << Data[i].name;
    while(true){
    std::cout << "\n What would you like to do";
    std::cout << "\n1. Change Username";
    std::cout << "\n2. Change Password";
    std::cout << "\n3. Deposit Money";
    std::cout << "\n4. Withdraw Money";
    std::cout << "\n5. Delete Account";
    std::cout << "\n6. Exit";
    std::cout << "\n";
    std::cin >> choice;
    std::cin.ignore();
    switch(choice){
        case 1:
              ChangeUser(Data , i);
              break;
        case 2:
              ChangePassword(Data , i);
              break;
        case 3:
              Deposit(Data , i);
              break;
        case 4:
              withdraw(Data ,i);
              break;
        case 5:
              DeleteAccount(Data , i);
              break;

        default:
        break;
    }
    }
}

void ChangeUser(std::vector<BankAccount>& Data , int i){
    std::string uname;
    std::cin.ignore();
    std::cout << "\nPlease Enter your new username";
    std::getline(std::cin , uname);
     Data[i].name = uname;
     std::cout <<"\nUsername changed successfully";
}

void ChangePassword(std::vector<BankAccount>& Data , int i){
    std::string newpassword;
    std::cin.ignore();
    std::cout << "\n Please Enter your new password: ";
    std::getline(std::cin , newpassword);
    Data[i].setpassword(newpassword);
    std::cout << "\npassword changed successfully";
}

void Deposit(std::vector<BankAccount>& Data , int i){
    int newbalance;
    std::cout << "\nPlease enter the amount to deposit";
    std::cin >> newbalance;
    std::cin.ignore();
    int currentbalance = Data[i].getbalance();
    Data[i].setbalance(newbalance + currentbalance);
    std::cout << "Balance Updated Successfully";
}

void withdraw(std::vector<BankAccount>& Data , int i){
    int amount;
    while(true){
    std::cout << "\n Please enter the amount to withdraw";
    std::cin >> amount;
    std::cin.ignore();
    if(amount <= 0){
        std::cout << "\nPlease Enter Valid Amount";
        continue;
    }
    break;
    }
    int currentbalance = Data[i].getbalance();
    if(amount <= currentbalance){
    Data[i].setbalance(currentbalance - amount);
    std::cout << "\nWithdrawal successful. Remaining balance: " << Data[i].getbalance() << "\n";
    }else{
        std::cout << "\nInvalid Amount";
    }
}

void DeleteAccount(std::vector<BankAccount>& Data , int i){
    Data.erase(Data.begin() + i);
    std::cout << "The Acoount has been deleted";
}


int main(){
    int choice;
    std::vector<BankAccount> Data;
    while(true){
    std::cout << "What would you like to do" << std::endl;
    std::cout << "\n 1:Create Account.";
    std::cout << "\n 2:Login.";
    std::cout << "\n 3:Exit ";
    std::cout << "\n Choice:";

    std::cin >> choice;
    std::cin.ignore();
    std::cout << std::endl;
switch(choice){
    case 1:
        createAccount(Data);
        break;

    case 2:
          Login(Data);
          break;

    case 3:
    std::cout << "Exiting...";
    return -1;

    default:
    std::cout << "Please Enter correct choice.";

}
    }

    return 0;
}