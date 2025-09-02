#include <iostream>
#include <string>

class BankAccount {
private: // Encapsulated data
    std::string accountNumber;
    double balance;
    std::string ownerName;

    // Private helper method - not intended for direct external use
    bool isValidDeposit(double amount) const {
        return amount > 0;
    }

public: // Public interface for interacting with the account
    // Constructor
    BankAccount(const std::string& accNum, const std::string& owner, double initialBalance)
        : accountNumber(accNum), ownerName(owner), balance(initialBalance) {
        if (initialBalance < 0) {
            std::cerr << "Warning: Initial balance cannot be negative. Setting to 0." << std::endl;
            balance = 0;
        }
    }

    // Public methods to interact with the private data
    void deposit(double amount) {
        if (isValidDeposit(amount)) { // Using the private helper
            balance += amount;
            std::cout << "Deposited $" << amount << ". New balance: $" << balance << std::endl;
        } else {
            std::cout << "Invalid deposit amount." << std::endl;
        }
    }

    void withdraw(double amount) {
        if (amount > 0 && balance >= amount) {
            balance -= amount;
            std::cout << "Withdrew $" << amount << ". Remaining balance: $" << balance << std::endl;
        } else if (amount <= 0) {
            std::cout << "Withdrawal amount must be positive." << std::endl;
        } else {
            std::cout << "Insufficient balance. Current balance: $" << balance << std::endl;
        }
    }

    double getBalance() const { // const method: promises not to modify object state
        return balance;
    }

    std::string getAccountNumber() const {
        return accountNumber;
    }

    std::string getOwnerName() const {
        return ownerName;
    }
};

int main() {
    BankAccount myAccount("123456789", "Alice Smith", 1000.0);

    // Direct access to private members is NOT allowed:
    // myAccount.balance = 5000.0; // ERROR: 'balance' is private

    myAccount.deposit(200.0);
    myAccount.withdraw(150.0);
    myAccount.withdraw(2000.0); // Insufficient balance
    myAccount.deposit(-50.0);   // Invalid deposit

    std::cout << "Current Balance for " << myAccount.getOwnerName()
              << " (" << myAccount.getAccountNumber() << "): $"
              << myAccount.getBalance() << std::endl;

    return 0;
}
